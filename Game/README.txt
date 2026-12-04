Build in debug or release using SFML 2.6.2. 
Controls:
 - WASD movement
 - Left Click shoot
don't die.

Note:
-	Set Game as startup project.

- 	SFML is routed to solution directory, if using elsewhere, it will have to be rerouted. 

- 	Measurements for the game were taken at 60fps (FPSCounter values) where common.h -> FRAME_RATE was 120. I had some issues with SFML 	running at half of whatever value was passed in. (i.e. FRAME_RATE 60 yielded ~30fps)
	This is a common issue I found online, but has since corrected itself after making some optimisations for the technical report. (perhaps 	that was the issue)
	I have kept the FRAME_RATE at 120 for a closer representation of the data I collected using the profiler, but it was intended to be run 	capped at 60fps. 
	Please keep this in mind, since it is possible that the frame rate could be inaccurate when running it on another machine.

- 	Both release and debug builds work but Assets, Log and Score folder are required. Release will create the Score and Log folder, but the 	font and icon in Assets are required to load the program. If any issues arise regarding this, please drag the previouslt folders into 	wherever you are building the game if they aren't present. (Debug should include them by default when building in VS)