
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
#include "Game_info.h"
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
    
    

    // Creating map
    Character* pcharacter = new_character_default();
    Map* pmap = load_map(RandomMapPaths[10]);
    pcharacter->phit_box->point->x = (pmap->start->p->x);
    pcharacter->phit_box->point->y = pmap->start->p->y;
    pmap = map_infinite(pmap, pcharacter->phit_box);
    
    

    

    //map_infinite(pmap, pcharacter->phit_box);



    // Creating character
    sfRenderWindow *window = create_Window("V.1",1000,800);

    pcharacter->pcoords->x=2;
    pcharacter->pcoords->y=2;
    pcharacter->max_speed=1;

    
    //Creating camera
    Camera* pcamera = new_camera_default(window);
    pcamera->fps = 30;
    pcamera->scale = 30;
    pcamera->pview_center->x = 0;
    pcamera->pview_center->y = 0;



    clock_t t1=clock();// First time point
    unsigned int i=0;

    while (sfRenderWindow_isOpen(window)){
        sfEvent event;
        while(sfRenderWindow_pollEvent(window, &event)) {
            if(event.type == sfEvtClosed || event.key.code == sfKeyEscape) {
                sfRenderWindow_close(window);
            }

            clock_t t2=clock();
            double dt=(double)(t2 - t1)/CLOCKS_PER_SEC;// Delta t

        
            
        

            if ((1.0/dt)<=((double)pcamera->fps)){


                static sfVector2f last_size={0,0};
                sfVector2u ref = sfRenderWindow_getSize(window);

                if(last_size.x != ref.x || last_size.y != ref.y || 1) {
                    last_size.x = ref.x;
                    last_size.y = ref.y;
                    //pcamera->scale = last_size.x / 20.0;
                    printf("x : %f y: %f scale: %f\n", last_size.x, last_size.y, pcamera->scale);
                }

                




                // Logic


                printf("dt %f\n", dt);


                // All characters are updated
                add_dt_character(pcharacter, dt);



                // Keyboard input management
                int mv_left=sfKeyboard_isKeyPressed(sfKeyLeft);
                int mv_right=sfKeyboard_isKeyPressed(sfKeyRight);
                int jump=sfKeyboard_isKeyPressed(sfKeyUp);
                int down=sfKeyboard_isKeyPressed(sfKeyDown);

                if (mv_left!=0) {
                    printf("go left\n");
                    pcharacter->pcoords->x-=0.1;
                }
                if (mv_right!=0) {
                    printf("go right\n");
                    pcharacter->pcoords->x+=0.1;
                }
                if (mv_right==0 && mv_left==0){// Reset the x speed to 0 if no keyboard input
                    printf("speedx to 0\n");
                    Point speed={0.0, pcharacter->pspeed->y};
                    set_speed(pcharacter, speed);
                    set_id_active(pcharacter->panimation_group, 0);// TODO 0
                }
                if (jump!=0) {
                    printf("jump!\n");
                    pcharacter->pcoords->y-=0.1;
                }
                if (down!=0) {
                    printf("jump!\n");
                    pcharacter->pcoords->y+=0.1;
                }





                // Update the camera
                Point p;
                p.x=pcharacter->pcoords->x+(pcharacter->phit_box->width/2);
                p.y=pcharacter->pcoords->y+(pcharacter->phit_box->height/2);
                
                pmap=map_infinite(pmap, pcharacter->phit_box);
                update_camera(pcamera, p);

                // Clear the window
                sfRenderWindow_clear(window, sfBlack);

                render_map_camera(pcamera, pmap);
                render_character_camera(pcamera, pcharacter);
                
                //render_character(pcharacter, (sfVector2f){0, 0}, window, 1);
                sfRenderWindow_display(window);
                //map_infinite(pmap, pcharacter->phit_box);


            }

        }

    }


    //Free des pointeurs
    free_map(pmap);
    //free_map(pmap);
    destroy_Window(window);
    
    //main_loop(plevel, 0);

    return 0;
}


#endif /* MAIN_EXAMPLE4_C_ */
