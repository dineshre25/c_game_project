
/*
 * main_example4.c
 *
 *  Created on: 30 jan. 2025
 *      Author: eliott n
 */

#ifndef MAIN_EXAMPLE4_C_

#define MAIN_EXAMPLE4_C_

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
    sfRenderWindow *window = create_Window("V.1",1000,800);

    // Creating map
    Map* pmap = load_map(RandomMapPaths[10]);
    // Creating character
    Character* pcharacter = new_character_default();
    pcharacter->pcoords->x=2;
    pcharacter->pcoords->y=2;
    //Creating camera
    Camera* pcamera = new_camera_default(window);
    pcamera->scale = 1000 / 50.0;
    pcamera->pview_center->x = 0;
    pcamera->pview_center->y = 0;
    while(sfRenderWindow_isOpen(window)) {
        sfEvent event;
        while(sfRenderWindow_pollEvent(window, &event)) {
            if(event.type == sfEvtClosed || event.key.code == sfKeyEscape) {
                sfRenderWindow_close(window);
            }
            static sfVector2f last_size={0,0};
            sfVector2u ref = sfRenderWindow_getSize(window);

            if(last_size.x != ref.x || last_size.y != ref.y || 1) {
                last_size.x = ref.x;
                last_size.y = ref.y;
                //pcamera->scale = last_size.x / 20.0;
                printf("x : %f y: %f scale: %f\n", last_size.x, last_size.y, pcamera->scale);

            }
            //pcamera->pview_center->x = ;
            //pcamera->pview_center->y = 5;
            sfRenderWindow_clear(window, sfBlack);
            printf("pmap NULL ? %d\n", pmap==NULL);
            render_map_camera(pcamera, pmap);
            render_character_camera(pcamera, pcharacter);
            //render_character(pcharacter, (sfVector2f){0, 0}, window, 1);
            sfRenderWindow_display(window);


            // Logic


        }
        //i++;
    }


    //main_loop(plevel, 0);
    
    //print_map(plevel->pmap);
  
    //Free des pointeurs
    free_map(pmap);
    //free_map(pmap);
    destroy_Window(window);
    
    //main_loop(plevel, 0);

    return 0;
}


#endif /* MAIN_EXAMPLE4_C_ */
