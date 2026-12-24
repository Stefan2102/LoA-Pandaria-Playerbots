-- Northshire: quest order of the monk, mage and priest

-- The monk's letter came right after the first quest and "Join the Battle!" right after the letter, so "Lions for Lambs" and
-- "Palm of the Tiger" could be skipped. The next steps pointed to the quests of other classes.
UPDATE `quest_template_addon` SET `NextQuestID` = 31140, `ExclusiveGroup` = 0 WHERE `ID` = 31139; -- Beating Them Back!
UPDATE `quest_template_addon` SET `NextQuestID` = 31141, `ExclusiveGroup` = 0 WHERE `ID` = 31140; -- Lions for Lambs
UPDATE `quest_template_addon` SET `PrevQuestID` = 31140, `NextQuestID` = 31142, `ExclusiveGroup` = 0 WHERE `ID` = 31141; -- Calligraphed Letter
UPDATE `quest_template_addon` SET `ExclusiveGroup` = 0 WHERE `ID` = 31142; -- Palm of the Tiger
UPDATE `quest_template_addon` SET `PrevQuestID` = 31142, `NextQuestID` = 31144, `ExclusiveGroup` = 0 WHERE `ID` = 31143; -- Join the Battle!

-- "Fear No Evil" of the mage waited for the priest's "Join the Battle!" and the other way round
UPDATE `quest_template_addon` SET `PrevQuestID` = 28784 WHERE `ID` = 28808; -- Mage
UPDATE `quest_template_addon` SET `PrevQuestID` = 28786 WHERE `ID` = 28810; -- Priest
