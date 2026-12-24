-- Elwynn Forest: class quests and the set-up of the Darkmoon Faire

-- Each class has its own letter from Marshal McBride and its own first quest from the class trainer. The letters and trainer
-- quests did not wait for the step before them, so a mage could also take the quests of a paladin or a priest.
INSERT IGNORE INTO `quest_template_addon` (`ID`) VALUES
    (3100), (3101), (3102), (3103), (3104), (3105), (26910), (26913), (26914), (26915), (26916), (26917), (26918), (26919);
UPDATE `quest_template_addon` SET `PrevQuestID` = 28774 WHERE `ID` = 3100; -- Simple Letter
UPDATE `quest_template_addon` SET `PrevQuestID` = 28770 WHERE `ID` = 3101; -- Consecrated Letter
UPDATE `quest_template_addon` SET `PrevQuestID` = 28772 WHERE `ID` = 3102; -- Encrypted Letter
UPDATE `quest_template_addon` SET `PrevQuestID` = 28771 WHERE `ID` = 3103; -- Hallowed Letter
UPDATE `quest_template_addon` SET `PrevQuestID` = 28769 WHERE `ID` = 3104; -- Glyphic Letter
UPDATE `quest_template_addon` SET `PrevQuestID` = 28773 WHERE `ID` = 3105; -- Tainted Letter
UPDATE `quest_template_addon` SET `PrevQuestID` = 28759 WHERE `ID` = 26910; -- Etched Letter
UPDATE `quest_template_addon` SET `PrevQuestID` = 3100 WHERE `ID` = 26913; -- Charging into Battle
UPDATE `quest_template_addon` SET `PrevQuestID` = 3105 WHERE `ID` = 26914; -- Corruption
UPDATE `quest_template_addon` SET `PrevQuestID` = 3102 WHERE `ID` = 26915; -- The Deepest Cut
UPDATE `quest_template_addon` SET `PrevQuestID` = 3104 WHERE `ID` = 26916; -- Mastering the Arcane
UPDATE `quest_template_addon` SET `PrevQuestID` = 26910 WHERE `ID` = 26917; -- The Hunter's Path
UPDATE `quest_template_addon` SET `PrevQuestID` = 3101 WHERE `ID` = 26918; -- The Power of the Light
UPDATE `quest_template_addon` SET `PrevQuestID` = 3103 WHERE `ID` = 26919; -- Learning the Word

-- The Darkmoon Faire is announced and set up near Goldshire in the two days before it opens
DELETE FROM `game_event` WHERE `eventEntry` = 121;
INSERT INTO `game_event` (`eventEntry`, `start_time`, `end_time`, `occurence`, `length`, `holiday`, `holidayStage`, `description`, `world_event`, `announce`) VALUES
(121, '2010-01-01 00:00:00', '2037-12-31 16:59:00', 40320, 2880, 479, 1, 'Darkmoon Faire - Setup', 0, 2);

DELETE FROM `game_event_creature` WHERE `guid` IN (9850659, 9850660, 9850661, 9850662, 9850663);
DELETE FROM `creature_addon` WHERE `guid` IN (9850659, 9850660, 9850661, 9850662, 9850663);
DELETE FROM `creature` WHERE `guid` IN (9850659, 9850660, 9850661, 9850662, 9850663);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawntimesecs_max`, `wander_distance`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `unit_flags2`) VALUES
(9850659, 14849, 0, 12, 87, 1, 65535, 0, 2, -9529.17, 79.8368, 58.9648, 5.39307, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(9850660, 14849, 0, 12, 87, 1, 65535, 0, 2, -9518.82, 87.1528, 59.4253, 2.58309, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(9850661, 14849, 0, 12, 87, 1, 65535, 0, 2, -9552.04, 90.0521, 59.0514, 6.0912, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(9850662, 14849, 0, 12, 87, 1, 65535, 0, 2, -9528.14, 88.6701, 58.9648, 6.0912, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(9850663, 54345, 0, 12, 87, 1, 65535, 0, 1, -9550.51, 99.9149, 58.9648, 5.51524, 120, 0, 0, 1, 0, 0, 0, 0, 0);
INSERT INTO `game_event_creature` (`eventEntry`, `guid`) VALUES
(121, 9850659),
(121, 9850660),
(121, 9850661),
(121, 9850662),
(121, 9850663);

DELETE FROM `game_event_gameobject` WHERE `guid` IN (
    578963, 578964, 578965, 578966, 578967, 578968, 578969, 578970, 578971, 578972, 578973, 578975, 578976, 578977,
    578978, 578979, 578980, 578981, 578982, 578983, 578984, 578985, 578986, 578987, 578988, 578989, 578990, 578991,
    578992, 578993, 578994, 578995, 578996, 578997);
DELETE FROM `gameobject` WHERE `guid` IN (
    578963, 578964, 578965, 578966, 578967, 578968, 578969, 578970, 578971, 578972, 578973, 578975, 578976, 578977,
    578978, 578979, 578980, 578981, 578982, 578983, 578984, 578985, 578986, 578987, 578988, 578989, 578990, 578991,
    578992, 578993, 578994, 578995, 578996, 578997);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
(578963, 179964, 0, 12, 87, 1, 65535, -9526.08, 71.0193, 59.3331, 6.19592, 0, 0, -0.043619, 0.999048, 120, 0, 0),
(578964, 179965, 0, 12, 87, 1, 65535, -9525.58, 74.3319, 58.8819, 6.19592, 0, 0, -0.043619, 0.999048, 120, 0, 0),
(578965, 179965, 0, 12, 87, 1, 65535, -9526.76, 68.6632, 58.9328, 6.19592, 0, 0, -0.043619, 0.999048, 120, 0, 0),
(578966, 179967, 0, 12, 87, 1, 65535, -9541.25, 72.0608, 58.7246, 4.99164, 0, 0, -0.601814, 0.798636, 120, 0, 0),
(578967, 179967, 0, 12, 87, 1, 65535, -9536.39, 100.191, 58.8535, 3.17653, 0, 0, -0.999847, 0.017469, 120, 0, 0),
(578968, 179967, 0, 12, 87, 1, 65535, -9554, 83.0503, 58.8912, 5.46288, 0, 0, -0.398748, 0.91706, 120, 0, 0),
(578969, 179967, 0, 12, 87, 1, 65535, -9535.72, 99.5191, 58.8535, 4.36332, 0, 0, -0.819152, 0.573577, 120, 0, 0),
(578970, 179967, 0, 12, 87, 1, 65535, -9542.06, 71.4288, 58.7246, 2.75761, 0, 0, 0.981627, 0.190812, 120, 0, 0),
(578971, 179967, 0, 12, 87, 1, 65535, -9536.64, 99.2969, 58.8447, 4.4855, 0, 0, -0.782608, 0.622515, 120, 0, 0),
(578972, 179968, 0, 12, 87, 1, 65535, -9539.65, 101.741, 59.5289, 0.523598, 0, 0, 0.258819, 0.965926, 120, 0, 0),
(578973, 179968, 0, 12, 87, 1, 65535, -9552.17, 80.6927, 58.8824, 6.21337, 0, 0, -0.034899, 0.999391, 120, 0, 0),
(578975, 179968, 0, 12, 87, 1, 65535, -9539.83, 102.264, 58.8345, 0.523598, 0, 0, 0.258819, 0.965926, 120, 0, 0),
(578976, 179968, 0, 12, 87, 1, 65535, -9540.53, 101.852, 58.8345, 3.6652, 0, 0, -0.965925, 0.258821, 120, 0, 0),
(578977, 179969, 0, 12, 87, 1, 65535, -9553.37, 84.9618, 60.1415, 0.296705, 0, 0, 0.147809, 0.989016, 120, 0, 0),
(578978, 179969, 0, 12, 87, 1, 65535, -9538.82, 71.6944, 58.7246, 5.63741, 0, 0, -0.317305, 0.948324, 120, 0, 0),
(578979, 179969, 0, 12, 87, 1, 65535, -9539.51, 70.3681, 59.9677, 1.41372, 0, 0, 0.649447, 0.760406, 120, 0, 0),
(578980, 179970, 0, 12, 87, 1, 65535, -9539.98, 71.9601, 58.7246, 1.90241, 0, 0, 0.814116, 0.580703, 120, 0, 0),
(578981, 179972, 0, 12, 87, 1, 65535, -9553.36, 85.7552, 58.9062, 1.88495, 0, 0, 0.809016, 0.587786, 120, 0, 0),
(578982, 179972, 0, 12, 87, 1, 65535, -9538.9, 70.1667, 58.7246, 1.74533, 0, 0, 0.766044, 0.642789, 120, 0, 0),
(578983, 179972, 0, 12, 87, 1, 65535, -9553.13, 84.2118, 58.8919, 5.44543, 0, 0, -0.406736, 0.913545, 120, 0, 0),
(578984, 179972, 0, 12, 87, 1, 65535, -9540.48, 70.6476, 58.7246, 1.15192, 0, 0, 0.544639, 0.838671, 120, 0, 0),
(578985, 179976, 0, 12, 87, 1, 65535, -9538.51, 99.6944, 58.8345, 3.94445, 0, 0, -0.920505, 0.390732, 120, 0, 0),
(578986, 179977, 0, 12, 87, 1, 65535, -9538.79, 71.658, 59.3566, 1.76278, 0, 0, 0.771625, 0.636078, 120, 0, 0),
(578987, 179977, 0, 12, 87, 1, 65535, -9535.7, 99.5139, 59.8467, 1.46608, 0, 0, 0.66913, 0.743145, 120, 0, 0),
(578988, 180007, 0, 12, 87, 1, 65535, -9520.1, 87.7656, 59.2261, 3.28124, 0, 0, -0.997563, 0.069766, 120, 0, 0),
(578989, 180007, 0, 12, 87, 1, 65535, -9550.55, 89.7396, 59.0573, 0.558504, 0, 0, 0.275637, 0.961262, 120, 0, 0),
(578990, 180007, 0, 12, 87, 1, 65535, -9526.65, 88.3194, 58.913, 0.558504, 0, 0, 0.275637, 0.961262, 120, 0, 0),
(578991, 180007, 0, 12, 87, 1, 65535, -9528.23, 78.6858, 58.8815, 6.07375, 0, 0, -0.104528, 0.994522, 120, 0, 0),
(578992, 180026, 0, 12, 87, 1, 65535, -9525.46, 71.1421, 58.898, 2.96704, 0, 0, 0.996194, 0.087165, 120, 0, 0),
(578993, 180046, 0, 12, 87, 1, 65535, -9551.39, 100.929, 58.8921, 6.02139, 0, 0, -0.130526, 0.991445, 120, 0, 0),
(578994, 180047, 0, 12, 87, 1, 65535, -9551.03, 101.832, 58.8894, 5.75959, 0, 0, -0.258819, 0.965926, 120, 0, 0),
(578995, 180048, 0, 12, 87, 1, 65535, -9551.08, 101.769, 59.3969, 6.19592, 0, 0, -0.043619, 0.999048, 120, 0, 0),
(578996, 180050, 0, 12, 87, 1, 65535, -9550.9, 101.821, 59.4166, 5.35816, 0, 0, -0.446198, 0.894934, 120, 0, 0),
(578997, 209571, 0, 12, 87, 1, 65535, -9546.88, 105.486, 60.8141, 0.122173, 0, 0, 0.061048, 0.998135, 120, 0, 0);
INSERT INTO `game_event_gameobject` (`eventEntry`, `guid`) VALUES
(121, 578963),
(121, 578964),
(121, 578965),
(121, 578966),
(121, 578967),
(121, 578968),
(121, 578969),
(121, 578970),
(121, 578971),
(121, 578972),
(121, 578973),
(121, 578975),
(121, 578976),
(121, 578977),
(121, 578978),
(121, 578979),
(121, 578980),
(121, 578981),
(121, 578982),
(121, 578983),
(121, 578984),
(121, 578985),
(121, 578986),
(121, 578987),
(121, 578988),
(121, 578989),
(121, 578990),
(121, 578991),
(121, 578992),
(121, 578993),
(121, 578994),
(121, 578995),
(121, 578996),
(121, 578997);

-- Darkmoon Carnies chat with passers-by and carry different tools. Each one gets one of six looks
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 14849 AND `ScriptName` = '';
DELETE FROM `smart_scripts` WHERE (`entryorguid` = 14849 AND `source_type` = 0) OR (`entryorguid` BETWEEN 1484900 AND 1484905 AND `source_type` = 9);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(14849, 0, 0, 0, 10, 0, 30, 0, 1, 20, 30000, 60000, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Darkmoon Carnie - Out of Combat, Player Near - Say Line 0'),
(14849, 0, 1, 0, 1, 0, 100, 0, 0, 60000, 60000, 180000, 0, 1, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Darkmoon Carnie - Out of Combat - Say Line 2'),
(14849, 0, 2, 0, 11, 0, 100, 0, 0, 0, 0, 0, 0, 87, 1484900, 1484901, 1484902, 1484903, 1484904, 1484905, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Darkmoon Carnie - On Respawn - Run Random Script'),
(1484900, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 3, 23629, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Darkmoon Carnie - On Script - Change Look 1'),
(1484901, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 3, 23630, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Darkmoon Carnie - On Script - Change Look 2'),
(1484902, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 3, 23631, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Darkmoon Carnie - On Script - Change Look 3'),
(1484903, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 3, 23632, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Darkmoon Carnie - On Script - Change Look 4'),
(1484904, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 3, 23633, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Darkmoon Carnie - On Script - Change Look 5'),
(1484905, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 3, 23634, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Darkmoon Carnie - On Script - Change Look 6');

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 14849;
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`) VALUES
(14849, 1, 2493, 13605, 0),
(14849, 2, 5292, 0, 0),
(14849, 3, 2493, 0, 0);

DELETE FROM `creature_text` WHERE `CreatureID` = 14849;
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(14849, 0, 0, 'Faire\'s a coming!', 12, 0, 100, 0, 0, 0, 0, 0, 'Darkmoon Carnie'),
(14849, 0, 1, 'Can\'t you see I\'ve got work to do here?', 12, 0, 100, 0, 0, 0, 0, 0, 'Darkmoon Carnie'),
(14849, 0, 2, 'Won\'t be long now until the Darkmoon Faire opens. Come back later and check to see if we\'re done.', 12, 0, 100, 0, 0, 0, 0, 0, 'Darkmoon Carnie'),
(14849, 1, 0, 'Just a few more minutes...', 12, 0, 100, 396, 0, 0, 0, 0, 'Darkmoon Carnie'),
(14849, 1, 1, 'The tour guide will be along soon...', 12, 0, 100, 396, 0, 0, 0, 0, 'Darkmoon Carnie'),
(14849, 1, 2, 'Your tour guide will be along any minute now...', 12, 0, 100, 396, 0, 0, 0, 0, 'Darkmoon Carnie'),
(14849, 1, 3, 'I think I see him heading over here now...', 12, 0, 100, 396, 0, 0, 0, 0, 'Darkmoon Carnie'),
(14849, 1, 4, 'Your tour guide will be here shortly...', 12, 0, 100, 396, 0, 0, 0, 0, 'Darkmoon Carnie'),
(14849, 1, 5, 'Please be patient, the tour guide should be here any moment now...', 12, 0, 100, 396, 0, 0, 0, 0, 'Darkmoon Carnie'),
(14849, 1, 6, 'I just saw the guide a moment ago...', 12, 0, 100, 396, 0, 0, 0, 0, 'Darkmoon Carnie'),
(14849, 2, 0, 'Having a good time?', 12, 0, 100, 0, 0, 0, 0, 0, 'Darkmoon Carnie'),
(14849, 2, 1, 'Don\'t forget to buy refreshments and souvenirs!', 12, 0, 100, 0, 0, 0, 0, 0, 'Darkmoon Carnie'),
(14849, 2, 2, 'Sure are a lot of litter bugs around here.', 12, 0, 100, 0, 0, 0, 0, 0, 'Darkmoon Carnie'),
(14849, 2, 3, 'The Darkmoon Faire is the greatest event on all of Azeroth!', 12, 0, 100, 0, 0, 0, 0, 0, 'Darkmoon Carnie');
