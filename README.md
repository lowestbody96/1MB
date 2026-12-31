1 Mercenary's Bushido, a small RPG written in C
<img width="1000" height="450" alt="image" src="https://github.com/user-attachments/assets/1a5498ef-737b-455e-9172-0613e2c36d60" />

How to run it
=
Install all the files from this repository, then open the terminal in this folder and run
"gcc main.c -o rpg -lx11 -lasound"
then 
"./rpg"

A window with the game running will open in your computer
The game was developed and tested on Arch Linux using X11.

About the Game
=
This game was created for Hack Club’s "Make it Count" project. The premise was that I would be given access to an AI with a "tutor" function, designed to assist me in developing the project by answering my questions and tracking both my progress and the improvement of my programming skills in the areas required by the project.

I used the Agent skill from Jane Street "socratic-tutor" (https://github.com/janestreet/agent_skills)

During development, the AI also provided some code examples, graphical assets and an auxiliary level editor. I later replaced the editor-generated room layouts with procedural decoration functions that I implemented myself.

Controls
=
To play, you need a keyboard, which will receive the following input:
During the opening screen:
 - Esc to close the program

 - H to the instructions menu
  \ Esc To return

 - Enter to start open the introduction
 \ Enter to start the game
  \ W A S D for movement in four directions 
   - E key to switch weapons when you are on top of one of them
   - Space bar to use your weapon
   - Once you die, or win, the game, press the R key to return to room 0 and reset the enemies and items

Optimization
=
My main objective was to develop a complete RPG without exceeding 1 MB of storage.
The game uses:

-Bitmap sprites and fonts.
-A monochromatic color palette.
-Tile-based maps.
-Direct framebuffer manipulation.
-Procedural room decoration.
-Reusable rendering functions.

The project contains ten rooms, eighteen entities, four weapons and gameplay progression.

The measured size of the entire project was approximately 133 KB, considerably below the original 1 MB limit.

The Process
=
One of the project requirements was to document our process on a daily basis. I began the work on December 22, 2026, the final deadline for submission is today, the 31st,the date on which I am writing this account. My daily records 
follow:

Day 1
<img width="631" height="466" alt="image" src="https://github.com/user-attachments/assets/6fc4adbd-1a41-44e7-ac81-fab0dd1cd094" />

Day 2
<img width="644" height="582" alt="image" src="https://github.com/user-attachments/assets/94118c21-5a58-4ea9-9e01-593cc1e6988a" />

Day 3
<img width="805" height="423" alt="image" src="https://github.com/user-attachments/assets/9076c066-2706-4ede-a580-ac4aafa3b25b" />

Day 4
<img width="816" height="427" alt="image" src="https://github.com/user-attachments/assets/6b5b33de-ea85-440b-b620-ed5821b7d110" />

Day 5
<img width="819" height="434" alt="image" src="https://github.com/user-attachments/assets/7082f5e4-7fb1-48c5-9736-bc52339a77dd" />

Day 6
<img width="731" height="79" alt="image" src="https://github.com/user-attachments/assets/74439ec7-920b-41dd-88d5-c56f7961cddc" />

Day 7
<img width="884" height="548" alt="image" src="https://github.com/user-attachments/assets/3f5619bc-e4e6-435a-8c78-051955099614" />

Day 8
<img width="739" height="186" alt="image" src="https://github.com/user-attachments/assets/9a505a2c-1c54-4460-98a1-b3e9fd12f5ff" />

Day 9
<img width="655" height="125" alt="image" src="https://github.com/user-attachments/assets/f52d7903-afb8-4065-85b5-30ad5eb3ae73" />

Today, the day I am publishing this, is the 10th, the end of development and learning about programing a GUI and optimization in C.

=

The opening screen:
<img width="517" height="537" alt="image" src="https://github.com/user-attachments/assets/e76fa37e-ffcd-4baa-a466-668d1e71002e" />
Instruction screen:
<img width="515" height="538" alt="image" src="https://github.com/user-attachments/assets/af528e17-63c0-4f26-99bb-86b3920c7ebe" />
Introduction screen: (Cool reference uh?)
<img width="514" height="537" alt="image" src="https://github.com/user-attachments/assets/d383967e-21ee-429f-aae3-9738ee3fa2ac" />

Screenshots taken during gameplay:
=

<img width="260" height="215" alt="image" src="https://github.com/user-attachments/assets/0df897c2-03c6-48ed-9988-19d1c013d85c" />
<img width="260" height="215" alt="image" src="https://github.com/user-attachments/assets/a20d5ccd-b335-4805-ad46-31973ceeff0b" />
<img width="260" height="215" alt="image" src="https://github.com/user-attachments/assets/6fc04937-aedb-4d44-9617-693d7e30cee9" />
<img width="260" height="215" alt="image" src="https://github.com/user-attachments/assets/98eff6f3-5bd6-488c-b6d1-80a00b82bc5d" />
<img width="260" height="215" alt="image" src="https://github.com/user-attachments/assets/d40fbe78-ac98-4e3f-8bc1-d0c23a1a4a8d" />
<img width="260" height="215" alt="image" src="https://github.com/user-attachments/assets/d0180f9c-9325-4af4-a985-c01f78622e84" />


