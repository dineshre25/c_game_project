
/*
 * main_example2.c
 *
 *  Created on: 30 jan. 2025
 *      Author: eliott n
 */

#ifndef MAIN_EXAMPLE2_C_

#define MAIN_EXAMPLE2_C_

#include <stdio.h>
#include <stdlib.h>
#include <SFML/Graphics.h>
#include <SFML/System.h>

#include "Point.h"
#include "Hitbox.h"
#include "Map.h"
#include "../view/display.h"
#include "../view/menu.h"
#include "../control/Level.h"


/**
 * Main (example).
 */
int main() {
    printf("Hello\n");

    // Creating window
    sfRenderWindow *window = create_Window("V.1",1000,500);

    // Camera
    //Camera* pcamera=new_camera_default(window);
    // Level
    Level* plevel=new_level_default(window);

    //main_loop(plevel, 0);

    
    //print_map(plevel->pmap);
  
    //Free des pointeurs
    //free_camera(pcamera);
    free_level(plevel);


    destroy_Window(window);
    
    //main_loop(plevel, 0);

    return 0;
}


#endif /* MAIN_EXAMPLE_C2_ */
