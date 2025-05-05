
/*
 * main_example.c
 *
 *  Created on: 30 jan. 2025
 *      Author: eliott n
 */

#ifndef MAIN_EXAMPLE_C_

#define MAIN_EXAMPLE_C_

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

    sfRenderWindow *window = create_Window("V.1",1000,600);

    //Map* pmap=init_map()
    Level* plevel=new_level_default(window);

    //main_loop(plevel, 0);
    
    //print_map(plevel->pmap);
  
    //Free des pointeurs
    free_level(plevel);
    //free_map(pmap);
    destroy_Window(window);
    
    //main_loop(plevel, 0);

    return 0;
}


#endif /* MAIN_EXAMPLE_C_ */
