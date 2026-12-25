-- Rotten Little Helper (1349) and Dread Hatchling (1386) have the power breed (4)
DELETE FROM `battle_pet_breed` WHERE `species` IN (1349, 1386);
INSERT INTO `battle_pet_breed` (`species`, `breed`) VALUES
(1349, 4),
(1386, 4);
