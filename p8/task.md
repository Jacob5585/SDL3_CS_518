Write a C/C++ SDL3 program built on top of the state framework we developed in class.  

The main menu opens first with options to "Skate", "About", or "Quit"

ESC from here also quits

When skating, a randomly located player can use arrow keys to try to skate the ice to a randomly located target, while avoiding a randomly located hole in the ice

"Finish" by hitting the hole or the target to lose or win, respectively

the ice should "gleam" in random locations periodically, and the target should be animated (eg, hopping star)

ice is slippery if you adjust the player's X and Y velocities when arrows are pressed, and velocities slow down through friction each frame

ESC here should ask if you mean to quit with a "Y/N" prompt

ice and target should still gleam and animate in background

ESC or N here returns you to your skating where it left off

Y goes to menu

The "Finish" state should identify whether you won or lost

Any key from here returns to the menu

About should identify your name

ESC returns to menu
