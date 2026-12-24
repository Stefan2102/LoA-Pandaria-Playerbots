/*
* This file is part of the Pandaria 5.4.8 Project. See THANKS file for Copyright information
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

#ifndef BATTLE_PET_SPAWN_MGR
#define BATTLE_PET_SPAWN_MGR

#include "Common.h"
#include "ObjectGuid.h"
#include <unordered_map>
#include <unordered_set>

class Creature;
class Map;
struct BattlePetSpeciesEntry;

#define BATTLE_PET_SPAWN_MGR_UPDATE 2000

// the battle pet a creature in the world stands for
struct WildBattlePet
{
    BattlePetSpeciesEntry const* Species = nullptr;
    uint8 Level = 1;
    uint8 Quality = 0;
    uint8 Breed = 0;
};

// Handles the wild battle pets of the open world.
//
// Every spawn of a wild battle pet creature is a battle pet itself. Some ordinary critters (creature_to_wild_pet) can
// turn into a battle pet as well: a part of the critters in a zone is replaced by the creature of the battle pet, and
// the critter only comes back after its battle pet is gone.
//
// The levels come from the zone the creature spawns in. The state of a map is only touched while this map is updated or
// from the world thread, so it doesn't need a lock.
class BattlePetSpawnMgr
{
public:
    static BattlePetSpawnMgr* instance()
    {
        static BattlePetSpawnMgr _instance;
        return &_instance;
    }

    void Initialise();
    void Update(uint32 diff);

    WildBattlePet const* GetWildBattlePet(Creature const* creature) const;
    // battle pet of the same zone that joins the battle of the creature, Species is not set if the zone has none
    WildBattlePet GenerateTeamMember(Creature const* creature) const;

    void OnAddToWorld(Creature* creature);
    void OnRemoveFromWorld(Creature* creature);
    void OnRespawn(Creature* creature);
    void OnCorpseRemoved(Creature* creature);
    bool CanRespawn(Creature const* creature) const;

    void EnteredBattle(Creature* creature);
    void LeftBattle(uint32 mapId, ObjectGuid guid, bool killed);

private:
    struct Zone;

    // all spawns of one creature entry in a zone
    struct Pool
    {
        Zone const* ParentZone = nullptr;
        BattlePetSpeciesEntry const* Species = nullptr;
        bool ReplacesCreature = false;                      // critter that is replaced by the creature of the battle pet
        uint32 SpawnCount = 0;
        uint32 MaxReplaced = 0;
        uint32 Replaced = 0;
        std::unordered_set<ObjectGuid> Candidates;          // critters in the world
    };

    struct Zone
    {
        uint8 MinLevel = 0;
        uint8 MaxLevel = 0;
        std::map<uint32, Pool> Pools;                       // by creature entry
    };

    struct ActivePet
    {
        WildBattlePet BattlePet;
        Pool* ParentPool = nullptr;
        ObjectGuid ReplacedCreature;                        // empty if the creature is a battle pet itself
        bool InBattle = false;
    };

    struct MapState
    {
        std::map<uint32, Zone> Zones;
        std::unordered_map<uint32, Pool*> Spawns;           // by spawn id
        std::unordered_map<ObjectGuid, ActivePet> ActivePets;
        std::unordered_map<ObjectGuid, ObjectGuid> ReplacedCreatures;   // critter -> creature of the battle pet
    };

    MapState* GetMapState(uint32 mapId);
    MapState const* GetMapState(uint32 mapId) const;
    static Pool* GetPool(MapState& state, Creature const* creature);

    WildBattlePet GenerateBattlePet(Pool const& pool) const;
    void MakeWildBattlePet(MapState& state, Creature* creature, Pool* pool, ObjectGuid replacedCreature = ObjectGuid::Empty);
    static void UpdateCreature(Creature* creature, WildBattlePet const& battlePet);
    void ReplaceCreatures(MapState& state, Map* map);
    bool ReplaceCreature(MapState& state, Creature* creature, Pool* pool);
    void ReleaseBattlePet(MapState& state, Map* map, ObjectGuid guid);

    std::unordered_map<uint32, MapState> m_maps;
    std::unordered_map<uint32, uint8> m_minQuality;         // by species
    uint32 m_updateTimer = 0;
};

#define sBattlePetSpawnMgr BattlePetSpawnMgr::instance()

#endif
