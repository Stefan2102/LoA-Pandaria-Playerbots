-- Northshire: Milly Osworth offered "Extinguishing Hope" from level 2, before the fight at the abbey

-- The quest opens together with "Blackrock Invasion", after "The Rear is Clear". Every class has its own version of that quest,
-- so each one is an alternative (its own ElseGroup) and one of them is enough.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 19 AND `SourceEntry` = 26391;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(19, 0, 26391, 0, 0, 8, 0, 28817, 0, 0, 0, 0, 0, '', 'Quest ''Extinguishing Hope'' - ''The Rear is Clear'' (28817) rewarded'),
(19, 0, 26391, 0, 1, 8, 0, 28818, 0, 0, 0, 0, 0, '', 'Quest ''Extinguishing Hope'' - ''The Rear is Clear'' (28818) rewarded'),
(19, 0, 26391, 0, 2, 8, 0, 28819, 0, 0, 0, 0, 0, '', 'Quest ''Extinguishing Hope'' - ''The Rear is Clear'' (28819) rewarded'),
(19, 0, 26391, 0, 3, 8, 0, 28820, 0, 0, 0, 0, 0, '', 'Quest ''Extinguishing Hope'' - ''The Rear is Clear'' (28820) rewarded'),
(19, 0, 26391, 0, 4, 8, 0, 28821, 0, 0, 0, 0, 0, '', 'Quest ''Extinguishing Hope'' - ''The Rear is Clear'' (28821) rewarded'),
(19, 0, 26391, 0, 5, 8, 0, 28822, 0, 0, 0, 0, 0, '', 'Quest ''Extinguishing Hope'' - ''The Rear is Clear'' (28822) rewarded'),
(19, 0, 26391, 0, 6, 8, 0, 28823, 0, 0, 0, 0, 0, '', 'Quest ''Extinguishing Hope'' - ''The Rear is Clear'' (28823) rewarded'),
(19, 0, 26391, 0, 7, 8, 0, 29083, 0, 0, 0, 0, 0, '', 'Quest ''Extinguishing Hope'' - ''The Rear is Clear'' (29083) rewarded'),
(19, 0, 26391, 0, 8, 8, 0, 31145, 0, 0, 0, 0, 0, '', 'Quest ''Extinguishing Hope'' - ''The Rear is Clear'' (31145) rewarded');
