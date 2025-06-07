
/*
 * main_example3.c
 *
 *  Created on: 30 jan. 2025
 *      Author: eliott n
 */

#ifndef MAIN_EXAMPLE3_C_

#define MAIN_EXAMPLE3_C_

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
 * Main (example3).
 * Tests hitboxes
 */
int main() {
    printf("Hello\n");

    // Creating window
    sfRenderWindow *window = create_Window("V.1",1000,500);

    // Camera
    // Hitbox1
    Point* p1=init_point(200, 200);
    Hitbox* phitbox1=init_hitbox(p1, 100, 100);
    // Hitbox2
    Point* p2=init_point(100, 100);
    Hitbox* phitbox2=init_hitbox(p2, 70, 70);




    clock_t t1=clock();
    unsigned int i=0;
    while (i<=0 && sfRenderWindow_isOpen(window)){

        clock_t t2=clock();
        double dt=(double)(t2 - t1)/CLOCKS_PER_SEC;// Delta t

        sfEvent event;
        while(sfRenderWindow_pollEvent(window, &event)) {
            if(event.type == sfEvtClosed || event.key.code == sfKeyEscape) {
                sfRenderWindow_close(window);
            }
        }

        if ((double)1./dt<=64){

            // Clear the window
            sfRenderWindow_clear(window, sfBlack);

            // Renders the level to the window
            render_hitbox(phitbox1, (sfVector2f){phitbox1->point->x, phitbox1->point->y}, window, 1, 0);
            render_hitbox(phitbox2, (sfVector2f){phitbox2->point->x, phitbox2->point->y}, window, 1, 0);




            /*tests*/
            printf("COLLIDE_BOTTOM\n");
            printBinary(COLLIDE_BOTTOM);
            printf("\nCOLLIDE_BOTTOM\n");
            printBinaryUChar(COLLIDE_BOTTOM);


            float deltas[4];
            //uint8_t mask=find_collision3(phitbox1, phitbox2, deltas);
            //printf("\ndeltas: delta_y_top %f, delta_x_right %f, delta_y_bottom %f, delta_x_left %f\n", deltas[0], deltas[1], deltas[2], deltas[3]);

            uint8_t mask=find_collision(phitbox1, phitbox2, deltas);
            printf("\ndeltas: dy_top %f, dx_right %f, dy_bottom %f, dx_left %f\n", deltas[0], deltas[1], deltas[2], deltas[3]);
            resolve_collision_to_closer(phitbox2, deltas, mask, 1);




            int cond=((mask & COLLIDE_TOP)==COLLIDE_TOP);// || ((mask & COLLIDE_LEFT)==COLLIDE_LEFT);
            if (cond){

                // Render a point
                sfRectangleShape *box = sfRectangleShape_create();

                sfRectangleShape_setPosition(box, (sfVector2f){480, 40});// upper left corner
                sfRectangleShape_setSize(box, (sfVector2f){20, 20});
                sfRectangleShape_setFillColor(box, sfColor_fromRGB(255, 0, 0));

                sfRenderWindow_drawRectangleShape(window, box, NULL);

                sfRectangleShape_destroy(box);
            }

            int condb=((mask & COLLIDE_BOTTOM)==COLLIDE_BOTTOM);// || ((mask & COLLIDE_LEFT)==COLLIDE_LEFT);
            if (condb){

                // Render a point
                sfRectangleShape *boxb = sfRectangleShape_create();

                sfRectangleShape_setPosition(boxb, (sfVector2f){480, 60});// upper left corner
                sfRectangleShape_setSize(boxb, (sfVector2f){20, 20});
                sfRectangleShape_setFillColor(boxb, sfColor_fromRGB(255, 0, 255));

                sfRenderWindow_drawRectangleShape(window, boxb, NULL);

                sfRectangleShape_destroy(boxb);
            }

            int condl=((mask & COLLIDE_LEFT)==COLLIDE_LEFT);// || ((mask & COLLIDE_LEFT)==COLLIDE_LEFT);
            if (condl){

                // Render a point
                sfRectangleShape *boxl = sfRectangleShape_create();

                sfRectangleShape_setPosition(boxl, (sfVector2f){460, 50});// upper left corner
                sfRectangleShape_setSize(boxl, (sfVector2f){20, 20});
                sfRectangleShape_setFillColor(boxl, sfColor_fromRGB(0, 255, 0));

                sfRenderWindow_drawRectangleShape(window, boxl, NULL);

                sfRectangleShape_destroy(boxl);
            }

            int condr=((mask & COLLIDE_RIGHT)==COLLIDE_RIGHT);// || ((mask & COLLIDE_LEFT)==COLLIDE_LEFT);
            if (condr){

                // Render a point
                sfRectangleShape *boxr = sfRectangleShape_create();

                sfRectangleShape_setPosition(boxr, (sfVector2f){500, 50});// upper left corner
                sfRectangleShape_setSize(boxr, (sfVector2f){20, 20});
                sfRectangleShape_setFillColor(boxr, sfColor_fromRGB(255, 255, 0));

                sfRenderWindow_drawRectangleShape(window, boxr, NULL);

                sfRectangleShape_destroy(boxr);
            }
            /*tests*/





            // Actualise the window
            sfRenderWindow_display(window);

            // Friendly print
            //printf("FPS %lf / %lf\n", (double)1./dt, 24.);
            t1=t2;




            // Keyboard input management
            int mv_left=sfKeyboard_isKeyPressed(sfKeyLeft);// && ((mask & COLLIDE_LEFT) == COLLIDE_NONE);
            int mv_right=sfKeyboard_isKeyPressed(sfKeyRight);// && ((mask & COLLIDE_RIGHT) == COLLIDE_NONE);
            int mv_up=sfKeyboard_isKeyPressed(sfKeyUp);// && ((mask & COLLIDE_RIGHT) == COLLIDE_NONE);
            int mv_down=sfKeyboard_isKeyPressed(sfKeyDown);// && ((mask & COLLIDE_BOTTOM) == COLLIDE_BOTTOM);
            if (mv_left) {
                printf("go left\n");
                translate(phitbox2->point, -1, 0);
            }
            if (mv_right) {
                printf("go right\n");
                translate(phitbox2->point, 1, 0);
            }
            if (mv_up) {
                printf("go up\n");
                translate(phitbox2->point, 0, -1);
            }
            if (mv_down) {
                printf("go down\n");
                translate(phitbox2->point, 0, 1);
            }

        }
    }




    
    //print_map(plevel->pmap);
  
    //Free des pointeurs
    //free_camera(pcamera);
    free_hitbox(phitbox1);

    free_hitbox(phitbox2);


    destroy_Window(window);
    
    //main_loop(plevel, 0);

    return 0;
}


#endif /* MAIN_EXAMPLE3_C_ */
