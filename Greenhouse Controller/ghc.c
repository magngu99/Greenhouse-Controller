/**
 * @file ghc.c
 * @brief Defines the entry point for the console application.
 * @version ceng153, Serial: 418a7a2a
 * @author Maggie Nguyen
 * @since 2025-04-10
 */

#include "ghcontrol.h"

/**
 * @brief Initializes the system and enters an infinite loop to handle sensor readings and controls.
 *
 * @return void
 */
int main(void)
{
		time_t now;
		int logged;
		readings_s creadings = {0};
		controls_s ctrl = {0};
		setpoints_s sets = {0};

		setpoints_s mySetpoints = GhSetTargets();

		GhDisplayHeader("Maggie Nguyen");	
		
		struct GhData ghDataInstance;
		
		struct fb_t *fb;
		fb = ShInit(fb);

		if (fb == NULL) {
			fprintf(stderr, "Error: Failed to initialize framebuffer.\n");
			return EXIT_FAILURE;
		}

		while (1) {
			now = time(NULL);
			alarmlimit_s alimits = {0};
			alarm_s warn[NALARMS] = {0};
			creadings = GhGetReadings();
			
			ghDataInstance.rtime = creadings.rtime;    
			ghDataInstance.temperature = creadings.temperature; 
			ghDataInstance.humidity = creadings.humidity;       
			ghDataInstance.pressure = creadings.pressure;  
			
			logged = GhLogData("ghdata.txt", ghDataInstance);
				if (!logged) {
					printf("Error: Failed to log data to file.\n");
				}
			
			ctrl = GhSetControls(mySetpoints,creadings);
			alimits = GhSetAlarmLimits();
			GhSetAlarms(warn, alimits, creadings);
			GhDisplayAll(creadings, mySetpoints, fb);
			GhDisplayReadings(creadings);
			GhDisplayTargets(mySetpoints);
			GhDisplayControls(ctrl);
			GhDisplayAlarms(warn);
			

			printf("\n");
			
			GhDelay(GHUPDATE);
		}
		

return EXIT_SUCCESS;
}


