-- Stable masters heal and revive battle pets for 10 silver
-- Option type 22 does the healing, so the creatures don't need a script for it.
DELETE FROM `gossip_menu_option` WHERE (`MenuID` = 6088 AND `OptionID` = 0) OR (`MenuID` = 6088 AND `OptionID` = 1) OR (`MenuID` = 6088 AND `OptionID` = 2) OR (`MenuID` = 6791 AND `OptionID` = 1) OR (`MenuID` = 7451 AND `OptionID` = 1) OR (`MenuID` = 7889 AND `OptionID` = 3) OR (`MenuID` = 8294 AND `OptionID` = 0) OR (`MenuID` = 8294 AND `OptionID` = 1) OR (`MenuID` = 8294 AND `OptionID` = 2) OR (`MenuID` = 8805 AND `OptionID` = 1) OR (`MenuID` = 9212 AND `OptionID` = 2) OR (`MenuID` = 9437 AND `OptionID` = 1) OR (`MenuID` = 9499 AND `OptionID` = 2) OR (`MenuID` = 9572 AND `OptionID` = 2) OR (`MenuID` = 9576 AND `OptionID` = 1) OR (`MenuID` = 9821 AND `OptionID` = 0) OR (`MenuID` = 9821 AND `OptionID` = 3) OR (`MenuID` = 9864 AND `OptionID` = 1) OR (`MenuID` = 10902 AND `OptionID` = 0) OR (`MenuID` = 11971 AND `OptionID` = 0) OR (`MenuID` = 11971 AND `OptionID` = 1) OR (`MenuID` = 11971 AND `OptionID` = 2) OR (`MenuID` = 12106 AND `OptionID` = 0) OR (`MenuID` = 12106 AND `OptionID` = 1) OR (`MenuID` = 12106 AND `OptionID` = 2) OR (`MenuID` = 15055 AND `OptionID` = 0) OR (`MenuID` = 15055 AND `OptionID` = 1) OR (`MenuID` = 15055 AND `OptionID` = 2) OR (`MenuID` = 15753 AND `OptionID` = 0) OR (`MenuID` = 15949 AND `OptionID` = 0);
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionBroadcastTextID`, `OptionType`, `OptionNpcflag`, `BoxMoney`, `BoxText`, `BoxBroadcastTextID`) VALUES
(6088, 0, 0, 'I''d like to stable my pet here.', 30181, 14, 4194304, 0, '', 0),
(6088, 1, 1, 'I''m looking for a lost companion.', 56613, 3, 128, 0, '', 0),
(6088, 2, 0, 'I''d like to heal and revive my battle pets.', 64115, 22, 1, 1000, 'A small fee for supplies is required.', 66369),
(6791, 1, 0, 'I''d like to heal and revive my battle pets.', 64115, 22, 1, 1000, 'A small fee for supplies is required.', 66369),
(7451, 1, 0, 'I''d like to heal and revive my battle pets.', 64115, 22, 1, 1000, 'A small fee for supplies is required.', 66369),
(7889, 3, 0, 'I''d like to heal and revive my battle pets.', 64115, 22, 1, 1000, 'A small fee for supplies is required.', 66369),
(8294, 0, 0, 'I''d like to stable my pet here.', 30181, 14, 4194304, 0, '', 0),
(8294, 1, 1, 'I''m looking for a lost companion.', 56613, 3, 128, 0, '', 0),
(8294, 2, 0, 'I''d like to heal and revive my battle pets.', 64115, 22, 1, 1000, 'A small fee for supplies is required.', 66369),
(8805, 1, 0, 'I''d like to heal and revive my battle pets.', 64115, 22, 1, 1000, 'A small fee for supplies is required.', 66369),
(9212, 2, 0, 'I''d like to heal and revive my battle pets.', 64115, 22, 1, 1000, 'A small fee for supplies is required.', 66369),
(9437, 1, 0, 'I''d like to heal and revive my battle pets.', 64115, 22, 1, 1000, 'A small fee for supplies is required.', 66369),
(9499, 2, 0, 'I''d like to heal and revive my battle pets.', 64115, 22, 1, 1000, 'A small fee for supplies is required.', 66369),
(9572, 2, 0, 'I''d like to heal and revive my battle pets.', 64115, 22, 1, 1000, 'A small fee for supplies is required.', 66369),
(9576, 1, 0, 'I''d like to heal and revive my battle pets.', 64115, 22, 1, 1000, 'A small fee for supplies is required.', 66369),
(9821, 0, 1, 'I''m looking for a lost companion.', 56613, 3, 128, 0, '', 0),
(9821, 3, 0, 'I''d like to heal and revive my battle pets.', 64115, 22, 1, 1000, 'A small fee for supplies is required.', 66369),
(9864, 1, 0, 'I''d like to heal and revive my battle pets.', 64115, 22, 1, 1000, 'A small fee for supplies is required.', 66369),
(10902, 0, 0, 'I''d like to heal and revive my battle pets.', 64115, 22, 1, 1000, 'A small fee for supplies is required.', 66369),
(11971, 0, 0, 'I''d like to stable my pet here.', 30181, 14, 4194304, 0, '', 0),
(11971, 1, 1, 'I''m looking for a lost companion.', 56613, 3, 128, 0, '', 0),
(11971, 2, 0, 'I''d like to heal and revive my battle pets.', 64115, 22, 1, 1000, 'A small fee for supplies is required.', 66369),
(12106, 0, 0, 'I''d like to stable my pet here.', 30181, 14, 4194304, 0, '', 0),
(12106, 1, 1, 'I''m looking for a lost companion.', 56613, 3, 128, 0, '', 0),
(12106, 2, 0, 'I''d like to heal and revive my battle pets.', 64115, 22, 1, 1000, 'A small fee for supplies is required.', 66369),
(15055, 0, 0, 'I''d like to stable my pet here.', 30181, 14, 4194304, 0, '', 0),
(15055, 1, 1, 'I''m looking for a lost companion.', 56613, 3, 128, 0, '', 0),
(15055, 2, 0, 'I''d like to heal and revive my battle pets.', 64115, 22, 1, 1000, 'A small fee for supplies is required.', 66369),
(15753, 0, 0, 'I''d like to heal and revive my battle pets.', 64115, 22, 1, 1000, 'A small fee for supplies is required.', 66369),
(15949, 0, 0, 'I''d like to heal and revive my battle pets.', 64115, 22, 1, 1000, 'A small fee for supplies is required.', 66369);

-- These stable masters had no menu of their own and only showed the default options.
UPDATE `creature_template` SET `gossip_menu_id` = 9821, `npcflag` = `npcflag` | 1 WHERE `entry` IN (
41893, 42966, 43021, 43617, 43634, 43770, 43773, 43979, 44007, 44191, 44346, 44347, 44348, 44382, 47866, 49577,
49689, 49790, 49803, 50069, 63988, 66230, 66241, 66243, 66244, 66245, 66246, 66247, 66248, 66249, 66250, 66251,
66266, 66717);

-- These two had the menu, but no gossip flag to open it.
UPDATE `creature_template` SET `npcflag` = `npcflag` | 1 WHERE `entry` IN (9896, 19325);

-- Nalesette Wildbringer is a stable master, but had the menu and script of a pet trainer, which hide the stable.
UPDATE `creature_template` SET `gossip_menu_id` = 9821, `ScriptName` = '' WHERE `entry` = 543;

-- Erma, Oriana and Cowardly Zue healed with a script of their own, also without the money for it.
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (6749, 72005, 73632) AND `id` IN (0, 1);
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` IN (6749, 72005, 73632);
