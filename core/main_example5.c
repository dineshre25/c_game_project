
/*
 * main_example5.c
 *
 *  Created on: 30 jan. 2025
 *      Author: eliott n
 */

#ifndef MAIN_EXAMPLE5_C_

#define MAIN_EXAMPLE5_C_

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
 * Main (example5).
 * Tests animation groups
 */
int main() {
    printf("Hello\n");

    // Creating window
    sfRenderWindow *window = create_Window("V.1",1000,500);


    // Camera
    Camera* pcamera=new_camera_default(window);
    pcamera->fhitbox_visible=1;// 1 for testing
    pcamera->fgrids_visible=1;
    pcamera->debug=1;
    // Hitbox1
    Character* pch1=new_character_default();
    pch1->pcoords->x=3;
    pch1->pcoords->y=3;

    //toConsole(get_active(pch1->panimation_group));




    render_character_camera(pcamera, pch1);

    pch1->panimation_group->dir=-1;

    render_character_camera(pcamera, pch1);




    sfRenderWindow_display(window);


    sfSleep(sfMilliseconds(10000));

  
    //Free des pointeurs
    free_camera(pcamera);
    free_character(pch1);


    destroy_Window(window);
    

    return 0;
}


#endif /* MAIN_EXAMPLE3_C_ */
