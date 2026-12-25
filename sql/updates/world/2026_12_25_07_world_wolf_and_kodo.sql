-- The Wolf and The Kodo (25205): Shin Stonepillar's fable is played now. The player rides The Wolf to two battling kodos.

DELETE FROM `smart_scripts` WHERE `entryorguid` = 39380 AND `source_type` = 0 AND `id` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(39380, 0, 0, 1, 62, 0, 100, 0, 11209, 0, 0, 0, 85, 73840, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Shin Stonepillar - On Gossip Option Select - Invoker Cast Summon The Wolf');

UPDATE `creature_template` SET `spell1` = 73851, `AIName` = '', `ScriptName` = 'npc_durotar_the_wolf' WHERE `entry` = 39364;
UPDATE `creature_template` SET `AIName` = '', `ScriptName` = 'npc_durotar_the_kodo' WHERE `entry` = 39365;

-- The stun and the killing blow only hit The Wolf
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` IN (73866, 73868);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 73866, 0, 0, 31, 0, 3, 39364, 0, 0, 0, 0, '', 'The Kodo - Stun Wolf can only hit The Wolf'),
(13, 1, 73868, 0, 0, 31, 0, 3, 39364, 0, 0, 0, 0, '', 'Rumbling Hooves can only hit The Wolf');

DELETE FROM `creature_text` WHERE `CreatureID` = 39364;
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `comment`) VALUES
(39364, 0, 0, 'One day, The Wolf was very hungry, so he ran east to look for some food.', 42, 0, 100, 0, 0, 0, 'The Wolf'),
(39364, 1, 0, 'The Wolf had grown tired of eating boar meat.', 42, 0, 100, 0, 0, 0, 'The Wolf'),
(39364, 1, 1, 'The Wolf did not care for raptor meat.', 42, 0, 100, 0, 0, 0, 'The Wolf'),
(39364, 1, 2, 'The Wolf found scorpid meat too bitter.', 42, 0, 100, 0, 0, 0, 'The Wolf'),
(39364, 1, 3, 'He was hungry for kodo meat.', 42, 0, 100, 0, 0, 0, 'The Wolf'),
(39364, 1, 4, 'The Wolf ran and ran, looking for an easy meal.', 42, 0, 100, 0, 0, 0, 'The Wolf'),
(39364, 1, 5, 'The more he ran, the more his stomach growled.', 42, 0, 100, 0, 0, 0, 'The Wolf'),
(39364, 1, 6, 'He scoured the sands of Durotar, hunting for his prey.', 42, 0, 100, 0, 0, 0, 'The Wolf'),
(39364, 1, 7, 'The Wolf was lazy, and didn\'t want to work for his meal.', 42, 0, 100, 0, 0, 0, 'The Wolf'),
(39364, 2, 0, 'He happened upon a pair of battling kodos.$bClever as he was, The Wolf decided to wait for one to defeat the other.', 42, 0, 100, 0, 0, 0, 'The Wolf'),
(39364, 3, 0, 'When the weaker Kodo died, The Wolf approached and tried to eat it.', 42, 0, 100, 0, 0, 0, 'The Wolf'),
(39364, 4, 0, 'The remaining Kodo, angry at The Wolf\'s impetuousness,$bswiftly killed The Wolf before he had a chance to eat.', 42, 0, 100, 0, 0, 0, 'The Wolf'),
(39364, 5, 0, 'Return to Durotar!', 42, 0, 100, 0, 0, 0, 'The Wolf');
