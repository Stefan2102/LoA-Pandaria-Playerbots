-- Battle pet trainer quests: most of the trainers' quests had nobody to start or finish them.
-- Zunta, The Pet Tamer (31812) leads from Varzok to Zunta, and Dagra the Fierce (31813) from Zunta to Dagra. Both were attached to Zunta the wrong way round.
DELETE FROM `creature_queststarter` WHERE `quest` IN
(31316, 31693, 31724, 31725, 31726, 31728, 31729, 31780, 31781, 31812, 31813, 31814, 31815, 31817, 31818, 31819,
 31850, 31851, 31852, 31854, 31862, 31870, 31871, 31872, 31889, 31891, 31897, 31902, 31903, 31904, 31905, 31906,
 31907, 31908, 31909, 31910, 31911, 31912, 31913, 31914, 31915, 31916, 31917, 31918, 31919, 31920, 31921, 31922,
 31923, 31924, 31925, 31926, 31927, 31928, 31929, 31930, 31931, 31932, 31933, 31934, 31935, 31951, 31952, 31953,
 31954, 31955, 31956, 31957, 31958, 31966, 31967, 31970, 31971, 31972, 31973, 31974, 31975, 31976, 31977, 31980,
 31981, 31982, 31983, 31984, 31985, 31986, 31991, 32008, 32009, 32175, 32428, 32434, 32439, 32440, 32441, 32603,
 32604, 32863, 32868, 32869, 33136, 33137, 33222);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(63194, 31728), -- Steven Lisbane - Bill Buckler
(63194, 31852), -- Steven Lisbane - Steven Lisbane
(63596, 31316), -- Audrey Burnhep - Julia, The Pet Tamer
(63596, 31889), -- Audrey Burnhep - Battle Pet Tamers: Kalimdor
(63596, 31902), -- Audrey Burnhep - Battle Pet Tamers: Eastern Kingdoms
(63596, 31919), -- Audrey Burnhep - Battle Pet Tamers: Outland
(63596, 31927), -- Audrey Burnhep - Battle Pet Tamers: Northrend
(63596, 31930), -- Audrey Burnhep - Battle Pet Tamers: Pandaria
(63596, 31966), -- Audrey Burnhep - Battle Pet Tamers: Cataclysm
(63596, 32008), -- Audrey Burnhep - Audrey Burnhep
(63596, 32863), -- Audrey Burnhep - What We've Been Training For
(63626, 31812), -- Varzok - Zunta, The Pet Tamer
(63626, 31891), -- Varzok - Battle Pet Tamers: Kalimdor
(63626, 31903), -- Varzok - Battle Pet Tamers: Eastern Kingdoms
(63626, 31921), -- Varzok - Battle Pet Tamers: Outland
(63626, 31929), -- Varzok - Battle Pet Tamers: Northrend
(63626, 31952), -- Varzok - Battle Pet Tamers: Pandaria
(63626, 31967), -- Varzok - Battle Pet Tamers: Cataclysm
(63626, 32009), -- Varzok - Varzok
(63626, 32863), -- Varzok - What We've Been Training For
(64330, 31693), -- Julia Stevens - Julia Stevens
(64330, 31724), -- Julia Stevens - Old MacDonald
(64572, 32428), -- Sara Finkleswitch - Pandaren Spirit Tamer
(64572, 32603), -- Sara Finkleswitch - Beasts of Fable
(64572, 32604), -- Sara Finkleswitch - Beasts of Fable Book I
(64572, 32863), -- Sara Finkleswitch - What We've Been Training For
(64572, 32868), -- Sara Finkleswitch - Beasts of Fable Book II
(64572, 32869), -- Sara Finkleswitch - Beasts of Fable Book III
(64582, 32428), -- Gentle San - Pandaren Spirit Tamer
(64582, 32603), -- Gentle San - Beasts of Fable
(64582, 32604), -- Gentle San - Beasts of Fable Book I
(64582, 32863), -- Gentle San - What We've Been Training For
(64582, 32868), -- Gentle San - Beasts of Fable Book II
(64582, 32869), -- Gentle San - Beasts of Fable Book III
(65648, 31725), -- Old MacDonald - Lindsay
(65648, 31780), -- Old MacDonald - Old MacDonald
(65651, 31726), -- Lindsay - Eric Davidson
(65651, 31781), -- Lindsay - Lindsay
(65655, 31729), -- Eric Davidson - Steven Lisbane
(65655, 31850), -- Eric Davidson - Eric Davidson
(65656, 31851), -- Bill Buckler - Bill Buckler
(65656, 31917), -- Bill Buckler - A Tamer's Homecoming
(66126, 31813), -- Zunta - Dagra the Fierce
(66126, 31818), -- Zunta - Zunta
(66135, 31814), -- Dagra the Fierce - Analynn
(66135, 31819), -- Dagra the Fierce - Dagra the Fierce
(66136, 31815), -- Analynn - Zonya the Sadist
(66136, 31854), -- Analynn - Analynn
(66137, 31817), -- Zonya the Sadist - Merda Stronghoof
(66137, 31862), -- Zonya the Sadist - Zonya the Sadist
(66352, 31871), -- Traitor Gluk - Traitor Gluk
(66372, 31870), -- Merda Stronghoof - Cassandra Kaboom
(66372, 31872), -- Merda Stronghoof - Merda Stronghoof
(66412, 31908), -- Elena Flutterfly - Elena Flutterfly
(66422, 31904), -- Cassandra Kaboom - Cassandra Kaboom
(66422, 31918), -- Cassandra Kaboom - A Tamer's Homecoming
(66436, 31905), -- Grazzle the Great - Grazzle the Great
(66442, 31907), -- Zoltan - Zoltan
(66452, 31906), -- Kela Grimtotem - Kela Grimtotem
(66466, 31897), -- Stone Cold Trixxy - Grand Master Trixxy
(66466, 31909), -- Stone Cold Trixxy - Grand Master Trixxy
(66466, 31975), -- Stone Cold Trixxy - The Returning Champion
(66466, 31977), -- Stone Cold Trixxy - The Returning Champion
(66478, 31910), -- David Kosse - David Kosse
(66512, 31911), -- Deiza Plaguehorn - Deiza Plaguehorn
(66515, 31912), -- Kortas Darkhammer - Kortas Darkhammer
(66518, 31913), -- Everessa - Everessa
(66520, 31914), -- Durin Darkhammer - Durin Darkhammer
(66522, 31915), -- Lydia Accoste - Grand Master Lydia Accoste
(66522, 31916), -- Lydia Accoste - Grand Master Lydia Accoste
(66522, 31976), -- Lydia Accoste - The Returning Champion
(66522, 31980), -- Lydia Accoste - The Returning Champion
(66550, 31922), -- Nicki Tinytech - Nicki Tinytech
(66551, 31923), -- Ras'an - Ras'an
(66552, 31924), -- Narrok - Narrok
(66553, 31925), -- Morulu The Elder - Morulu The Elder
(66557, 31920), -- Bloodknight Antari - Grand Master Antari
(66557, 31926), -- Bloodknight Antari - Grand Master Antari
(66557, 31981), -- Bloodknight Antari - Exceeding Expectations
(66557, 31982), -- Bloodknight Antari - Exceeding Expectations
(66635, 31931), -- Beegle Blastfuse - Beegle Blastfuse
(66636, 31932), -- Nearly Headless Jacob - Nearly Headless Jacob
(66638, 31933), -- Okrut Dragonwaste - Okrut Dragonwaste
(66639, 31934), -- Gutretch - Gutretch
(66675, 31928), -- Major Payne - Grand Master Payne
(66675, 31935), -- Major Payne - Grand Master Payne
(66675, 31983), -- Major Payne - A Brief Reprieve
(66675, 31984), -- Major Payne - A Brief Reprieve
(66730, 31953), -- Hyuna of the Shrines - Grand Master Hyuna
(66733, 31954), -- Mo'ruk - Grand Master Mo'ruk
(66734, 31955), -- Farmer Nishi - Grand Master Nishi
(66738, 31956), -- Courageous Yon - Grand Master Yon
(66739, 31957), -- Wastewalker Shu - Grand Master Shu
(66741, 31951), -- Aki the Chosen - Grand Master Aki
(66741, 31958), -- Aki the Chosen - Grand Master Aki
(66815, 31973), -- Bordin Steadyfist - Bordin Steadyfist
(66819, 31972), -- Brok - Brok
(66822, 31974), -- Goz Banefury - Goz Banefury
(66824, 31970), -- Obalis - Grand Master Obalis
(66824, 31971), -- Obalis - Grand Master Obalis
(66824, 31985), -- Obalis - The Triumphant Return
(66824, 31986), -- Obalis - The Triumphant Return
(66918, 31991), -- Seeker Zusshi - Grand Master Zusshi
(67370, 32175), -- Jeremy Feasel - Darkmoon Pet Battle!
(68462, 32439), -- Flowing Pandaren Spirit - Flowing Pandaren Spirit
(68463, 32434), -- Burning Pandaren Spirit - Burning Pandaren Spirit
(68464, 32440), -- Whispering Pandaren Spirit - Whispering Pandaren Spirit
(68465, 32441), -- Thundering Pandaren Spirit - Thundering Pandaren Spirit
(73082, 33136), -- Master Li - The Rainy Day is Here
(73082, 33137), -- Master Li - The Celestial Tournament
(73626, 33222); -- Little Tommy Newcomer - Little Tommy Newcomer

DELETE FROM `creature_questender` WHERE `quest` IN
(31316, 31693, 31724, 31725, 31726, 31728, 31729, 31780, 31781, 31812, 31813, 31814, 31815, 31817, 31818, 31819,
 31850, 31851, 31852, 31854, 31862, 31870, 31871, 31872, 31889, 31897, 31904, 31905, 31906, 31907, 31908, 31909,
 31910, 31911, 31912, 31913, 31914, 31915, 31916, 31917, 31918, 31920, 31922, 31923, 31924, 31925, 31926, 31928,
 31931, 31932, 31933, 31934, 31935, 31951, 31953, 31954, 31955, 31956, 31957, 31958, 31970, 31971, 31972, 31973,
 31974, 31975, 31976, 31977, 31980, 31981, 31982, 31983, 31984, 31985, 31986, 31991, 32008, 32009, 32175, 32428,
 32434, 32439, 32440, 32441, 32603, 32604, 32863, 32868, 32869, 33136, 33137, 33222);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(63194, 31729), -- Steven Lisbane - Steven Lisbane
(63194, 31852), -- Steven Lisbane - Steven Lisbane
(63596, 31917), -- Audrey Burnhep - A Tamer's Homecoming
(63596, 31975), -- Audrey Burnhep - The Returning Champion
(63596, 31976), -- Audrey Burnhep - The Returning Champion
(63596, 31981), -- Audrey Burnhep - Exceeding Expectations
(63596, 31984), -- Audrey Burnhep - A Brief Reprieve
(63596, 31985), -- Audrey Burnhep - The Triumphant Return
(63596, 32008), -- Audrey Burnhep - Audrey Burnhep
(63596, 32863), -- Audrey Burnhep - What We've Been Training For
(63626, 31918), -- Varzok - A Tamer's Homecoming
(63626, 31977), -- Varzok - The Returning Champion
(63626, 31980), -- Varzok - The Returning Champion
(63626, 31982), -- Varzok - Exceeding Expectations
(63626, 31983), -- Varzok - A Brief Reprieve
(63626, 31986), -- Varzok - The Triumphant Return
(63626, 32009), -- Varzok - Varzok
(63626, 32863), -- Varzok - What We've Been Training For
(64330, 31316), -- Julia Stevens - Julia, The Pet Tamer
(64330, 31693), -- Julia Stevens - Julia Stevens
(64572, 32428), -- Sara Finkleswitch - Pandaren Spirit Tamer
(64572, 32603), -- Sara Finkleswitch - Beasts of Fable
(64572, 32604), -- Sara Finkleswitch - Beasts of Fable Book I
(64572, 32863), -- Sara Finkleswitch - What We've Been Training For
(64572, 32868), -- Sara Finkleswitch - Beasts of Fable Book II
(64572, 32869), -- Sara Finkleswitch - Beasts of Fable Book III
(64582, 32428), -- Gentle San - Pandaren Spirit Tamer
(64582, 32603), -- Gentle San - Beasts of Fable
(64582, 32604), -- Gentle San - Beasts of Fable Book I
(64582, 32863), -- Gentle San - What We've Been Training For
(64582, 32868), -- Gentle San - Beasts of Fable Book II
(64582, 32869), -- Gentle San - Beasts of Fable Book III
(65648, 31724), -- Old MacDonald - Old MacDonald
(65648, 31780), -- Old MacDonald - Old MacDonald
(65651, 31725), -- Lindsay - Lindsay
(65651, 31781), -- Lindsay - Lindsay
(65655, 31726), -- Eric Davidson - Eric Davidson
(65655, 31850), -- Eric Davidson - Eric Davidson
(65656, 31728), -- Bill Buckler - Bill Buckler
(65656, 31851), -- Bill Buckler - Bill Buckler
(66126, 31812), -- Zunta - Zunta, The Pet Tamer
(66126, 31818), -- Zunta - Zunta
(66135, 31813), -- Dagra the Fierce - Dagra the Fierce
(66135, 31819), -- Dagra the Fierce - Dagra the Fierce
(66136, 31814), -- Analynn - Analynn
(66136, 31854), -- Analynn - Analynn
(66137, 31815), -- Zonya the Sadist - Zonya the Sadist
(66137, 31862), -- Zonya the Sadist - Zonya the Sadist
(66260, 31889), -- Master Hight - Battle Pet Tamers: Kalimdor
(66352, 31871), -- Traitor Gluk - Traitor Gluk
(66372, 31817), -- Merda Stronghoof - Merda Stronghoof
(66372, 31872), -- Merda Stronghoof - Merda Stronghoof
(66412, 31908), -- Elena Flutterfly - Elena Flutterfly
(66422, 31870), -- Cassandra Kaboom - Cassandra Kaboom
(66422, 31904), -- Cassandra Kaboom - Cassandra Kaboom
(66436, 31905), -- Grazzle the Great - Grazzle the Great
(66442, 31907), -- Zoltan - Zoltan
(66452, 31906), -- Kela Grimtotem - Kela Grimtotem
(66466, 31897), -- Stone Cold Trixxy - Grand Master Trixxy
(66466, 31909), -- Stone Cold Trixxy - Grand Master Trixxy
(66478, 31910), -- David Kosse - David Kosse
(66512, 31911), -- Deiza Plaguehorn - Deiza Plaguehorn
(66515, 31912), -- Kortas Darkhammer - Kortas Darkhammer
(66518, 31913), -- Everessa - Everessa
(66520, 31914), -- Durin Darkhammer - Durin Darkhammer
(66522, 31915), -- Lydia Accoste - Grand Master Lydia Accoste
(66522, 31916), -- Lydia Accoste - Grand Master Lydia Accoste
(66550, 31922), -- Nicki Tinytech - Nicki Tinytech
(66551, 31923), -- Ras'an - Ras'an
(66552, 31924), -- Narrok - Narrok
(66553, 31925), -- Morulu The Elder - Morulu The Elder
(66557, 31920), -- Bloodknight Antari - Grand Master Antari
(66557, 31926), -- Bloodknight Antari - Grand Master Antari
(66635, 31931), -- Beegle Blastfuse - Beegle Blastfuse
(66636, 31932), -- Nearly Headless Jacob - Nearly Headless Jacob
(66638, 31933), -- Okrut Dragonwaste - Okrut Dragonwaste
(66639, 31934), -- Gutretch - Gutretch
(66675, 31928), -- Major Payne - Grand Master Payne
(66675, 31935), -- Major Payne - Grand Master Payne
(66730, 31953), -- Hyuna of the Shrines - Grand Master Hyuna
(66733, 31954), -- Mo'ruk - Grand Master Mo'ruk
(66734, 31955), -- Farmer Nishi - Grand Master Nishi
(66738, 31956), -- Courageous Yon - Grand Master Yon
(66739, 31957), -- Wastewalker Shu - Grand Master Shu
(66741, 31951), -- Aki the Chosen - Grand Master Aki
(66741, 31958), -- Aki the Chosen - Grand Master Aki
(66815, 31973), -- Bordin Steadyfist - Bordin Steadyfist
(66819, 31972), -- Brok - Brok
(66822, 31974), -- Goz Banefury - Goz Banefury
(66824, 31970), -- Obalis - Grand Master Obalis
(66824, 31971), -- Obalis - Grand Master Obalis
(66918, 31991), -- Seeker Zusshi - Grand Master Zusshi
(67370, 32175), -- Jeremy Feasel - Darkmoon Pet Battle!
(68462, 32439), -- Flowing Pandaren Spirit - Flowing Pandaren Spirit
(68463, 32434), -- Burning Pandaren Spirit - Burning Pandaren Spirit
(68464, 32440), -- Whispering Pandaren Spirit - Whispering Pandaren Spirit
(68465, 32441), -- Thundering Pandaren Spirit - Thundering Pandaren Spirit
(73082, 33136), -- Master Li - The Rainy Day is Here
(73082, 33137), -- Master Li - The Celestial Tournament
(73626, 33222); -- Little Tommy Newcomer - Little Tommy Newcomer

UPDATE `creature_template` SET `npcflag` = `npcflag` | 2 WHERE `entry` = 64572; -- Sara Finkleswitch

-- Kela Grimtotem, Zoltan and Elena Flutterfly: beating the trainer was never asked for
DELETE FROM `quest_objective` WHERE `id` IN (269192, 269193, 269194);
INSERT INTO `quest_objective` (`questId`, `id`, `index`, `type`, `objectId`, `amount`, `flags`, `description`) VALUES
(31906, 269192, 1, 11, 66452, 1, 0, 'Defeat Kela Grimtotem'),
(31907, 269193, 0, 11, 66442, 1, 0, 'Defeat Zoltan'),
(31908, 269194, 1, 11, 66412, 1, 0, 'Defeat Elena Flutterfly');

-- Nobody ends the tamer tours, they are handed in from the quest log. Two of the Horde versions missed the flag for that.
UPDATE `quest_template` SET `Flags` = `Flags` | 65536 WHERE `ID` IN (31903, 31952);

-- Battle Pet Tamers: Eastern Kingdoms, the Alliance version, did not exist. Lydia Accoste and five daily quests could not be reached without it.
DELETE FROM `quest_template` WHERE `ID` = 31902;
INSERT INTO `quest_template` (`ID`, `QuestType`, `QuestLevel`, `MinLevel`, `QuestPackageID`, `QuestSortID`, `QuestInfoID`, `SuggestedGroupNum`,
    `RewardNextQuest`, `RewardXPDifficulty`, `RewardMoney`, `RewardBonusMoney`, `RewardDisplaySpell`, `RewardSpell`, `RewardHonor`, `RewardKillHonor`,
    `StartItem`, `Flags`, `FlagsEx`, `RewardItem1`, `RewardAmount1`, `RewardItem2`, `RewardAmount2`, `RewardItem3`,
    `RewardAmount3`, `RewardItem4`, `RewardAmount4`, `ItemDrop1`, `ItemDropQuantity1`, `ItemDrop2`, `ItemDropQuantity2`, `ItemDrop3`,
    `ItemDropQuantity3`, `ItemDrop4`, `ItemDropQuantity4`, `RewardChoiceItemID1`, `RewardChoiceItemQuantity1`, `RewardChoiceItemID2`, `RewardChoiceItemQuantity2`, `RewardChoiceItemID3`,
    `RewardChoiceItemQuantity3`, `RewardChoiceItemID4`, `RewardChoiceItemQuantity4`, `RewardChoiceItemID5`, `RewardChoiceItemQuantity5`, `RewardChoiceItemID6`, `RewardChoiceItemQuantity6`, `POIContinent`,
    `POIx`, `POIy`, `POIPriority`, `RewardTitle`, `RewardArenaPoints`, `RewardSkillLineID`, `RewardNumSkillUps`, `PortraitGiver`,
    `PortraitTurnIn`, `RewardFactionID1`, `RewardFactionValue1`, `RewardFactionOverride1`, `RewardFactionID2`, `RewardFactionValue2`, `RewardFactionOverride2`, `RewardFactionID3`,
    `RewardFactionValue3`, `RewardFactionOverride3`, `RewardFactionID4`, `RewardFactionValue4`, `RewardFactionOverride4`, `RewardFactionID5`, `RewardFactionValue5`, `RewardFactionOverride5`,
    `RewardFactionFlags`, `RewardCurrencyID1`, `RewardCurrencyQty1`, `RewardCurrencyID2`, `RewardCurrencyQty2`, `RewardCurrencyID3`, `RewardCurrencyQty3`, `RewardCurrencyID4`,
    `RewardCurrencyQty4`, `AcceptedSoundKitID`, `CompleteSoundKitID`, `AreaGroupID`, `TimeAllowed`, `AllowableRaces`, `LogTitle`, `LogDescription`,
    `QuestDescription`, `AreaDescription`, `PortraitGiverText`, `PortraitGiverName`, `PortraitTurnInText`, `PortraitTurnInName`, `QuestCompletionLog`, `VerifiedBuild`)
SELECT 31902, `QuestType`, `QuestLevel`, `MinLevel`, `QuestPackageID`, `QuestSortID`, `QuestInfoID`, `SuggestedGroupNum`,
    `RewardNextQuest`, `RewardXPDifficulty`, `RewardMoney`, `RewardBonusMoney`, `RewardDisplaySpell`, `RewardSpell`, `RewardHonor`, `RewardKillHonor`,
    `StartItem`, `Flags`, `FlagsEx`, `RewardItem1`, `RewardAmount1`, `RewardItem2`, `RewardAmount2`, `RewardItem3`,
    `RewardAmount3`, `RewardItem4`, `RewardAmount4`, `ItemDrop1`, `ItemDropQuantity1`, `ItemDrop2`, `ItemDropQuantity2`, `ItemDrop3`,
    `ItemDropQuantity3`, `ItemDrop4`, `ItemDropQuantity4`, `RewardChoiceItemID1`, `RewardChoiceItemQuantity1`, `RewardChoiceItemID2`, `RewardChoiceItemQuantity2`, `RewardChoiceItemID3`,
    `RewardChoiceItemQuantity3`, `RewardChoiceItemID4`, `RewardChoiceItemQuantity4`, `RewardChoiceItemID5`, `RewardChoiceItemQuantity5`, `RewardChoiceItemID6`, `RewardChoiceItemQuantity6`, `POIContinent`,
    `POIx`, `POIy`, `POIPriority`, `RewardTitle`, `RewardArenaPoints`, `RewardSkillLineID`, `RewardNumSkillUps`, `PortraitGiver`,
    0, `RewardFactionID1`, `RewardFactionValue1`, `RewardFactionOverride1`, `RewardFactionID2`, `RewardFactionValue2`, `RewardFactionOverride2`, `RewardFactionID3`,
    `RewardFactionValue3`, `RewardFactionOverride3`, `RewardFactionID4`, `RewardFactionValue4`, `RewardFactionOverride4`, `RewardFactionID5`, `RewardFactionValue5`, `RewardFactionOverride5`,
    `RewardFactionFlags`, `RewardCurrencyID1`, `RewardCurrencyQty1`, `RewardCurrencyID2`, `RewardCurrencyQty2`, `RewardCurrencyID3`, `RewardCurrencyQty3`, `RewardCurrencyID4`,
    `RewardCurrencyQty4`, `AcceptedSoundKitID`, `CompleteSoundKitID`, `AreaGroupID`, `TimeAllowed`, 18875469, `LogTitle`, `LogDescription`,
    `QuestDescription`, `AreaDescription`, `PortraitGiverText`, `PortraitGiverName`, '', '', `QuestCompletionLog`, 0
FROM `quest_template` WHERE `ID` = 31903;
DELETE FROM `quest_objective` WHERE `questId` = 31902;
INSERT INTO `quest_objective` (`questId`, `id`, `index`, `type`, `objectId`, `amount`, `flags`, `description`) VALUES
(31902, 269176, 5, 11, 66478, 1, 0, 'Defeat David Kosse'),
(31902, 269177, 6, 11, 66512, 1, 0, 'Defeat Deiza Plaguehorn'),
(31902, 269178, 7, 11, 66515, 1, 0, 'Defeat Kortas Darkhammer'),
(31902, 269179, 8, 11, 66518, 1, 0, 'Defeat Everessa'),
(31902, 269180, 9, 11, 66520, 1, 0, 'Defeat Durin Darkhammer');

-- Quest order
INSERT IGNORE INTO `quest_template_addon` (`ID`) VALUES (31902), (32428), (32603);
UPDATE `quest_template_addon` SET `NextQuestID` = 31915 WHERE `ID` = 31902;
-- The tours of Kalimdor and the Eastern Kingdoms open after the homecoming quest of each faction
UPDATE `quest_template_addon` SET `PrevQuestID` = 31917 WHERE `ID` IN (31889, 31902); -- after A Tamer's Homecoming
UPDATE `quest_template_addon` SET `PrevQuestID` = 31918 WHERE `ID` IN (31891, 31903); -- after A Tamer's Homecoming
-- Daily quests of the trainers open after the grand master of their continent. The Horde ones asked for an Alliance quest.
UPDATE `quest_template_addon` SET `PrevQuestID` = 31897 WHERE `ID` IN (31818, 31819, 31854, 31862, 31871, 31872, 31904, 31905, 31906, 31907, 31908); -- after Grand Master Trixxy
UPDATE `quest_template_addon` SET `PrevQuestID` = 31915 WHERE `ID` IN (31693, 31780, 31781, 31850, 31851, 31852, 31910, 31911, 31912, 31913, 31914); -- after Grand Master Lydia Accoste
-- Outland
UPDATE `quest_template_addon` SET `PrevQuestID` = 31915 WHERE `ID` IN (31919); -- after Grand Master Lydia Accoste
UPDATE `quest_template_addon` SET `PrevQuestID` = 31897 WHERE `ID` IN (31921); -- after Grand Master Trixxy
UPDATE `quest_template_addon` SET `PrevQuestID` = 31920 WHERE `ID` IN (31922, 31923, 31924, 31925, 31981, 31982); -- after Grand Master Antari
-- Northrend
UPDATE `quest_template_addon` SET `PrevQuestID` = 31920 WHERE `ID` IN (31927, 31929); -- after Grand Master Antari
UPDATE `quest_template_addon` SET `PrevQuestID` = 31928 WHERE `ID` IN (31931, 31932, 31933, 31934, 31983, 31984); -- after Grand Master Payne
-- Cataclysm
UPDATE `quest_template_addon` SET `PrevQuestID` = 31928 WHERE `ID` IN (31966, 31967); -- after Grand Master Payne
UPDATE `quest_template_addon` SET `PrevQuestID` = 31970 WHERE `ID` IN (31972, 31973, 31974, 31985, 31986); -- after Grand Master Obalis
-- Pandaria
UPDATE `quest_template_addon` SET `PrevQuestID` = 31970 WHERE `ID` IN (31930, 31952); -- after Grand Master Obalis
UPDATE `quest_template_addon` SET `PrevQuestID` = 31951 WHERE `ID` IN (31953, 31954, 31955, 31956, 31957, 31991); -- after Grand Master Aki
UPDATE `quest_template_addon` SET `PrevQuestID` = 32428 WHERE `ID` IN (32434, 32439, 32440, 32441); -- after Pandaren Spirit Tamer
-- Beasts of Fable opens after Grand Master Aki
UPDATE `quest_template_addon` SET `NextQuestID` = 32603 WHERE `ID` = 31951;
-- Each grand master follows the tour of either faction. The two tours already name him as their next quest, so one of them is enough;
-- a fixed previous quest here shut out the other faction.
UPDATE `quest_template_addon` SET `PrevQuestID` = 0 WHERE `ID` IN (31897, 31915, 31920, 31928, 31951, 31970);
-- The Returning Champion comes from the second of the two grand masters, see the conditions below
UPDATE `quest_template_addon` SET `PrevQuestID` = 0 WHERE `ID` IN (31975, 31976, 31977, 31980);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (19, 20) AND `SourceEntry` IN
(31308, 31548, 31552, 31556, 31571, 31573, 31576, 31579, 31582, 31585, 31588, 31591, 31975, 31976, 31977, 31980,
 32008, 32009);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionValue1`, `Comment`) VALUES
(19, 0, 31308, 0, 25, 119467, 'Learning the Ropes - Requires Battle Pet Training'),
(19, 0, 31548, 0, 25, 119467, 'Learning the Ropes - Requires Battle Pet Training'),
(19, 0, 31552, 0, 25, 119467, 'Learning the Ropes - Requires Battle Pet Training'),
(19, 0, 31556, 0, 25, 119467, 'Learning the Ropes - Requires Battle Pet Training'),
(19, 0, 31571, 0, 25, 119467, 'Learning the Ropes - Requires Battle Pet Training'),
(19, 0, 31573, 0, 25, 119467, 'Learning the Ropes - Requires Battle Pet Training'),
(19, 0, 31576, 0, 25, 119467, 'Learning the Ropes - Requires Battle Pet Training'),
(19, 0, 31579, 0, 25, 119467, 'Learning the Ropes - Requires Battle Pet Training'),
(19, 0, 31582, 0, 25, 119467, 'Learning the Ropes - Requires Battle Pet Training'),
(19, 0, 31585, 0, 25, 119467, 'Learning the Ropes - Requires Battle Pet Training'),
(19, 0, 31588, 0, 25, 119467, 'Learning the Ropes - Requires Battle Pet Training'),
(19, 0, 31591, 0, 25, 119467, 'Learning the Ropes - Requires Battle Pet Training'),
(19, 0, 31975, 0, 8, 31897, 'The Returning Champion - Requires Grand Master Trixxy'),
(19, 0, 31975, 0, 8, 31915, 'The Returning Champion - Requires Grand Master Lydia Accoste'),
(19, 0, 31976, 0, 8, 31897, 'The Returning Champion - Requires Grand Master Trixxy'),
(19, 0, 31976, 0, 8, 31915, 'The Returning Champion - Requires Grand Master Lydia Accoste'),
(19, 0, 31977, 0, 8, 31897, 'The Returning Champion - Requires Grand Master Trixxy'),
(19, 0, 31977, 0, 8, 31915, 'The Returning Champion - Requires Grand Master Lydia Accoste'),
(19, 0, 31980, 0, 8, 31897, 'The Returning Champion - Requires Grand Master Trixxy'),
(19, 0, 31980, 0, 8, 31915, 'The Returning Champion - Requires Grand Master Lydia Accoste'),
(19, 0, 32008, 0, 110, 3, 'Audrey Burnhep - Requires a battle pet of level 3'),
(19, 0, 32009, 0, 110, 3, 'Varzok - Requires a battle pet of level 3');
