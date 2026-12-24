/*
* This file is part of the Legends of Azeroth Pandaria Project. See THANKS file for Copyright information
*
* This program is free software; you can redistribute it and/or modify it
* under the terms of the GNU General Public License as published by the
* Free Software Foundation; either version 2 of the License, or (at your
* option) any later version.
*
* This program is distributed in the hope that it will be useful, but WITHOUT
* ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
* FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
* more details.
*
* You should have received a copy of the GNU General Public License along
* with this program. If not, see <http://www.gnu.org/licenses/>.
*/

#include "BattlePetSpawnMgr.h"
#include "BattlePet.h"
#include "Containers.h"
#include "Creature.h"
#include "DatabaseEnv.h"
#include "DBCStores.h"
#include "DB2Enums.h"
#include "DB2Stores.h"
#include "Log.h"
#include "MapManager.h"
#include "ObjectMgr.h"
#include "Random.h"
#include "SharedDefines.h"
#include <set>
#include <sstream>

// value of BattlePetSpeciesEntry::Source for the pets that are caught in the wild
#define BATTLE_PET_SOURCE_WILD 4

namespace
{
    // most zones have their own battle pet levels, the starting areas use the ones of the zone around them
    AreaTableEntry const* GetBattlePetZone(uint32 zoneId)
    {
        AreaTableEntry const* zone = sAreaTableStore.LookupEntry(zoneId);
        if (zone && !zone->WildBattlePetMinLevel && !zone->WildBattlePetMaxLevel && zone->ParentAreaID)
            zone = sAreaTableStore.LookupEntry(zone->ParentAreaID);

        if (!zone || !zone->WildBattlePetMinLevel || !zone->WildBattlePetMaxLevel)
            return nullptr;

        return zone;
    }

    // the more critters a zone has, the smaller is the part of them that turns into battle pets
    uint32 GetMaxReplaced(uint32 spawnCount)
    {
        if (spawnCount <= 3)
            return spawnCount;
        if (spawnCount <= 10)
            return spawnCount * 2 / 3;
        if (spawnCount <= 30)
            return spawnCount / 2;
        return spawnCount / 3;
    }

    uint8 RollQuality()
    {
        uint32 roll = urand(0, 999);
        if (roll < 420)
            return ITEM_QUALITY_POOR;
        if (roll < 750)
            return ITEM_QUALITY_NORMAL;
        if (roll < 950)
            return ITEM_QUALITY_UNCOMMON;
        return ITEM_QUALITY_RARE;
    }

    // the respawn time only counts from the moment the battle pet is gone
    void StartRespawn(Creature* creature)
    {
        if (creature->IsAlive())
            return;

        creature->SetRespawnTime(creature->GetRespawnDelay());
        creature->SaveRespawnTime();
    }
}

void BattlePetSpawnMgr::Initialise()
{
    uint32 oldMSTime = getMSTime();

    m_updateTimer = 0;
    m_maps.clear();
    m_minQuality.clear();

    if (QueryResult result = WorldDatabase.Query("SELECT Species, MinQuality FROM battlepet_template"))
    {
        do
        {
            Field* fields = result->Fetch();
            uint32 species = fields[0].GetUInt32();
            uint8 quality  = fields[1].GetUInt8();

            if (!sBattlePetSpeciesStore.LookupEntry(species))
            {
                TC_LOG_ERROR("sql.sql", "Table `battlepet_template` has a not existing battle pet species %u, skipped.", species);
                continue;
            }

            if (quality > ITEM_QUALITY_LEGENDARY)
            {
                TC_LOG_ERROR("sql.sql", "Table `battlepet_template` has an invalid quality %u for species %u, skipped.", quality, species);
                continue;
            }

            m_minQuality[species] = quality;
        } while (result->NextRow());
    }
    else
        TC_LOG_ERROR("server.loading", ">> Loaded 0 battle pet templates. DB table `battlepet_template` is empty.");

    // the pets of the trainers are never found in the wild
    std::set<uint32> trainerSpecies;
    for (auto&& trainerTeam : sObjectMgr->GetPetBattleTrainerTeams())
        for (auto&& member : trainerTeam.second)
            trainerSpecies.insert(member.Species);

    auto canBeWild = [&](uint32 species)
    {
        return m_minQuality.find(species) != m_minQuality.end() && trainerSpecies.find(species) == trainerSpecies.end();
    };

    // creatures that are battle pets themselves and critters that can turn into one
    std::unordered_map<uint32, BattlePetSpeciesEntry const*> speciesByCreature;
    for (uint32 i = 0; i < sBattlePetSpeciesStore.GetNumRows(); ++i)
        if (auto speciesEntry = sBattlePetSpeciesStore.LookupEntry(i))
            if (speciesEntry->Source == BATTLE_PET_SOURCE_WILD && canBeWild(speciesEntry->SpeciesId))
                speciesByCreature[speciesEntry->NpcId] = speciesEntry;

    if (QueryResult result = WorldDatabase.Query("SELECT CreatureID, Species FROM creature_to_wild_pet"))
    {
        do
        {
            Field* fields = result->Fetch();
            uint32 entry   = fields[0].GetUInt32();
            uint32 species = fields[1].GetUInt32();

            if (!sObjectMgr->GetCreatureTemplate(entry))
            {
                TC_LOG_ERROR("sql.sql", "Table `creature_to_wild_pet` has a not existing creature entry %u, skipped.", entry);
                continue;
            }

            auto speciesEntry = sBattlePetSpeciesStore.LookupEntry(species);
            if (!speciesEntry || !sObjectMgr->GetCreatureTemplate(speciesEntry->NpcId))
            {
                TC_LOG_ERROR("sql.sql", "Table `creature_to_wild_pet` has an invalid battle pet species %u for creature entry %u, skipped.", species, entry);
                continue;
            }

            if (canBeWild(species))
                speciesByCreature.emplace(entry, speciesEntry);
        } while (result->NextRow());
    }
    else
        TC_LOG_ERROR("server.loading", ">> Loaded 0 critters that turn into wild battle pets. DB table `creature_to_wild_pet` is empty.");

    if (speciesByCreature.empty())
        return;

    std::ostringstream entries;
    for (auto&& creature : speciesByCreature)
        entries << (entries.tellp() > 0 ? "," : "") << creature.first;

    QueryResult result = WorldDatabase.PQuery("SELECT guid, zoneId FROM creature WHERE id IN (%s)", entries.str().c_str());
    if (!result)
    {
        TC_LOG_ERROR("server.loading", ">> Loaded 0 wild battle pet spawns.");
        return;
    }

    uint32 count = 0;
    uint32 zoneCount = 0;

    do
    {
        Field* fields = result->Fetch();
        uint32 spawnId = fields[0].GetUInt32();
        uint32 zoneId  = fields[1].GetUInt32();

        CreatureData const* data = sObjectMgr->GetCreatureData(spawnId);
        if (!data)
            continue;

        // only the open world has wild battle pets
        MapEntry const* mapEntry = sMapStore.LookupEntry(data->mapId);
        if (!mapEntry || mapEntry->Instanceable())
            continue;

        if (!zoneId)
            zoneId = sMapMgr->GetZoneId(data->phaseMask, data->mapId, data->posX, data->posY, data->posZ);

        AreaTableEntry const* zoneEntry = GetBattlePetZone(zoneId);
        if (!zoneEntry)
            continue;

        BattlePetSpeciesEntry const* speciesEntry = speciesByCreature[data->id];
        MapState& state = m_maps[data->mapId];

        Zone& zone = state.Zones[zoneEntry->ID];
        if (zone.Pools.empty())
        {
            zone.MinLevel = std::min<uint32>(zoneEntry->WildBattlePetMinLevel, BATTLE_PET_MAX_LEVEL);
            zone.MaxLevel = std::min<uint32>(std::max(zoneEntry->WildBattlePetMinLevel, zoneEntry->WildBattlePetMaxLevel), BATTLE_PET_MAX_LEVEL);
            ++zoneCount;
        }

        Pool& pool = zone.Pools[data->id];
        pool.ParentZone = &zone;
        pool.Species = speciesEntry;
        pool.ReplacesCreature = speciesEntry->NpcId != data->id;
        ++pool.SpawnCount;
        pool.MaxReplaced = pool.ReplacesCreature ? GetMaxReplaced(pool.SpawnCount) : 0;

        state.Spawns[spawnId] = &pool;
        ++count;
    } while (result->NextRow());

    TC_LOG_INFO("server.loading", ">> Loaded %u wild battle pet spawns in %u zones in %u ms", count, zoneCount, GetMSTimeDiffToNow(oldMSTime));
}

void BattlePetSpawnMgr::Update(uint32 diff)
{
    m_updateTimer += diff;
    if (m_updateTimer < BATTLE_PET_SPAWN_MGR_UPDATE)
        return;

    m_updateTimer = 0;

    for (auto&& state : m_maps)
        if (Map* map = sMapMgr->FindBaseMap(state.first))
            ReplaceCreatures(state.second, map);
}

BattlePetSpawnMgr::MapState* BattlePetSpawnMgr::GetMapState(uint32 mapId)
{
    auto itr = m_maps.find(mapId);
    return itr != m_maps.end() ? &itr->second : nullptr;
}

BattlePetSpawnMgr::MapState const* BattlePetSpawnMgr::GetMapState(uint32 mapId) const
{
    auto itr = m_maps.find(mapId);
    return itr != m_maps.end() ? &itr->second : nullptr;
}

BattlePetSpawnMgr::Pool* BattlePetSpawnMgr::GetPool(MapState& state, Creature const* creature)
{
    if (!creature->GetSpawnId())
        return nullptr;

    auto itr = state.Spawns.find(creature->GetSpawnId());
    return itr != state.Spawns.end() ? itr->second : nullptr;
}

WildBattlePet const* BattlePetSpawnMgr::GetWildBattlePet(Creature const* creature) const
{
    MapState const* state = GetMapState(creature->GetMapId());
    if (!state)
        return nullptr;

    auto itr = state->ActivePets.find(creature->GetGUID());
    return itr != state->ActivePets.end() ? &itr->second.BattlePet : nullptr;
}

WildBattlePet BattlePetSpawnMgr::GenerateTeamMember(Creature const* creature) const
{
    MapState const* state = GetMapState(creature->GetMapId());
    if (!state)
        return {};

    auto itr = state->ActivePets.find(creature->GetGUID());
    if (itr == state->ActivePets.end())
        return {};

    // legendary battle pets always fight alone
    std::vector<Pool const*> pools;
    for (auto&& pool : itr->second.ParentPool->ParentZone->Pools)
        if (m_minQuality.at(pool.second.Species->SpeciesId) != ITEM_QUALITY_LEGENDARY)
            pools.push_back(&pool.second);

    if (pools.empty())
        return {};

    return GenerateBattlePet(*Trinity::Containers::SelectRandomContainerElement(pools));
}

WildBattlePet BattlePetSpawnMgr::GenerateBattlePet(Pool const& pool) const
{
    uint8 minQuality = m_minQuality.at(pool.Species->SpeciesId);

    WildBattlePet battlePet;
    battlePet.Species = pool.Species;
    battlePet.Quality = std::max(RollQuality(), minQuality);
    battlePet.Breed   = sObjectMgr->BattlePetGetRandomBreed(pool.Species->SpeciesId);
    battlePet.Level   = minQuality == ITEM_QUALITY_LEGENDARY ? uint8(BATTLE_PET_MAX_LEVEL)
        : uint8(urand(pool.ParentZone->MinLevel, pool.ParentZone->MaxLevel));

    return battlePet;
}

void BattlePetSpawnMgr::OnAddToWorld(Creature* creature)
{
    MapState* state = GetMapState(creature->GetMapId());
    if (!state)
        return;

    Pool* pool = GetPool(*state, creature);
    if (!pool)
        return;

    if (pool->ReplacesCreature)
        pool->Candidates.insert(creature->GetGUID());
    // a dead creature becomes a battle pet when it respawns
    else if (creature->IsAlive())
        MakeWildBattlePet(*state, creature, pool);
}

void BattlePetSpawnMgr::OnRemoveFromWorld(Creature* creature)
{
    MapState* state = GetMapState(creature->GetMapId());
    if (!state)
        return;

    ReleaseBattlePet(*state, creature->GetMap(), creature->GetGUID());

    Pool* pool = GetPool(*state, creature);
    if (!pool || !pool->ReplacesCreature)
        return;

    pool->Candidates.erase(creature->GetGUID());

    // the grid of the critter is unloaded, its battle pet can stand in another grid and stays there
    auto itr = state->ReplacedCreatures.find(creature->GetGUID());
    if (itr != state->ReplacedCreatures.end())
    {
        state->ActivePets[itr->second].ReplacedCreature.Clear();
        state->ReplacedCreatures.erase(itr);
    }
}

void BattlePetSpawnMgr::OnRespawn(Creature* creature)
{
    MapState* state = GetMapState(creature->GetMapId());
    if (!state)
        return;

    // battle pet that has won its battle
    auto itr = state->ActivePets.find(creature->GetGUID());
    if (itr != state->ActivePets.end())
    {
        UpdateCreature(creature, itr->second.BattlePet);
        return;
    }

    if (Pool* pool = GetPool(*state, creature))
        if (!pool->ReplacesCreature && creature->IsInWorld())
            MakeWildBattlePet(*state, creature, pool);
}

void BattlePetSpawnMgr::OnCorpseRemoved(Creature* creature)
{
    MapState* state = GetMapState(creature->GetMapId());
    if (!state)
        return;

    // creatures also disappear during the battle, they are still needed afterwards
    auto itr = state->ActivePets.find(creature->GetGUID());
    if (itr == state->ActivePets.end() || itr->second.InBattle)
        return;

    ReleaseBattlePet(*state, creature->GetMap(), creature->GetGUID());

    // a creature that took the place of a critter doesn't respawn, the critter does
    if (!creature->GetSpawnId())
        creature->AddObjectToRemoveList();
}

bool BattlePetSpawnMgr::CanRespawn(Creature const* creature) const
{
    MapState const* state = GetMapState(creature->GetMapId());
    if (!state)
        return true;

    if (state->ReplacedCreatures.find(creature->GetGUID()) != state->ReplacedCreatures.end())
        return false;

    auto itr = state->ActivePets.find(creature->GetGUID());
    return itr == state->ActivePets.end() || !itr->second.InBattle;
}

void BattlePetSpawnMgr::EnteredBattle(Creature* creature)
{
    MapState* state = GetMapState(creature->GetMapId());
    if (!state)
        return;

    auto itr = state->ActivePets.find(creature->GetGUID());
    if (itr == state->ActivePets.end())
        return;

    // the creature can't be seen in the world until the battle is over
    itr->second.InBattle = true;
    creature->ForcedDespawn();
}

void BattlePetSpawnMgr::LeftBattle(uint32 mapId, ObjectGuid guid, bool killed)
{
    MapState* state = GetMapState(mapId);
    if (!state)
        return;

    // the creature is gone if its grid was unloaded during the battle
    auto itr = state->ActivePets.find(guid);
    if (itr == state->ActivePets.end())
        return;

    Map* map = sMapMgr->FindBaseMap(mapId);
    Creature* creature = map ? map->GetCreature(guid) : nullptr;
    if (!creature)
        return;

    if (!killed)
    {
        // the wild battle pet has defeated the player or the battle was abandoned
        creature->Respawn(true);

        itr = state->ActivePets.find(guid);
        if (itr != state->ActivePets.end())
            itr->second.InBattle = false;
        return;
    }

    ReleaseBattlePet(*state, map, guid);

    if (creature->GetSpawnId())
        StartRespawn(creature);
    else
        creature->AddObjectToRemoveList();
}

void BattlePetSpawnMgr::MakeWildBattlePet(MapState& state, Creature* creature, Pool* pool, ObjectGuid replacedCreature /*= ObjectGuid::Empty*/)
{
    ActivePet& activePet = state.ActivePets[creature->GetGUID()];
    activePet.BattlePet = GenerateBattlePet(*pool);
    activePet.ParentPool = pool;
    activePet.ReplacedCreature = replacedCreature;
    activePet.InBattle = false;

    UpdateCreature(creature, activePet.BattlePet);
}

void BattlePetSpawnMgr::UpdateCreature(Creature* creature, WildBattlePet const& battlePet)
{
    creature->SetFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_WILDPET_CAPTURABLE);
    creature->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);
    creature->SetUInt32Value(UNIT_FIELD_WILD_BATTLE_PET_LEVEL, battlePet.Level);
}

void BattlePetSpawnMgr::ReplaceCreatures(MapState& state, Map* map)
{
    for (auto&& zone : state.Zones)
    {
        for (auto&& poolPair : zone.second.Pools)
        {
            Pool& pool = poolPair.second;
            if (pool.Replaced >= pool.MaxReplaced || pool.Candidates.empty())
                continue;

            std::vector<Creature*> creatures;
            for (auto&& guid : pool.Candidates)
                if (state.ReplacedCreatures.find(guid) == state.ReplacedCreatures.end())
                    if (Creature* creature = map->GetCreature(guid))
                        if (creature->IsAlive() && !creature->IsInCombat())
                            creatures.push_back(creature);

            size_t count = std::min<size_t>(creatures.size(), pool.MaxReplaced - pool.Replaced);
            for (size_t i = 0; i < count; ++i)
            {
                std::swap(creatures[i], creatures[urand(i, creatures.size() - 1)]);
                ReplaceCreature(state, creatures[i], &pool);
            }
        }
    }
}

bool BattlePetSpawnMgr::ReplaceCreature(MapState& state, Creature* creature, Pool* pool)
{
    Map* map = creature->GetMap();
    Position const position = creature->GetPosition();

    Creature* replacement = new Creature();
    if (!replacement->Create(map->GenerateLowGuid<HighGuid::Unit>(), map, creature->GetPhaseMask(), pool->Species->NpcId, 0, 0,
        position.GetPositionX(), position.GetPositionY(), position.GetPositionZ(), position.GetOrientation()))
    {
        delete replacement;
        return false;
    }

    if (CreatureData const* data = creature->GetCreatureData())
        if (data->phaseid)
            replacement->SetPhased(data->phaseid, false, true);

    replacement->SetHomePosition(position);

    // the battle pet moves around like the critter, but doesn't follow its waypoints
    if (creature->GetDefaultMovementType() != IDLE_MOTION_TYPE)
    {
        replacement->SetWanderDistance(creature->GetWanderDistance() > 0.0f ? creature->GetWanderDistance() : 5.0f);
        replacement->SetDefaultMovementType(RANDOM_MOTION_TYPE);
    }

    if (!map->AddToMap(replacement))
    {
        delete replacement;
        return false;
    }

    MakeWildBattlePet(state, replacement, pool, creature->GetGUID());
    state.ReplacedCreatures[creature->GetGUID()] = replacement->GetGUID();
    ++pool->Replaced;

    // the critter stays away as long as its battle pet exists, see CanRespawn
    creature->ForcedDespawn();
    return true;
}

// forgets the battle pet of a creature and lets the critter come back that was replaced by it
void BattlePetSpawnMgr::ReleaseBattlePet(MapState& state, Map* map, ObjectGuid guid)
{
    auto itr = state.ActivePets.find(guid);
    if (itr == state.ActivePets.end())
        return;

    Pool* pool = itr->second.ParentPool;
    ObjectGuid replacedCreature = itr->second.ReplacedCreature;
    state.ActivePets.erase(itr);

    if (!pool->ReplacesCreature)
        return;

    --pool->Replaced;

    if (!replacedCreature)
        return;

    state.ReplacedCreatures.erase(replacedCreature);

    if (Creature* creature = map->GetCreature(replacedCreature))
        StartRespawn(creature);
}
