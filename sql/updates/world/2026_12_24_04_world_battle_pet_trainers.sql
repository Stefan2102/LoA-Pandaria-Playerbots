-- Pet battle trainers: most of them had no spawn, and none of them offered a pet battle.
DELETE FROM `creature` WHERE `guid` BETWEEN 4130000 AND 4130035;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `curhealth`) VALUES
(4130000, 63194, 0, 5339, 33, 1, 1, -12122.3, -142.4, 32.4, 5.527, 300, 1), -- Steven Lisbane
(4130001, 65651, 0, 44, 68, 1, 1, -9408.66, -2336.01, 58.048, 2.538, 300, 488), -- Lindsay
(4130002, 65655, 0, 10, 492, 1, 1, -10518.2, 296.562, 31.223, 3.204, 300, 950), -- Eric Davidson
(4130003, 65656, 0, 5287, 43, 1, 1, -14447.7, 77.5, 4.6, 1.326, 300, 1), -- Bill Buckler
(4130004, 66135, 1, 17, 1699, 1, 1, -220.116, -3150.99, 181.81, 5.144, 300, 321), -- Dagra the Fierce
(4130005, 66136, 1, 331, 331, 1, 1, 3542.75, 530.5, 6.17, 2.649, 300, 488), -- Analynn
(4130006, 66137, 1, 406, 1076, 1, 1, 600.096, 390.737, 62.616, 4.577, 300, 950), -- Zonya the Sadist
(4130007, 66352, 1, 357, 2577, 1, 1, -4660.54, 1279.99, 96.18, 3.515, 300, 1183), -- Traitor Gluk
(4130008, 66372, 1, 405, 4805, 1, 1, -914.543, 1661.1, 59.865, 4.272, 300, 1067), -- Merda Stronghoof
(4130009, 66412, 1, 493, 493, 1, 1, 7554.77, -2441.64, 452.914, 3.162, 300, 1976), -- Elena Flutterfly
(4130010, 66422, 1, 4709, 4709, 1, 1, -3708.31, -1577.51, 91.715, 4.198, 300, 1245), -- Cassandra Kaboom
(4130011, 66436, 1, 15, 511, 1, 1, -4655.73, -3801.01, 44.278, 0.418, 300, 1447), -- Grazzle the Great
(4130012, 66442, 1, 361, 1763, 1, 1, 4958.98, -623.017, 293.468, 4.818, 300, 1950), -- Zoltan
(4130013, 66452, 1, 400, 2097, 1, 1, -4919.22, -1832.11, 80.821, 3.958, 300, 1612), -- Kela Grimtotem
(4130014, 66466, 1, 618, 2247, 1, 1, 6156.28, -5017.08, 789.994, 5.893, 300, 2070), -- Stone Cold Trixxy
(4130015, 66478, 0, 47, 47, 1, 1, 65.267, -3992.8, 135.125, 0, 120, 1), -- David Kosse
(4130016, 66512, 0, 139, 2622, 1, 1, 2296.83, -4985.47, 73.758, 5.821, 300, 1688), -- Deiza Plaguehorn
(4130017, 66515, 0, 51, 1446, 1, 1, -6511.35, -1103.46, 313.046, 5.171, 300, 2070), -- Kortas Darkhammer
(4130018, 66518, 0, 8, 8, 1, 1, -10231.1, -4011.38, 23.269, 0.64, 300, 2300), -- Everessa
(4130019, 66520, 0, 46, 254, 1, 1, -7974.75, -1263.76, 133.048, 3.426, 300, 2171), -- Durin Darkhammer
(4130020, 66522, 0, 41, 2562, 1, 1, -11148.4, -1836.59, 71.896, 6.152, 300, 2467), -- Lydia Accoste
(4130021, 66550, 530, 3483, 3542, 1, 1, -217.315, 2222.26, 68.011, 4.779, 300, 3037), -- Nicki Tinytech
(4130022, 66551, 530, 3521, 3658, 1, 1, 246.181, 8613.7, 20.87, 4.745, 300, 3207), -- Ras'an
(4130023, 66552, 530, 3518, 3518, 1, 1, -1775.45, 6925.03, -36.222, 0.662, 300, 3516), -- Narrok
(4130024, 66553, 530, 3703, 3703, 1, 1, -2090.49, 5374.48, -29.828, 5.078, 300, 3820), -- Morulu The Elder
(4130025, 66557, 530, 3520, 3949, 1, 1, -3478.12, 2552.17, 60.749, 2.818, 300, 4299), -- Bloodknight Antari
(4130026, 66635, 571, 495, 495, 1, 1, 1747.5, -3114.41, 155.161, 4.919, 300, 4443), -- Beegle Blastfuse
(4130027, 66636, 571, 2817, 4550, 1, 1, 5433.39, 79.335, 148.637, 3.866, 300, 5408), -- Nearly Headless Jacob
(4130028, 66638, 571, 3979, 3979, 1, 1, 2651.77, 315.673, 93.029, 0.003, 300, 4886), -- Okrut Dragonwaste
(4130029, 66639, 571, 66, 66, 1, 1, 5445.66, -1264.84, 248.777, 1.636, 300, 5118), -- Gutretch
(4130030, 66675, 571, 210, 4658, 1, 1, 8604.5, 605.323, 550.245, 3.902, 300, 5534), -- Major Payne
(4130031, 66730, 870, 5785, 5785, 1, 1, 1130.8, -1897.38, 136.385, 6.107, 120, 1), -- Hyuna of the Shrines
(4130032, 66815, 646, 5042, 5291, 1, 1, 860.078, 515.621, -62.46, 5.286, 300, 6465), -- Bordin Steadyfist
(4130033, 66819, 1, 616, 5038, 1, 1, 5277.2, -3536.33, 1595.73, 3.308, 300, 6013), -- Brok
(4130034, 66822, 0, 4922, 5493, 1, 1, -4153.28, -5410.54, 16.869, 3.866, 300, 7500), -- Goz Banefury
(4130035, 66824, 1, 5034, 5666, 1, 1, -9733.54, -983.063, 57.187, 3.402, 300, 7987); -- Obalis

-- Correct positions of Julia Stevens and the Thundering Pandaren Spirit
UPDATE `creature` SET `zoneId` = 12, `areaId` = 64, `position_x` = -9876.47, `position_y` = 93.357, `position_z` = 32.21, `orientation` = 1.134, `spawntimesecs` = 120 WHERE `guid` = 582663 AND `id` = 64330;
UPDATE `creature` SET `position_x` = 1698.17, `position_y` = 773.783, `position_z` = 627.584, `orientation` = 2.382 WHERE `guid` = 534451 AND `id` = 68465;

-- Gossip and quests for all of them. The Whispering Pandaren Spirit was hostile to everyone, so nobody could talk to it.
UPDATE `creature_template` SET `npcflag` = `npcflag` | 3, `AIName` = 'SmartAI' WHERE `entry` IN
(63194, 64330, 65648, 65651, 65655, 65656, 66126, 66135, 66136, 66137, 66352, 66372, 66412, 66422, 66436, 66442,
 66452, 66466, 66478, 66512, 66515, 66518, 66520, 66522, 66550, 66551, 66552, 66553, 66557, 66635, 66636, 66638,
 66639, 66675, 66730, 66733, 66734, 66738, 66739, 66741, 66815, 66819, 66822, 66824, 66918, 67370, 68462, 68463,
 68464, 68465, 73626);
UPDATE `creature_template` SET `faction` = 35 WHERE `entry` = 68464;
UPDATE `creature_template` SET `gossip_menu_id` = CASE `entry`
    WHEN 63194 THEN 14228 -- Steven Lisbane
    WHEN 64330 THEN 14660 -- Julia Stevens
    WHEN 65648 THEN 14949 -- Old MacDonald
    WHEN 65651 THEN 14813 -- Lindsay
    WHEN 65655 THEN 14814 -- Eric Davidson
    WHEN 65656 THEN 14815 -- Bill Buckler
    WHEN 66126 THEN 14946 -- Zunta
    WHEN 66135 THEN 14812 -- Dagra the Fierce
    WHEN 66136 THEN 14982 -- Analynn
    WHEN 66137 THEN 14983 -- Zonya the Sadist
    WHEN 66352 THEN 14984 -- Traitor Gluk
    WHEN 66372 THEN 14987 -- Merda Stronghoof
    WHEN 66412 THEN 14998 -- Elena Flutterfly
    WHEN 66422 THEN 14999 -- Cassandra Kaboom
    WHEN 66436 THEN 15007 -- Grazzle the Great
    WHEN 66442 THEN 15010 -- Zoltan
    WHEN 66452 THEN 15009 -- Kela Grimtotem
    WHEN 66466 THEN 15011 -- Stone Cold Trixxy
    WHEN 66478 THEN 15015 -- David Kosse
    WHEN 66512 THEN 15016 -- Deiza Plaguehorn
    WHEN 66515 THEN 15017 -- Kortas Darkhammer
    WHEN 66518 THEN 15018 -- Everessa
    WHEN 66520 THEN 15019 -- Durin Darkhammer
    WHEN 66522 THEN 15020 -- Lydia Accoste
    WHEN 66550 THEN 15021 -- Nicki Tinytech
    WHEN 66551 THEN 15022 -- Ras'an
    WHEN 66552 THEN 15024 -- Narrok
    WHEN 66553 THEN 15023 -- Morulu The Elder
    WHEN 66557 THEN 15025 -- Bloodknight Antari
    WHEN 66635 THEN 15028 -- Beegle Blastfuse
    WHEN 66636 THEN 15029 -- Nearly Headless Jacob
    WHEN 66638 THEN 15030 -- Okrut Dragonwaste
    WHEN 66639 THEN 15032 -- Gutretch
    WHEN 66675 THEN 15035 -- Major Payne
    WHEN 66730 THEN 15045 -- Hyuna of the Shrines
    WHEN 66733 THEN 15046 -- Mo'ruk
    WHEN 66734 THEN 15047 -- Farmer Nishi
    WHEN 66738 THEN 15048 -- Courageous Yon
    WHEN 66739 THEN 15049 -- Wastewalker Shu
    WHEN 66741 THEN 15050 -- Aki the Chosen
    WHEN 66815 THEN 15065 -- Bordin Steadyfist
    WHEN 66819 THEN 15066 -- Brok
    WHEN 66822 THEN 15067 -- Goz Banefury
    WHEN 66824 THEN 15068 -- Obalis
    WHEN 66918 THEN 15090 -- Seeker Zusshi
    WHEN 67370 THEN 15172 -- Jeremy Feasel
    WHEN 68462 THEN 15325 -- Flowing Pandaren Spirit
    WHEN 68463 THEN 15321 -- Burning Pandaren Spirit
    WHEN 68464 THEN 15328 -- Whispering Pandaren Spirit
    WHEN 68465 THEN 15329 -- Thundering Pandaren Spirit
    WHEN 73626 THEN 15947 -- Little Tommy Newcomer
    ELSE `gossip_menu_id` END
WHERE `entry` IN
(63194, 64330, 65648, 65651, 65655, 65656, 66126, 66135, 66136, 66137, 66352, 66372, 66412, 66422, 66436, 66442,
 66452, 66466, 66478, 66512, 66515, 66518, 66520, 66522, 66550, 66551, 66552, 66553, 66557, 66635, 66636, 66638,
 66639, 66675, 66730, 66733, 66734, 66738, 66739, 66741, 66815, 66819, 66822, 66824, 66918, 67370, 68462, 68463,
 68464, 68465, 73626);

DELETE FROM `npc_text` WHERE `ID` IN
(20113, 20966, 20967, 21133, 21136, 21179, 21183, 21185, 21207, 21208, 21215, 21220, 21235, 21239, 21240, 21241,
 21244, 21247, 21248, 21251, 21252, 21253, 21254, 21255, 21260, 21261, 21262, 21264, 21269, 21280, 21282, 21283,
 21284, 21295, 21296, 21297, 21298, 21469);
INSERT INTO `npc_text` (`ID`, `text0_0`, `text0_1`, `BroadcastTextID0`, `Probability0`) VALUES
(20113, 'You think you can take me down in a pet battle?  Step right up and let\'s find out!', 'You think you can take me down in a pet battle?  Step right up and let\'s find out!', 62447, 1),
(20966, 'Are you afraid of spiders? Some feel them crawling on their skin as they wander through the endless woods.', 'Are you afraid of spiders? Some feel them crawling on their skin as they wander through the endless woods.', 66842, 1),
(20967, 'Have you sheen the rum? ...hic! I can\'t sheem to find it anywhere!', 'Have you sheen the rum? ...hic! I can\'t sheem to find it anywhere!', 66843, 1),
(21133, 'You scared of da creepy crawlies, $r?', 'You scared of da creepy crawlies, $r?', 67321, 1),
(21136, 'You will be just another nameless victim of these barren lands.', 'You will be just another nameless victim of these barren lands.', 67334, 1),
(21179, 'My pets speak to me. They tell me stories late at night.', 'My pets speak to me. They tell me stories late at night.', 67478, 1),
(21183, 'No! Smash! I said smash!', 'No! Smash! I said smash!', 67499, 1),
(21185, 'This land has endured much, and yet it thrives in the wake of the worldbreaker. You will find that my pets possess similar fortitude.', 'This land has endured much, and yet it thrives in the wake of the worldbreaker. You will find that my pets possess similar fortitude.', 67516, 1),
(21207, 'Wings give us the freedom to soar.', 'Wings give us the freedom to soar.', 67608, 1),
(21208, 'Who ever said machines aren\'t natural? My pets are at least 50% natural!', 'Who ever said machines aren\'t natural? My pets are at least 50% natural!', 67609, 1),
(21215, 'Can ya believe Onyxia just left these sitting around in her egg pit? I\'m going to make a fortune!', 'Can ya believe Onyxia just left these sitting around in her egg pit? I\'m going to make a fortune!', 67611, 1),
(21220, 'Kalimdor belongs to the Grimtotem. Nobody can stand in our way.$B$BWe are supreme in all things, as you will now see as I crush your pathetic team.', 'Kalimdor belongs to the Grimtotem. Nobody can stand in our way.$B$BWe are supreme in all things, as you will now see as I crush your pathetic team.', 67621, 1),
(21235, 'You aren\'t hot enough to handle me!', 'You aren\'t hot enough to handle me!', 67640, 1),
(21239, 'I am studying the life of this area for...research purposes.', 'I am studying the life of this area for...research purposes.', 67650, 1),
(21240, 'Life is but a path to undeath. My pets understand that.', 'Life is but a path to undeath. My pets understand that.', 67652, 1),
(21241, 'Ah, dragon rearing.$B$BOnce these beauties grow up, my fool brother will have nothing on me!', 'Ah, dragon rearing.$B$BOnce these beauties grow up, my fool brother will have nothing on me!', 67654, 1),
(21244, 'Many great conflicts have occurred in these swamps. I can still feel the lingering energy.', 'Many great conflicts have occurred in these swamps. I can still feel the lingering energy.', 67671, 1),
(21247, 'Spend a few years of yer life with Sulfuras over yer head, and you\'ll learn tae appreciate the lava beetle\'s resilience.', 'Spend a few years of yer life with Sulfuras over yer head, and you\'ll learn tae appreciate the lava beetle\'s resilience.', 67680, 1),
(21248, 'You will only find defeat here.', 'You will only find defeat here.', 67681, 1),
(21251, 'If these miniatures are built anything like their originals, you don\'t stand a chance!', 'If these miniatures are built anything like their originals, you don\'t stand a chance!', 67685, 1),
(21252, 'I want to travel the world someday. Have you ever seen Stormwind?', 'I want to travel the world someday. Have you ever seen Stormwind?', 67686, 1),
(21253, 'The winds of Outland speak of calm and peace.', 'The winds of Outland speak of calm and peace.', 67687, 1),
(21254, 'We must work together to preserve what nativel life remains in Nagrand.', 'We must work together to preserve what nativel life remains in Nagrand.', 67689, 1),
(21255, 'Blood Elves are the masters of the universe. There is no questioning it.', 'Blood Elves are the masters of the universe. There is no questioning it.', 67695, 1),
(21260, 'I haven\'t earned my wings yet, but neither have my pets!', 'I haven\'t earned my wings yet, but neither have my pets!', 67760, 1),
(21261, 'It\'s unsafe to wander through the forest alone, don\'t you think?', 'It\'s unsafe to wander through the forest alone, don\'t you think?', 67761, 1),
(21262, 'Do not let others fool you. Dragons are weapons of war; nothing more.', 'Do not let others fool you. Dragons are weapons of war; nothing more.', 67763, 1),
(21264, 'Me find these crawling inside me.', 'Me find these crawling inside me.', 67770, 1),
(21269, 'I will fight with honor and valor for the glory of the Alliance!', 'I will fight with honor and valor for the glory of the Alliance!', 67788, 1),
(21280, 'We must do everything we can to protect the shrines and temples of my people.', 'We must do everything we can to protect the shrines and temples of my people.', 67830, 1),
(21282, 'This year\'s harvest yielded more than just crops!', 'This year\'s harvest yielded more than just crops!', 67832, 1),
(21283, 'I have spent countless hours preparing for this battle.', 'I have spent countless hours preparing for this battle.', 67833, 1),
(21284, 'Braving these wastes has made my pets undefeatable.', 'Braving these wastes has made my pets undefeatable.', 67834, 1),
(21295, 'If there\'s anyone that\'s an expert on rocks and stones, it\'s a dwarf!', 'If there\'s anyone that\'s an expert on rocks and stones, it\'s a dwarf!', 67893, 1),
(21296, 'If we understand how Ragnaros has affected the lesser denizens of Hyjal, we may better understand how to repair it.', 'If we understand how Ragnaros has affected the lesser denizens of Hyjal, we may better understand how to repair it.', 67894, 1),
(21297, 'Your world...all worlds...will burn!', 'Your world...all worlds...will burn!', 67895, 1),
(21298, 'Generations of your people have passed as I\'ve prepared for this day.', 'Generations of your people have passed as I\'ve prepared for this day.', 67897, 1),
(21469, 'The water never lies.', 'The water never lies.', 68230, 1);

DELETE FROM `gossip_menu` WHERE `MenuID` IN
(14228, 14660, 14812, 14813, 14814, 14815, 14946, 14949, 14982, 14983, 14984, 14987, 14998, 14999, 15007, 15009,
 15010, 15011, 15015, 15016, 15017, 15018, 15019, 15020, 15021, 15022, 15023, 15024, 15025, 15028, 15029, 15030,
 15032, 15035, 15045, 15046, 15047, 15048, 15049, 15050, 15065, 15066, 15067, 15068, 15090, 15172, 15321, 15325,
 15328, 15329, 15947);
INSERT INTO `gossip_menu` (`MenuID`, `TextID`) VALUES
(14228, 20113),
(14660, 20980),
(14812, 21136),
(14813, 20965),
(14814, 20966),
(14815, 20967),
(14946, 21133),
(14949, 20964),
(14982, 21179),
(14983, 21180),
(14984, 21183),
(14987, 21185),
(14998, 21207),
(14999, 21208),
(15007, 21215),
(15009, 21220),
(15010, 21219),
(15011, 21235),
(15015, 21239),
(15016, 21240),
(15017, 21241),
(15018, 21244),
(15019, 21247),
(15020, 21248),
(15021, 21251),
(15022, 21252),
(15023, 21253),
(15024, 21254),
(15025, 21255),
(15028, 21260),
(15029, 21261),
(15030, 21262),
(15032, 21264),
(15035, 21269),
(15045, 21280),
(15046, 21281),
(15047, 21282),
(15048, 21283),
(15049, 21284),
(15050, 21285),
(15065, 21295),
(15066, 21296),
(15067, 21297),
(15068, 21298),
(15090, 21469),
(15172, 21739),
(15321, 21239),
(15325, 21239),
(15328, 21239),
(15329, 21239),
(15947, 22960);

DELETE FROM `gossip_menu_option` WHERE `OptionID` = 0 AND `MenuID` IN
(14228, 14660, 14812, 14813, 14814, 14815, 14946, 14949, 14982, 14983, 14984, 14987, 14998, 14999, 15007, 15009,
 15010, 15011, 15015, 15016, 15017, 15018, 15019, 15020, 15021, 15022, 15023, 15024, 15025, 15028, 15029, 15030,
 15032, 15035, 15045, 15046, 15047, 15048, 15049, 15050, 15065, 15066, 15067, 15068, 15090, 15172, 15321, 15325,
 15328, 15329, 15947);
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionBroadcastTextID`, `OptionType`, `OptionNpcflag`, `BoxText`, `BoxBroadcastTextID`) VALUES
(14228, 0, 0, 'Think you can take me in a pet battle?  Let\'s fight!', 62660, 1, 1, 'Let\'s rumble!', 62661),
(14660, 0, 0, 'Think you can take me in a pet battle?  Let\'s fight!', 62660, 1, 1, 'Let\'s rumble!', 62661),
(14812, 0, 0, 'Think you can take me in a pet battle?  Let\'s fight!', 62660, 1, 1, 'Let\'s rumble!', 62661),
(14813, 0, 0, 'Think you can take me in a pet battle?  Let\'s fight!', 62660, 1, 1, 'Let\'s rumble!', 62661),
(14814, 0, 0, 'Think you can take me in a pet battle?  Let\'s fight!', 62660, 1, 1, 'Let\'s rumble!', 62661),
(14815, 0, 0, 'Think you can take me in a pet battle?  Let\'s fight!', 62660, 1, 1, 'Prepare yourself!', 67338),
(14946, 0, 0, 'Think you can take me in a pet battle?  Let\'s fight!', 62660, 1, 1, 'Let\'s rumble!', 62661),
(14949, 0, 0, 'Think you can take me in a pet battle?  Let\'s fight!', 62660, 1, 1, 'Let\'s rumble!', 62661),
(14982, 0, 0, 'Think you can take me in a pet battle?  Let\'s fight!', 62660, 1, 1, 'Let\'s rumble!', 62661),
(14983, 0, 0, 'Think you can take me in a pet battle?  Let\'s fight!', 62660, 1, 1, 'Let\'s rumble!', 62661),
(14984, 0, 0, 'Think you can take me in a pet battle?  Let\'s fight!', 62660, 1, 1, 'Let\'s rumble!', 62661),
(14987, 0, 0, 'Think you can take me in a pet battle?  Let\'s fight!', 62660, 1, 1, 'Let\'s rumble!', 62661),
(14998, 0, 0, 'Think you can take me in a pet battle?  Let\'s fight!', 62660, 1, 1, 'Let\'s rumble!', 62661),
(14999, 0, 0, 'Think you can take me in a pet battle?  Let\'s fight!', 62660, 1, 1, 'Let\'s rumble!', 62661),
(15007, 0, 0, 'Think you can take me in a pet battle?  Let\'s fight!', 62660, 1, 1, 'Let\'s rumble!', 62661),
(15009, 0, 0, 'Think you can take me in a pet battle?  Let\'s fight!', 62660, 1, 1, 'Let\'s rumble!', 62661),
(15010, 0, 0, 'Think you can take me in a pet battle?  Let\'s fight!', 62660, 1, 1, 'Let\'s rumble!', 62661),
(15011, 0, 0, 'Think you can take me in a pet battle?  Let\'s fight!', 62660, 1, 1, 'Let\'s rumble!', 62661),
(15015, 0, 0, 'Think you can take me in a pet battle?  Let\'s fight!', 62660, 1, 1, 'Let\'s rumble!', 62661),
(15016, 0, 0, 'Think you can take me in a pet battle?  Let\'s fight!', 62660, 1, 1, 'Let\'s rumble!', 62661),
(15017, 0, 0, 'Think you can take me in a pet battle?  Let\'s fight!', 62660, 1, 1, 'Let\'s rumble!', 62661),
(15018, 0, 0, 'Think you can take me in a pet battle?  Let\'s fight!', 62660, 1, 1, 'Let\'s rumble!', 62661),
(15019, 0, 0, 'Think you can take me in a pet battle?  Let\'s fight!', 62660, 1, 1, 'Let\'s rumble!', 62661),
(15020, 0, 0, 'Think you can take me in a pet battle?  Let\'s fight!', 62660, 1, 1, 'Let\'s rumble!', 62661),
(15021, 0, 0, 'Think you can take me in a pet battle?  Let\'s fight!', 62660, 1, 1, 'Let\'s rumble!', 62661),
(15022, 0, 0, 'Think you can take me in a pet battle?  Let\'s fight!', 62660, 1, 1, 'Let\'s rumble!', 62661),
(15023, 0, 0, 'Think you can take me in a pet battle?  Let\'s fight!', 62660, 1, 1, 'Let\'s rumble!', 62661),
(15024, 0, 0, 'Think you can take me in a pet battle?  Let\'s fight!', 62660, 1, 1, 'Let\'s rumble!', 62661),
(15025, 0, 0, 'Think you can take me in a pet battle?  Let\'s fight!', 62660, 1, 1, 'Let\'s rumble!', 62661),
(15028, 0, 0, 'Think you can take me in a pet battle?  Let\'s fight!', 62660, 1, 1, 'Let\'s rumble!', 62661),
(15029, 0, 0, 'Think you can take me in a pet battle?  Let\'s fight!', 62660, 1, 1, 'Let\'s rumble!', 62661),
(15030, 0, 0, 'Think you can take me in a pet battle?  Let\'s fight!', 62660, 1, 1, 'Let\'s rumble!', 62661),
(15032, 0, 0, 'Think you can take me in a pet battle?  Let\'s fight!', 62660, 1, 1, 'Let\'s rumble!', 62661),
(15035, 0, 0, 'Think you can take me in a pet battle?  Let\'s fight!', 62660, 1, 1, 'Let\'s rumble!', 62661),
(15045, 0, 0, 'Think you can take me in a pet battle?  Let\'s fight!', 62660, 1, 1, 'Let\'s rumble!', 62661),
(15046, 0, 0, 'Think you can take me in a pet battle?  Let\'s fight!', 62660, 1, 1, 'Let\'s rumble!', 62661),
(15047, 0, 0, 'Think you can take me in a pet battle?  Let\'s fight!', 62660, 1, 1, 'Let\'s rumble!', 62661),
(15048, 0, 0, 'Think you can take me in a pet battle?  Let\'s fight!', 62660, 1, 1, 'Let\'s rumble!', 62661),
(15049, 0, 0, 'Think you can take me in a pet battle?  Let\'s fight!', 62660, 1, 1, 'Let\'s rumble!', 62661),
(15050, 0, 0, 'Think you can take me in a pet battle?  Let\'s fight!', 62660, 1, 1, 'Let\'s rumble!', 62661),
(15065, 0, 0, 'Think you can take me in a pet battle?  Let\'s fight!', 62660, 1, 1, 'Let\'s rumble!', 62661),
(15066, 0, 0, 'Think you can take me in a pet battle?  Let\'s fight!', 62660, 1, 1, 'Let\'s rumble!', 62661),
(15067, 0, 0, 'Think you can take me in a pet battle?  Let\'s fight!', 62660, 1, 1, 'Let\'s rumble!', 62661),
(15068, 0, 0, 'Think you can take me in a pet battle?  Let\'s fight!', 62660, 1, 1, 'Let\'s rumble!', 62661),
(15090, 0, 0, 'Think you can take me in a pet battle?  Let\'s fight!', 62660, 1, 1, 'Let\'s rumble!', 62661),
(15172, 0, 0, 'Think you can take me in a pet battle?  Let\'s fight!', 62660, 1, 1, 'Let\'s rumble!', 62661),
(15321, 0, 0, 'Think you can take me in a pet battle?  Let\'s fight!', 62660, 1, 1, 'Let\'s rumble!', 62661),
(15325, 0, 0, 'Think you can take me in a pet battle?  Let\'s fight!', 62660, 1, 1, 'Let\'s rumble!', 62661),
(15328, 0, 0, 'Think you can take me in a pet battle?  Let\'s fight!', 62660, 1, 1, 'Let\'s rumble!', 62661),
(15329, 0, 0, 'Think you can take me in a pet battle?  Let\'s fight!', 62660, 1, 1, 'Let\'s rumble!', 62661),
(15947, 0, 0, 'Think you can take me in a pet battle?  Let\'s fight!', 62660, 1, 1, 'Let\'s rumble!', 62661);

-- The trainers only fight while the player has one of their quests in the log
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceEntry` = 0 AND `SourceGroup` IN
(14228, 14660, 14812, 14813, 14814, 14815, 14946, 14949, 14982, 14983, 14984, 14987, 14998, 14999, 15007, 15009,
 15010, 15011, 15015, 15016, 15017, 15018, 15019, 15020, 15021, 15022, 15023, 15024, 15025, 15028, 15029, 15030,
 15032, 15035, 15045, 15046, 15047, 15048, 15049, 15050, 15065, 15066, 15067, 15068, 15090, 15172, 15321, 15325,
 15328, 15329, 15947);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionValue1`, `ConditionValue2`, `Comment`) VALUES
(15, 14228, 0, 0, 47, 31729, 8, 'Pet battle option - Steven Lisbane is in the quest log'),
(15, 14228, 0, 1, 47, 31852, 8, 'Pet battle option - Steven Lisbane is in the quest log'),
(15, 14660, 0, 0, 47, 31316, 8, 'Pet battle option - Julia, The Pet Tamer is in the quest log'),
(15, 14660, 0, 1, 47, 31693, 8, 'Pet battle option - Julia Stevens is in the quest log'),
(15, 14812, 0, 0, 47, 31813, 8, 'Pet battle option - Dagra the Fierce is in the quest log'),
(15, 14812, 0, 1, 47, 31819, 8, 'Pet battle option - Dagra the Fierce is in the quest log'),
(15, 14813, 0, 0, 47, 31725, 8, 'Pet battle option - Lindsay is in the quest log'),
(15, 14813, 0, 1, 47, 31781, 8, 'Pet battle option - Lindsay is in the quest log'),
(15, 14814, 0, 0, 47, 31726, 8, 'Pet battle option - Eric Davidson is in the quest log'),
(15, 14814, 0, 1, 47, 31850, 8, 'Pet battle option - Eric Davidson is in the quest log'),
(15, 14815, 0, 0, 47, 31728, 8, 'Pet battle option - Bill Buckler is in the quest log'),
(15, 14815, 0, 1, 47, 31851, 8, 'Pet battle option - Bill Buckler is in the quest log'),
(15, 14946, 0, 0, 47, 31812, 8, 'Pet battle option - Zunta, The Pet Tamer is in the quest log'),
(15, 14946, 0, 1, 47, 31818, 8, 'Pet battle option - Zunta is in the quest log'),
(15, 14949, 0, 0, 47, 31724, 8, 'Pet battle option - Old MacDonald is in the quest log'),
(15, 14949, 0, 1, 47, 31780, 8, 'Pet battle option - Old MacDonald is in the quest log'),
(15, 14982, 0, 0, 47, 31814, 8, 'Pet battle option - Analynn is in the quest log'),
(15, 14982, 0, 1, 47, 31854, 8, 'Pet battle option - Analynn is in the quest log'),
(15, 14983, 0, 0, 47, 31815, 8, 'Pet battle option - Zonya the Sadist is in the quest log'),
(15, 14983, 0, 1, 47, 31862, 8, 'Pet battle option - Zonya the Sadist is in the quest log'),
(15, 14984, 0, 0, 47, 31871, 8, 'Pet battle option - Traitor Gluk is in the quest log'),
(15, 14984, 0, 1, 47, 31889, 8, 'Pet battle option - Battle Pet Tamers: Kalimdor is in the quest log'),
(15, 14984, 0, 2, 47, 31891, 8, 'Pet battle option - Battle Pet Tamers: Kalimdor is in the quest log'),
(15, 14987, 0, 0, 47, 31817, 8, 'Pet battle option - Merda Stronghoof is in the quest log'),
(15, 14987, 0, 1, 47, 31872, 8, 'Pet battle option - Merda Stronghoof is in the quest log'),
(15, 14998, 0, 0, 47, 31889, 8, 'Pet battle option - Battle Pet Tamers: Kalimdor is in the quest log'),
(15, 14998, 0, 1, 47, 31891, 8, 'Pet battle option - Battle Pet Tamers: Kalimdor is in the quest log'),
(15, 14998, 0, 2, 47, 31908, 8, 'Pet battle option - Elena Flutterfly is in the quest log'),
(15, 14999, 0, 0, 47, 31870, 8, 'Pet battle option - Cassandra Kaboom is in the quest log'),
(15, 14999, 0, 1, 47, 31904, 8, 'Pet battle option - Cassandra Kaboom is in the quest log'),
(15, 15007, 0, 0, 47, 31889, 8, 'Pet battle option - Battle Pet Tamers: Kalimdor is in the quest log'),
(15, 15007, 0, 1, 47, 31891, 8, 'Pet battle option - Battle Pet Tamers: Kalimdor is in the quest log'),
(15, 15007, 0, 2, 47, 31905, 8, 'Pet battle option - Grazzle the Great is in the quest log'),
(15, 15009, 0, 0, 47, 31889, 8, 'Pet battle option - Battle Pet Tamers: Kalimdor is in the quest log'),
(15, 15009, 0, 1, 47, 31891, 8, 'Pet battle option - Battle Pet Tamers: Kalimdor is in the quest log'),
(15, 15009, 0, 2, 47, 31906, 8, 'Pet battle option - Kela Grimtotem is in the quest log'),
(15, 15010, 0, 0, 47, 31889, 8, 'Pet battle option - Battle Pet Tamers: Kalimdor is in the quest log'),
(15, 15010, 0, 1, 47, 31891, 8, 'Pet battle option - Battle Pet Tamers: Kalimdor is in the quest log'),
(15, 15010, 0, 2, 47, 31907, 8, 'Pet battle option - Zoltan is in the quest log'),
(15, 15011, 0, 0, 47, 31897, 8, 'Pet battle option - Grand Master Trixxy is in the quest log'),
(15, 15011, 0, 1, 47, 31909, 8, 'Pet battle option - Grand Master Trixxy is in the quest log'),
(15, 15015, 0, 0, 47, 31902, 8, 'Pet battle option - Battle Pet Tamers: Eastern Kingdoms is in the quest log'),
(15, 15015, 0, 1, 47, 31903, 8, 'Pet battle option - Battle Pet Tamers: Eastern Kingdoms is in the quest log'),
(15, 15015, 0, 2, 47, 31910, 8, 'Pet battle option - David Kosse is in the quest log'),
(15, 15016, 0, 0, 47, 31902, 8, 'Pet battle option - Battle Pet Tamers: Eastern Kingdoms is in the quest log'),
(15, 15016, 0, 1, 47, 31903, 8, 'Pet battle option - Battle Pet Tamers: Eastern Kingdoms is in the quest log'),
(15, 15016, 0, 2, 47, 31911, 8, 'Pet battle option - Deiza Plaguehorn is in the quest log'),
(15, 15017, 0, 0, 47, 31902, 8, 'Pet battle option - Battle Pet Tamers: Eastern Kingdoms is in the quest log'),
(15, 15017, 0, 1, 47, 31903, 8, 'Pet battle option - Battle Pet Tamers: Eastern Kingdoms is in the quest log'),
(15, 15017, 0, 2, 47, 31912, 8, 'Pet battle option - Kortas Darkhammer is in the quest log'),
(15, 15018, 0, 0, 47, 31902, 8, 'Pet battle option - Battle Pet Tamers: Eastern Kingdoms is in the quest log'),
(15, 15018, 0, 1, 47, 31903, 8, 'Pet battle option - Battle Pet Tamers: Eastern Kingdoms is in the quest log'),
(15, 15018, 0, 2, 47, 31913, 8, 'Pet battle option - Everessa is in the quest log'),
(15, 15019, 0, 0, 47, 31902, 8, 'Pet battle option - Battle Pet Tamers: Eastern Kingdoms is in the quest log'),
(15, 15019, 0, 1, 47, 31903, 8, 'Pet battle option - Battle Pet Tamers: Eastern Kingdoms is in the quest log'),
(15, 15019, 0, 2, 47, 31914, 8, 'Pet battle option - Durin Darkhammer is in the quest log'),
(15, 15020, 0, 0, 47, 31915, 8, 'Pet battle option - Grand Master Lydia Accoste is in the quest log'),
(15, 15020, 0, 1, 47, 31916, 8, 'Pet battle option - Grand Master Lydia Accoste is in the quest log'),
(15, 15021, 0, 0, 47, 31919, 8, 'Pet battle option - Battle Pet Tamers: Outland is in the quest log'),
(15, 15021, 0, 1, 47, 31921, 8, 'Pet battle option - Battle Pet Tamers: Outland is in the quest log'),
(15, 15021, 0, 2, 47, 31922, 8, 'Pet battle option - Nicki Tinytech is in the quest log'),
(15, 15022, 0, 0, 47, 31919, 8, 'Pet battle option - Battle Pet Tamers: Outland is in the quest log'),
(15, 15022, 0, 1, 47, 31921, 8, 'Pet battle option - Battle Pet Tamers: Outland is in the quest log'),
(15, 15022, 0, 2, 47, 31923, 8, 'Pet battle option - Ras\'an is in the quest log'),
(15, 15023, 0, 0, 47, 31919, 8, 'Pet battle option - Battle Pet Tamers: Outland is in the quest log'),
(15, 15023, 0, 1, 47, 31921, 8, 'Pet battle option - Battle Pet Tamers: Outland is in the quest log'),
(15, 15023, 0, 2, 47, 31925, 8, 'Pet battle option - Morulu The Elder is in the quest log'),
(15, 15024, 0, 0, 47, 31919, 8, 'Pet battle option - Battle Pet Tamers: Outland is in the quest log'),
(15, 15024, 0, 1, 47, 31921, 8, 'Pet battle option - Battle Pet Tamers: Outland is in the quest log'),
(15, 15024, 0, 2, 47, 31924, 8, 'Pet battle option - Narrok is in the quest log'),
(15, 15025, 0, 0, 47, 31920, 8, 'Pet battle option - Grand Master Antari is in the quest log'),
(15, 15025, 0, 1, 47, 31926, 8, 'Pet battle option - Grand Master Antari is in the quest log'),
(15, 15028, 0, 0, 47, 31927, 8, 'Pet battle option - Battle Pet Tamers: Northrend is in the quest log'),
(15, 15028, 0, 1, 47, 31929, 8, 'Pet battle option - Battle Pet Tamers: Northrend is in the quest log'),
(15, 15028, 0, 2, 47, 31931, 8, 'Pet battle option - Beegle Blastfuse is in the quest log'),
(15, 15029, 0, 0, 47, 31927, 8, 'Pet battle option - Battle Pet Tamers: Northrend is in the quest log'),
(15, 15029, 0, 1, 47, 31929, 8, 'Pet battle option - Battle Pet Tamers: Northrend is in the quest log'),
(15, 15029, 0, 2, 47, 31932, 8, 'Pet battle option - Nearly Headless Jacob is in the quest log'),
(15, 15030, 0, 0, 47, 31927, 8, 'Pet battle option - Battle Pet Tamers: Northrend is in the quest log'),
(15, 15030, 0, 1, 47, 31929, 8, 'Pet battle option - Battle Pet Tamers: Northrend is in the quest log'),
(15, 15030, 0, 2, 47, 31933, 8, 'Pet battle option - Okrut Dragonwaste is in the quest log'),
(15, 15032, 0, 0, 47, 31927, 8, 'Pet battle option - Battle Pet Tamers: Northrend is in the quest log'),
(15, 15032, 0, 1, 47, 31929, 8, 'Pet battle option - Battle Pet Tamers: Northrend is in the quest log'),
(15, 15032, 0, 2, 47, 31934, 8, 'Pet battle option - Gutretch is in the quest log'),
(15, 15035, 0, 0, 47, 31928, 8, 'Pet battle option - Grand Master Payne is in the quest log'),
(15, 15035, 0, 1, 47, 31935, 8, 'Pet battle option - Grand Master Payne is in the quest log'),
(15, 15045, 0, 0, 47, 31930, 8, 'Pet battle option - Battle Pet Tamers: Pandaria is in the quest log'),
(15, 15045, 0, 1, 47, 31952, 8, 'Pet battle option - Battle Pet Tamers: Pandaria is in the quest log'),
(15, 15045, 0, 2, 47, 31953, 8, 'Pet battle option - Grand Master Hyuna is in the quest log'),
(15, 15046, 0, 0, 47, 31930, 8, 'Pet battle option - Battle Pet Tamers: Pandaria is in the quest log'),
(15, 15046, 0, 1, 47, 31952, 8, 'Pet battle option - Battle Pet Tamers: Pandaria is in the quest log'),
(15, 15046, 0, 2, 47, 31954, 8, 'Pet battle option - Grand Master Mo\'ruk is in the quest log'),
(15, 15047, 0, 0, 47, 31930, 8, 'Pet battle option - Battle Pet Tamers: Pandaria is in the quest log'),
(15, 15047, 0, 1, 47, 31952, 8, 'Pet battle option - Battle Pet Tamers: Pandaria is in the quest log'),
(15, 15047, 0, 2, 47, 31955, 8, 'Pet battle option - Grand Master Nishi is in the quest log'),
(15, 15048, 0, 0, 47, 31930, 8, 'Pet battle option - Battle Pet Tamers: Pandaria is in the quest log'),
(15, 15048, 0, 1, 47, 31952, 8, 'Pet battle option - Battle Pet Tamers: Pandaria is in the quest log'),
(15, 15048, 0, 2, 47, 31956, 8, 'Pet battle option - Grand Master Yon is in the quest log'),
(15, 15049, 0, 0, 47, 31930, 8, 'Pet battle option - Battle Pet Tamers: Pandaria is in the quest log'),
(15, 15049, 0, 1, 47, 31952, 8, 'Pet battle option - Battle Pet Tamers: Pandaria is in the quest log'),
(15, 15049, 0, 2, 47, 31957, 8, 'Pet battle option - Grand Master Shu is in the quest log'),
(15, 15050, 0, 0, 47, 31951, 8, 'Pet battle option - Grand Master Aki is in the quest log'),
(15, 15050, 0, 1, 47, 31958, 8, 'Pet battle option - Grand Master Aki is in the quest log'),
(15, 15065, 0, 0, 47, 31966, 8, 'Pet battle option - Battle Pet Tamers: Cataclysm is in the quest log'),
(15, 15065, 0, 1, 47, 31967, 8, 'Pet battle option - Battle Pet Tamers: Cataclysm is in the quest log'),
(15, 15065, 0, 2, 47, 31973, 8, 'Pet battle option - Bordin Steadyfist is in the quest log'),
(15, 15066, 0, 0, 47, 31966, 8, 'Pet battle option - Battle Pet Tamers: Cataclysm is in the quest log'),
(15, 15066, 0, 1, 47, 31967, 8, 'Pet battle option - Battle Pet Tamers: Cataclysm is in the quest log'),
(15, 15066, 0, 2, 47, 31972, 8, 'Pet battle option - Brok is in the quest log'),
(15, 15067, 0, 0, 47, 31966, 8, 'Pet battle option - Battle Pet Tamers: Cataclysm is in the quest log'),
(15, 15067, 0, 1, 47, 31967, 8, 'Pet battle option - Battle Pet Tamers: Cataclysm is in the quest log'),
(15, 15067, 0, 2, 47, 31974, 8, 'Pet battle option - Goz Banefury is in the quest log'),
(15, 15068, 0, 0, 47, 31970, 8, 'Pet battle option - Grand Master Obalis is in the quest log'),
(15, 15068, 0, 1, 47, 31971, 8, 'Pet battle option - Grand Master Obalis is in the quest log'),
(15, 15090, 0, 0, 47, 31930, 8, 'Pet battle option - Battle Pet Tamers: Pandaria is in the quest log'),
(15, 15090, 0, 1, 47, 31952, 8, 'Pet battle option - Battle Pet Tamers: Pandaria is in the quest log'),
(15, 15090, 0, 2, 47, 31991, 8, 'Pet battle option - Grand Master Zusshi is in the quest log'),
(15, 15172, 0, 0, 47, 32175, 8, 'Pet battle option - Darkmoon Pet Battle! is in the quest log'),
(15, 15321, 0, 0, 47, 32428, 8, 'Pet battle option - Pandaren Spirit Tamer is in the quest log'),
(15, 15321, 0, 1, 47, 32434, 8, 'Pet battle option - Burning Pandaren Spirit is in the quest log'),
(15, 15325, 0, 0, 47, 32428, 8, 'Pet battle option - Pandaren Spirit Tamer is in the quest log'),
(15, 15325, 0, 1, 47, 32439, 8, 'Pet battle option - Flowing Pandaren Spirit is in the quest log'),
(15, 15328, 0, 0, 47, 32428, 8, 'Pet battle option - Pandaren Spirit Tamer is in the quest log'),
(15, 15328, 0, 1, 47, 32440, 8, 'Pet battle option - Whispering Pandaren Spirit is in the quest log'),
(15, 15329, 0, 0, 47, 32428, 8, 'Pet battle option - Pandaren Spirit Tamer is in the quest log'),
(15, 15329, 0, 1, 47, 32441, 8, 'Pet battle option - Thundering Pandaren Spirit is in the quest log'),
(15, 15947, 0, 0, 47, 33222, 8, 'Pet battle option - Little Tommy Newcomer is in the quest log');

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN
(63194, 64330, 65648, 65651, 65655, 65656, 66126, 66135, 66136, 66137, 66352, 66372, 66412, 66422, 66436, 66442,
 66452, 66466, 66478, 66512, 66515, 66518, 66520, 66522, 66550, 66551, 66552, 66553, 66557, 66635, 66636, 66638,
 66639, 66675, 66730, 66733, 66734, 66738, 66739, 66741, 66815, 66819, 66822, 66824, 66918, 67370, 68462, 68463,
 68464, 68465, 73626);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `event_type`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `target_type`, `action_param3`, `comment`) VALUES
(63194, 0, 0, 62, 14228, 0, 0, 0, 0, 210, 0, 7, 0, 'Steven Lisbane - On Gossip Option Selected - Start Pet Battle'),
(64330, 0, 0, 62, 14660, 0, 0, 0, 0, 210, 0, 7, 0, 'Julia Stevens - On Gossip Option Selected - Start Pet Battle'),
(65648, 0, 0, 62, 14949, 0, 0, 0, 0, 210, 0, 7, 0, 'Old MacDonald - On Gossip Option Selected - Start Pet Battle'),
(65648, 0, 1, 10, 1, 15, 90000, 90000, 1, 1, 0, 7, 1, 'Old MacDonald - Within 15 Range Out of Combat LoS - Say Line 0'),
(65651, 0, 0, 62, 14813, 0, 0, 0, 0, 210, 0, 7, 0, 'Lindsay - On Gossip Option Selected - Start Pet Battle'),
(65655, 0, 0, 62, 14814, 0, 0, 0, 0, 210, 0, 7, 0, 'Eric Davidson - On Gossip Option Selected - Start Pet Battle'),
(65656, 0, 0, 62, 14815, 0, 0, 0, 0, 210, 0, 7, 0, 'Bill Buckler - On Gossip Option Selected - Start Pet Battle'),
(66126, 0, 0, 62, 14946, 0, 0, 0, 0, 210, 0, 7, 0, 'Zunta - On Gossip Option Selected - Start Pet Battle'),
(66135, 0, 0, 62, 14812, 0, 0, 0, 0, 210, 0, 7, 0, 'Dagra the Fierce - On Gossip Option Selected - Start Pet Battle'),
(66136, 0, 0, 62, 14982, 0, 0, 0, 0, 210, 0, 7, 0, 'Analynn - On Gossip Option Selected - Start Pet Battle'),
(66137, 0, 0, 62, 14983, 0, 0, 0, 0, 210, 0, 7, 0, 'Zonya the Sadist - On Gossip Option Selected - Start Pet Battle'),
(66352, 0, 0, 62, 14984, 0, 0, 0, 0, 210, 0, 7, 0, 'Traitor Gluk - On Gossip Option Selected - Start Pet Battle'),
(66352, 0, 1, 10, 1, 15, 90000, 90000, 1, 1, 0, 7, 1, 'Traitor Gluk - Within 15 Range Out of Combat LoS - Say Line 0'),
(66372, 0, 0, 62, 14987, 0, 0, 0, 0, 210, 0, 7, 0, 'Merda Stronghoof - On Gossip Option Selected - Start Pet Battle'),
(66372, 0, 1, 10, 1, 15, 90000, 90000, 1, 1, 0, 7, 1, 'Merda Stronghoof - Within 15 Range Out of Combat LoS - Say Line 0'),
(66412, 0, 0, 62, 14998, 0, 0, 0, 0, 210, 0, 7, 0, 'Elena Flutterfly - On Gossip Option Selected - Start Pet Battle'),
(66422, 0, 0, 62, 14999, 0, 0, 0, 0, 210, 0, 7, 0, 'Cassandra Kaboom - On Gossip Option Selected - Start Pet Battle'),
(66436, 0, 0, 62, 15007, 0, 0, 0, 0, 210, 0, 7, 0, 'Grazzle the Great - On Gossip Option Selected - Start Pet Battle'),
(66442, 0, 0, 62, 15010, 0, 0, 0, 0, 210, 0, 7, 0, 'Zoltan - On Gossip Option Selected - Start Pet Battle'),
(66452, 0, 0, 62, 15009, 0, 0, 0, 0, 210, 0, 7, 0, 'Kela Grimtotem - On Gossip Option Selected - Start Pet Battle'),
(66452, 0, 1, 10, 1, 15, 90000, 90000, 1, 1, 0, 7, 1, 'Kela Grimtotem - Within 15 Range Out of Combat LoS - Say Line 0'),
(66466, 0, 0, 62, 15011, 0, 0, 0, 0, 210, 0, 7, 0, 'Stone Cold Trixxy - On Gossip Option Selected - Start Pet Battle'),
(66466, 0, 1, 10, 1, 15, 90000, 90000, 1, 1, 0, 7, 1, 'Stone Cold Trixxy - Within 15 Range Out of Combat LoS - Say Line 0'),
(66478, 0, 0, 62, 15015, 0, 0, 0, 0, 210, 0, 7, 0, 'David Kosse - On Gossip Option Selected - Start Pet Battle'),
(66512, 0, 0, 62, 15016, 0, 0, 0, 0, 210, 0, 7, 0, 'Deiza Plaguehorn - On Gossip Option Selected - Start Pet Battle'),
(66515, 0, 0, 62, 15017, 0, 0, 0, 0, 210, 0, 7, 0, 'Kortas Darkhammer - On Gossip Option Selected - Start Pet Battle'),
(66518, 0, 0, 62, 15018, 0, 0, 0, 0, 210, 0, 7, 0, 'Everessa - On Gossip Option Selected - Start Pet Battle'),
(66520, 0, 0, 62, 15019, 0, 0, 0, 0, 210, 0, 7, 0, 'Durin Darkhammer - On Gossip Option Selected - Start Pet Battle'),
(66522, 0, 0, 62, 15020, 0, 0, 0, 0, 210, 0, 7, 0, 'Lydia Accoste - On Gossip Option Selected - Start Pet Battle'),
(66550, 0, 0, 62, 15021, 0, 0, 0, 0, 210, 0, 7, 0, 'Nicki Tinytech - On Gossip Option Selected - Start Pet Battle'),
(66550, 0, 1, 10, 1, 15, 90000, 90000, 1, 1, 0, 7, 1, 'Nicki Tinytech - Within 15 Range Out of Combat LoS - Say Line 0'),
(66551, 0, 0, 62, 15022, 0, 0, 0, 0, 210, 0, 7, 0, 'Ras\'an - On Gossip Option Selected - Start Pet Battle'),
(66552, 0, 0, 62, 15024, 0, 0, 0, 0, 210, 0, 7, 0, 'Narrok - On Gossip Option Selected - Start Pet Battle'),
(66553, 0, 0, 62, 15023, 0, 0, 0, 0, 210, 0, 7, 0, 'Morulu The Elder - On Gossip Option Selected - Start Pet Battle'),
(66557, 0, 0, 62, 15025, 0, 0, 0, 0, 210, 0, 7, 0, 'Bloodknight Antari - On Gossip Option Selected - Start Pet Battle'),
(66635, 0, 0, 62, 15028, 0, 0, 0, 0, 210, 0, 7, 0, 'Beegle Blastfuse - On Gossip Option Selected - Start Pet Battle'),
(66636, 0, 0, 62, 15029, 0, 0, 0, 0, 210, 0, 7, 0, 'Nearly Headless Jacob - On Gossip Option Selected - Start Pet Battle'),
(66638, 0, 0, 62, 15030, 0, 0, 0, 0, 210, 0, 7, 0, 'Okrut Dragonwaste - On Gossip Option Selected - Start Pet Battle'),
(66638, 0, 1, 10, 1, 15, 90000, 90000, 1, 1, 0, 7, 1, 'Okrut Dragonwaste - Within 15 Range Out of Combat LoS - Say Line 0'),
(66639, 0, 0, 62, 15032, 0, 0, 0, 0, 210, 0, 7, 0, 'Gutretch - On Gossip Option Selected - Start Pet Battle'),
(66675, 0, 0, 62, 15035, 0, 0, 0, 0, 210, 0, 7, 0, 'Major Payne - On Gossip Option Selected - Start Pet Battle'),
(66730, 0, 0, 62, 15045, 0, 0, 0, 0, 210, 0, 7, 0, 'Hyuna of the Shrines - On Gossip Option Selected - Start Pet Battle'),
(66733, 0, 0, 62, 15046, 0, 0, 0, 0, 210, 0, 7, 0, 'Mo\'ruk - On Gossip Option Selected - Start Pet Battle'),
(66734, 0, 0, 62, 15047, 0, 0, 0, 0, 210, 0, 7, 0, 'Farmer Nishi - On Gossip Option Selected - Start Pet Battle'),
(66738, 0, 0, 62, 15048, 0, 0, 0, 0, 210, 0, 7, 0, 'Courageous Yon - On Gossip Option Selected - Start Pet Battle'),
(66739, 0, 0, 62, 15049, 0, 0, 0, 0, 210, 0, 7, 0, 'Wastewalker Shu - On Gossip Option Selected - Start Pet Battle'),
(66741, 0, 0, 62, 15050, 0, 0, 0, 0, 210, 0, 7, 0, 'Aki the Chosen - On Gossip Option Selected - Start Pet Battle'),
(66815, 0, 0, 62, 15065, 0, 0, 0, 0, 210, 0, 7, 0, 'Bordin Steadyfist - On Gossip Option Selected - Start Pet Battle'),
(66819, 0, 0, 62, 15066, 0, 0, 0, 0, 210, 0, 7, 0, 'Brok - On Gossip Option Selected - Start Pet Battle'),
(66822, 0, 0, 62, 15067, 0, 0, 0, 0, 210, 0, 7, 0, 'Goz Banefury - On Gossip Option Selected - Start Pet Battle'),
(66822, 0, 1, 10, 1, 15, 90000, 90000, 1, 1, 0, 7, 1, 'Goz Banefury - Within 15 Range Out of Combat LoS - Say Line 0'),
(66824, 0, 0, 62, 15068, 0, 0, 0, 0, 210, 0, 7, 0, 'Obalis - On Gossip Option Selected - Start Pet Battle'),
(66918, 0, 0, 62, 15090, 0, 0, 0, 0, 210, 0, 7, 0, 'Seeker Zusshi - On Gossip Option Selected - Start Pet Battle'),
(67370, 0, 0, 62, 15172, 0, 0, 0, 0, 210, 0, 7, 0, 'Jeremy Feasel - On Gossip Option Selected - Start Pet Battle'),
(68462, 0, 0, 62, 15325, 0, 0, 0, 0, 210, 0, 7, 0, 'Flowing Pandaren Spirit - On Gossip Option Selected - Start Pet Battle'),
(68463, 0, 0, 62, 15321, 0, 0, 0, 0, 210, 0, 7, 0, 'Burning Pandaren Spirit - On Gossip Option Selected - Start Pet Battle'),
(68464, 0, 0, 62, 15328, 0, 0, 0, 0, 210, 0, 7, 0, 'Whispering Pandaren Spirit - On Gossip Option Selected - Start Pet Battle'),
(68465, 0, 0, 62, 15329, 0, 0, 0, 0, 210, 0, 7, 0, 'Thundering Pandaren Spirit - On Gossip Option Selected - Start Pet Battle'),
(73626, 0, 0, 62, 15947, 0, 0, 0, 0, 210, 0, 7, 0, 'Little Tommy Newcomer - On Gossip Option Selected - Start Pet Battle');

-- Jeremy Feasel calls for challengers
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `event_type`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `target_type`, `comment`) VALUES
(67370, 0, 1, 1, 15000, 45000, 45000, 60000, 87, 67370000, 67370001, 67370002, 67370003, 1, 'Jeremy Feasel - Out of Combat - Run Random Script');
DELETE FROM `smart_scripts` WHERE `source_type` = 9 AND `entryorguid` BETWEEN 67370000 AND 67370003;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `event_type`, `event_param1`, `event_param2`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
(67370000, 9, 0, 0, 1000, 2000, 1, 0, 1, 'Jeremy Feasel - On Script - Say Line 0'),
(67370001, 9, 0, 0, 1000, 2000, 1, 1, 1, 'Jeremy Feasel - On Script - Say Line 1'),
(67370002, 9, 0, 0, 1000, 2000, 1, 2, 1, 'Jeremy Feasel - On Script - Say Line 2'),
(67370003, 9, 0, 0, 1000, 2000, 1, 3, 1, 'Jeremy Feasel - On Script - Say Line 3');

DELETE FROM `creature_text` WHERE `CreatureID` IN (65648, 66352, 66372, 66452, 66466, 66550, 66638, 66822, 67370);
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `comment`) VALUES
(65648, 0, 0, 'I had a farm once, but that was a long time ago. I prefer a good battle, don\'t you?', 12, 0, 100, 0, 0, 0, 66835, 'Old MacDonald - Say Line 0'),
(66352, 0, 0, 'Stupid snake. I said shoot fire!', 12, 0, 100, 0, 0, 0, 67515, 'Traitor Gluk - Say Line 0'),
(66372, 0, 0, 'This land has endured much, and yet it thrives in the wake of the worldbreaker. You will find that my pets possess similar fortitude.', 12, 0, 100, 0, 0, 0, 67516, 'Merda Stronghoof - Say Line 0'),
(66452, 0, 0, 'I see you\'re a battle pet trainer, $r. How about you test your skills against the might of a Grimtotem?', 12, 0, 100, 0, 0, 0, 67622, 'Kela Grimtotem - Say Line 0'),
(66466, 0, 0, 'How you doin\', sugar?', 12, 0, 100, 0, 0, 0, 67641, 'Stone Cold Trixxy - Say Line 0'),
(66550, 0, 0, 'Is Sploder\'s fuse supposed to be lit? There\'s a smudge on page 7...', 12, 0, 100, 0, 0, 0, 68515, 'Nicki Tinytech - Say Line 0'),
(66638, 0, 0, 'Get those ropes tied down, team! We need this drake secured immediately.', 12, 0, 100, 0, 0, 0, 67809, 'Okrut Dragonwaste - Say Line 0'),
(66822, 0, 0, 'You must be the trainer I\'ve heard about. Tell me, do you fear defeat?', 12, 0, 100, 0, 0, 0, 67927, 'Goz Banefury - Say Line 0'),
(67370, 0, 0, 'Pet battles! Here, in the Ring of Glory!', 12, 0, 100, 70, 0, 0, 68897, 'Jeremy Feasel - Say Line 0'),
(67370, 1, 0, 'Tamers! Can YOUR pets best a team of the Faire\'s Finest?', 12, 0, 100, 70, 0, 0, 68898, 'Jeremy Feasel - Say Line 1'),
(67370, 2, 0, 'A challenge to tamers, big and small! Can you battle my pets, and best them all?', 12, 0, 100, 70, 0, 0, 68899, 'Jeremy Feasel - Say Line 2'),
(67370, 3, 0, 'Put your pets to the test, and challenge the best!', 12, 0, 100, 70, 0, 0, 68900, 'Jeremy Feasel - Say Line 3');
