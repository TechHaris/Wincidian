# Wincidian

My attempt to impliment JSON Canvas and other various functionalities from 
Obsidian via the Windows API. This initially arose due to my love for Obsidian 
and my distain for electron. If I have the time and the skill, I may port this 
application to other GUI frameworks, however the likelyhood of this occuring is 
slim. 

Currently, the codebase is undergoing a great overhaul. Any code that was used 
to parse the JSON Canvas file (most of it) is currently being spun off into a 
seperate library. This is because there is a lack of a good JSON Canvas library 
that is written in C. 

The code that parses the canvas file into structs can now be found in a new 
library called [Canvas in C](https://github.com/07AyubHaris/Wincidian). 
