-- Brewfest: the Dark Iron attack on the camps in Durotar and Dun Morogh. Nothing ever started it, and the old lists held the
-- places of a camp that has moved since.

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (23703, 23894, 23700, 23702, 23706, 24372, 24373, -84635, -399977, -399978);
DELETE FROM `smart_scripts` WHERE `source_type` = 9 AND `entryorguid` IN (2370300, 2370301, 2370302, 2370303, 2389400, 2453600, 2453601, 2453602);

UPDATE `creature_template` SET `AIName` = '', `ScriptName` = 'npc_brewfest_dark_iron_generator' WHERE `entry` = 23703;
UPDATE `creature_template` SET `AIName` = '', `ScriptName` = 'npc_brewfest_dark_iron_mole_machine' WHERE `entry` = 23894;
UPDATE `creature_template` SET `AIName` = '', `ScriptName` = 'npc_brewfest_dark_iron_guzzler' WHERE `entry` = 23709;
UPDATE `creature_template` SET `AIName` = '', `ScriptName` = 'npc_brewfest_festive_keg' WHERE `entry` IN (23700, 23702, 23706, 24372, 24373);
-- The herald comes with each attack. Two stood there all year, one of them where the camp no longer is.
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 24536;
DELETE FROM `creature_addon` WHERE `guid` IN (399977, 399978);
DELETE FROM `creature` WHERE `guid` IN (399977, 399978) AND `id` = 24536;

-- The kegs only wear the marker during an attack
UPDATE `creature_template_addon` SET `auras` = NULL WHERE `entry` IN (23700, 23702, 23706, 24372, 24373) AND `auras` = '42761';

-- Dun Morogh: the kegs and the start of the attack
DELETE FROM `creature` WHERE `guid` IN (9872250, 9872251, 9872252, 9872253);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`) VALUES
(9872250, 23700, 0, 1, 1, 1, 65535, -5185.2, -599.745, 397.176, 3.20224, 120),
(9872251, 23702, 0, 1, 1, 1, 65535, -5159.68, -630.607, 397.198, 4.5492, 120),
(9872252, 23703, 0, 1, 1, 1, 65535, -5155.98, -606.85, 398.343, 2.1341, 120),
(9872253, 23706, 0, 1, 1, 1, 65535, -5147.12, -577.279, 397.177, 0.834262, 120);
DELETE FROM `game_event_creature` WHERE `guid` IN (9872250, 9872251, 9872252, 9872253);
INSERT INTO `game_event_creature` (`eventEntry`, `guid`) VALUES
(26, 9872250), (26, 9872251), (26, 9872252), (26, 9872253);

-- The barkers shout about their super brew when an attack begins and cheer the crowd on until it is over
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (23685, 24492, 24493);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(23685, 0, 0, 0, 22, 0, 100, 0, 101, 5000, 5000, 0, 11, 42518, 2, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Gordok Brew Barker - On Wave - Cast Create Complimentary Brewfest Sampler'),
(23685, 0, 1, 0, 1, 0, 100, 0, 30000, 45000, 180000, 240000, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Gordok Brew Barker - Out Of Combat - Say Line 0'),
(23685, 0, 2, 3, 38, 0, 100, 0, 3, 3, 0, 0, 22, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Gordok Brew Barker - On Attack Begins - Set Event Phase 1'),
(23685, 0, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 1, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Gordok Brew Barker - On Attack Begins - Say Line 1'),
(23685, 0, 4, 0, 1, 1, 100, 0, 10000, 35000, 45000, 50000, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Gordok Brew Barker - During The Attack - Say Line 0'),
(23685, 0, 5, 0, 38, 0, 100, 0, 4, 4, 0, 0, 22, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Gordok Brew Barker - On Attack Ends - Set Event Phase 0'),
(24492, 0, 0, 0, 22, 0, 100, 0, 101, 5000, 5000, 0, 11, 42518, 2, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Drohn''s Distillery Barker - On Wave - Cast Create Complimentary Brewfest Sampler'),
(24492, 0, 1, 0, 1, 0, 100, 0, 30000, 45000, 180000, 240000, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Drohn''s Distillery Barker - Out Of Combat - Say Line 0'),
(24492, 0, 2, 3, 38, 0, 100, 0, 3, 3, 0, 0, 22, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Drohn''s Distillery Barker - On Attack Begins - Set Event Phase 1'),
(24492, 0, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 1, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Drohn''s Distillery Barker - On Attack Begins - Say Line 1'),
(24492, 0, 4, 0, 1, 1, 100, 0, 10000, 35000, 45000, 50000, 1, 2, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Drohn''s Distillery Barker - During The Attack - Say Line 2'),
(24492, 0, 5, 0, 38, 0, 100, 0, 4, 4, 0, 0, 22, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Drohn''s Distillery Barker - On Attack Ends - Set Event Phase 0'),
(24493, 0, 0, 0, 22, 0, 100, 0, 101, 5000, 5000, 0, 11, 42518, 2, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'T''chali''s Voodoo Brewery Barker - On Wave - Cast Create Complimentary Brewfest Sampler'),
(24493, 0, 1, 0, 1, 0, 100, 0, 30000, 45000, 180000, 240000, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'T''chali''s Voodoo Brewery Barker - Out Of Combat - Say Line 0'),
(24493, 0, 2, 3, 38, 0, 100, 0, 3, 3, 0, 0, 22, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'T''chali''s Voodoo Brewery Barker - On Attack Begins - Set Event Phase 1'),
(24493, 0, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 1, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'T''chali''s Voodoo Brewery Barker - On Attack Begins - Say Line 1'),
(24493, 0, 4, 0, 1, 1, 100, 0, 10000, 35000, 45000, 50000, 1, 2, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'T''chali''s Voodoo Brewery Barker - During The Attack - Say Line 2'),
(24493, 0, 5, 0, 38, 0, 100, 0, 4, 4, 0, 0, 22, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'T''chali''s Voodoo Brewery Barker - On Attack Ends - Set Event Phase 0');

-- Drinking the free sampler throws the mug at a dwarf or at the S.T.O.U.T. in front of the player. Before, every sip counted
-- as a hit for "Chug and Chuck!", wherever the player stood.
DELETE FROM `spell_linked_spell` WHERE `spell_trigger` = 42436 AND `spell_effect` = 47173;
DELETE FROM `spell_script_names` WHERE `spell_id` = 42436;
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(42436, 'spell_brewfest_drink');

-- The mugs that fly around a player with a super brew were only allowed to come from a guzzler
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 17 AND `SourceEntry` = 42794 AND `ConditionTypeOrReference` = 31;
