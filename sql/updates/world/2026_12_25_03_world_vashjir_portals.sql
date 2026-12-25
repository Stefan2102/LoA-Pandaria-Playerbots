-- The portals to Vashj'ir in Stormwind and Orgrimmar lead to the newest base the player has unlocked
DELETE FROM `spell_script_names` WHERE `spell_id` IN (90244, 90245);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(90244, 'spell_teleport_to_vashjir'),
(90245, 'spell_teleport_to_vashjir');

-- They only appear once the player has reached Vashj'ir with the mercenary ship
UPDATE `gameobject` SET `phaseMask` = 1, `phaseId` = 1263 WHERE `id` IN (207690, 207691);
DELETE FROM `phase_area` WHERE `AreaId` IN (1519, 1637) AND `PhaseId` = 1263;
INSERT INTO `phase_area` (`AreaId`, `PhaseId`, `Comment`) VALUES
(1519, 1263, 'Stormwind City - Can See Portal to Vashj''ir'),
(1637, 1263, 'Orgrimmar - Can See Portal to Vashj''ir');
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 26 AND `SourceGroup` = 1263 AND `SourceEntry` IN (1519, 1637);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionValue1`, `Comment`) VALUES
(26, 1263, 1519, 0, 28, 14482, 'Stormwind portal to Vashj''ir - Call of Duty complete'),
(26, 1263, 1519, 1, 8, 14482, 'Stormwind portal to Vashj''ir - Call of Duty rewarded'),
(26, 1263, 1637, 0, 28, 25924, 'Orgrimmar portal to Vashj''ir - Call of Duty complete'),
(26, 1263, 1637, 1, 8, 25924, 'Orgrimmar portal to Vashj''ir - Call of Duty rewarded');
