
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
    //iterate(plevel, 1);




    clock_t t1=clock();
    unsigned int i=0;
    while (i<=0 && sfRenderWindow_isOpen(plevel->pwindow)){

        clock_t t2=clock();
        double dt=(double)(t2 - t1)/CLOCKS_PER_SEC;// Delta t

        sfEvent event;

        if ((double)1./dt<=(double)plevel->pcamera->fps){

            // Clear the window
            sfRenderWindow_clear(plevel->pwindow, sfBlack);

            // Renders the level to the window
            render_level(plevel);
            // Iterate (physics, game logic, ...)
            iterate(plevel, dt);

            // Actualise the window
            sfRenderWindow_display(plevel->pwindow);

            // Friendly print
            printf("FPS %lf / %lf\n", (double)1./dt, (double)plevel->pcamera->fps);
            t1=t2;
        }
    }




    
    //print_map(plevel->pmap);
  
    //Free des pointeurs
    //free_camera(pcamera);
    free_level(plevel);


    destroy_Window(window);
    
    //main_loop(plevel, 0);

    return 0;
}


#endif /* MAIN_EXAMPLE2_C_ */
