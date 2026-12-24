-- Battle pet trainers: Learning the Ropes, On The Mend, Level Up! and Got one!
-- Every starting zone and faction hub trainer teaches the same four quests, each with its own quest ids. None of them had
-- a quest giver or a turn-in, so a new pet trainer could never start the questline.
DELETE FROM `creature_queststarter` WHERE `id` IN (63014, 63061, 63067, 63070, 63073, 63075, 63077, 63080, 63083, 63086);
DELETE FROM `creature_queststarter` WHERE `id` = 63596 AND `quest` IN (31591, 31592, 31821, 31593);
DELETE FROM `creature_queststarter` WHERE `id` = 63626 AND `quest` IN (31588, 31589, 31827, 31590);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(63014, 31308), (63014, 31309), (63014, 31785), (63014, 31550), -- Marcus Jensen, Elwynn Forest
(63061, 31571), (63061, 31572), (63061, 31830), (63061, 31570), -- Narzak, Durotar
(63067, 31573), (63067, 31574), (63067, 31831), (63067, 31575), -- Naleen, Mulgore
(63070, 31552), (63070, 31553), (63070, 31826), (63070, 31555), -- Valeena, Teldrassil
(63073, 31576), (63073, 31577), (63073, 31823), (63073, 31578), -- Ansel Fincap, Tirisfal Glades
(63075, 31548), (63075, 31549), (63075, 31822), (63075, 31551), -- Grady Bannson, Dun Morogh
(63077, 31556), (63077, 31568), (63077, 31825), (63077, 31569), -- Lehna, Azuremyst Isle
(63080, 31579), (63080, 31580), (63080, 31824), (63080, 31581), -- Jarson Everlong, Eversong Woods
(63083, 31582), (63083, 31583), (63083, 31832), (63083, 31584), -- Will Larsons, Darkshore
(63086, 31585), (63086, 31586), (63086, 31828), (63086, 31587), -- Matty, Orgrimmar
(63596, 31591), (63596, 31592), (63596, 31821), (63596, 31593), -- Audrey Burnhep, Stormwind City
(63626, 31588), (63626, 31589), (63626, 31827), (63626, 31590); -- Varzok, Orgrimmar

DELETE FROM `creature_questender` WHERE `id` IN (63014, 63061, 63067, 63070, 63073, 63075, 63077, 63080, 63083, 63086);
DELETE FROM `creature_questender` WHERE `id` = 63596 AND `quest` IN (31591, 31592, 31821, 31593);
DELETE FROM `creature_questender` WHERE `id` = 63626 AND `quest` IN (31588, 31589, 31827, 31590);
INSERT INTO `creature_questender` (`id`, `quest`)
SELECT `id`, `quest` FROM `creature_queststarter` WHERE `quest` IN
(31308, 31309, 31785, 31550, 31571, 31572, 31830, 31570, 31573, 31574, 31831, 31575, 31552, 31553, 31826, 31555,
 31576, 31577, 31823, 31578, 31548, 31549, 31822, 31551, 31556, 31568, 31825, 31569, 31579, 31580, 31824, 31581,
 31582, 31583, 31832, 31584, 31585, 31586, 31828, 31587, 31591, 31592, 31821, 31593, 31588, 31589, 31827, 31590);

-- Naleen was the only trainer without the quest giver flag
UPDATE `creature_template` SET `npcflag` = `npcflag` | 2 WHERE `entry` = 63067;

-- Old MacDonald: Julia Stevens gives this quest and Old MacDonald only ends it. He was listed as a giver as well.
DELETE FROM `creature_queststarter` WHERE `id` = 65648 AND `quest` = 31724;
