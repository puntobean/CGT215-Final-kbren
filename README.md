# CGT215-Final-kbren

Uses the SFML_VS2019 library taught by Prof K in class
-used to implement graphics
  *vector background
  *sprites for frog and lizard
-used to implement sound
  *background music
  *sound effects

Also uses vector, iostream, ctime, and cstdlib libraries for number randomization and vectors.
-number randomization used to randomize speeds of logs and cars, as well as randomize the log the lizard spawns on

Game is currently extremely difficult to win, but if log speed is lowered or log spawn increased it can be made easier.

Player will lose by falling into the river, running into the lizard, running into a car, or running out of time.

Player knows they have won when reaching the other end- mouse will lock and "You Win!".

Car and Log classes are very repetitive, meant to accomplish essentially the same thing but with different textures and locations.

List of mechanics as per initial proposal and their current implementation status:
1.Obstacles (cars) - implemented. They move along the road on the bottom and player will reset to start upon collision.
2. Logs - implemented. Move across the screen in the river section. The player must hop across them to cross the river. Falling in the river will reset the player.
3. Timer - implemented. Player has 60 seconds to reach the end, or they will be reset to the beginning.
4. Frog Home- implemented. When player reaches the other side of the river, their mouse locks, and a "You Win!" message is displayed.
5. Safe Zones- implemented. No obstacles will hit the player while at the very beginning, and midway through the level, just before the river.

Additional Feature: Moving Enemy
Implemented. The lizard randomly spawns on a log and will move back and forth across it for the duration of the level.

Extra:
Arcade background music plays, as well as a sound effect when the player presses a movement key.
