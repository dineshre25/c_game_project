/*
 * Level.c
 */



#include "Level.h"

// Constructors / Destructors

/**
 * @brief
 * Returns a new level
 */
Level* new_level_default(sfRenderWindow* pwindow) {
    Level * plevel = (Level*)malloc(sizeof(Level));
    if(plevel == NULL) {
        fprintf(stderr, "new_level_defaut - malloc failure\n");
        return NULL;
    }
    
    plevel->pwindow=pwindow;
    plevel->fps = 24;
    plevel->pmap = load_map(MapPaths[0], plevel->pwindow);

    plevel->pcharacters = (Character**)malloc(sizeof(Character*));

    plevel->pcharacters[0] =new_character(PEASANT, (Point){500,525});

    plevel->nb_characters = 1;

    plevel->pview_center=init_at_origin();

    if(plevel->pmap == NULL || plevel->pcharacters == NULL || plevel->pcharacters[0] == NULL) {
        printf("new_level_default - character loading failed\n");
        free(plevel->pcharacters[0]);
        free(plevel->pcharacters);
        free(plevel->pmap);
        free(plevel);
        return NULL;
    }

    return plevel;
}

/**
 * @brief
 * Create a new Level from a Map, and a list of characters
 */
Level* new_level(sfRenderWindow* pwindow, unsigned char fps, Map* pmap, Character** pcharacters,
    unsigned int nb_characters/*, char* filename_bkgrd*/) {
    Level * plevel = (Level*)malloc(sizeof(Level));
    if(plevel == NULL) {
        fprintf(stderr, "new_level - malloc failure\n");
        return NULL;
    }
    plevel->fps = fps;
    plevel->pmap = pmap;
    plevel->pcharacters = pcharacters;
    plevel->nb_characters = nb_characters;
    plevel->pview_center=init_at_origin();

    return plevel;
}

/**
 * @brief
 * Free the memory allocated by the Level
 */
void free_level(Level * plevel) {
    if(plevel == NULL) return;
    //if (plevel->filename_bkgrd != NULL) free(plevel->filename_bkgrd);

    if (plevel->pcharacters != NULL) {
        for (unsigned int i = 0 ; i < plevel->nb_characters ; i++) {
            if (plevel->pcharacters[i] != NULL) {
                free_character(plevel->pcharacters[i]); // Libère chaque personnage
            }
        }
        free(plevel->pcharacters); // Puis libère le tableau de pointeurs
    }

    if(plevel->pmap != NULL) free(plevel->pmap);
    //destroy_Window(plevel->pwindow);
    free(plevel);
}





// Getters/Setters
/**
 * @brief
 * Returns the actual fps at wich the level is rendered.
 */
unsigned char get_fps(Level* plevel) {
	return plevel->fps;
}

/**
 * @brief
 * Sets the fps at wich the level is rendered.
 */
void set_fps(Level* plevel, unsigned char fps) {
	plevel->fps=fps;
}

/**
 * @brief
 * Returns the window.
 */
sfRenderWindow* get_window_level(Level* plevel) {
	return plevel->pwindow;
}

/**
 * @brief
 * Sets the window
 */
void set_window_level(Level* plevel, sfRenderWindow* pwindow) {
	plevel->pwindow=pwindow;
}




// Methods

/**
 * @brief Check if a character had a collision on the left
 * @param plevel
 * @param character
 * @return 0 if collision, -1 either
 */
/*int collision_character(Level * plevel, Character * character) {
    for(int i = 0; i < plevel->pmap->nb_blocks; i++) {
        if(collision_left(character->phit_box, plevel->pmap->blocks[i].h)) {
            return 0;
        }else{}
    }
    return -1;
}*/

/**
 * @brief Check if a character had a collision on the left
 * @param plevel
 * @param character
 * @return 0 if collision, -1 either
 */
/*int collision_character_left(Level * plevel, Character * character) {
    for(int i = 0; i < plevel->pmap->nb_sprites; i++) {
        if(collision_left(character->phit_box, plevel->pmap->blocks[i].h)) {
            return 0;
        }
    }
    return -1;
}*/

/**
 * @brief Check if a character had a collision on the top
 * @param plevel
 * @param character
 * @return 0 if collision, -1 either
 */
/*int collision_character_top(Level * plevel, Character * character) {
    for(int i = 0; i < plevel->pmap->nb_sprites; i++) {
        if(collision_top(character->phit_box, plevel->pmap->blocks[i].h)) {
            return 0;
        }
    }
    return -1;
}*/

/**
 * @brief Check if a character had a collision on the right
 * @param plevel
 * @param character
 * @return 0 if collision, -1 either
 */
/*int collision_character_right(Level * plevel, Character * character) {
    for(int i = 0; i < plevel->pmap->nb_sprites; i++) {
        if(collision_right(character->phit_box, plevel->pmap->blocks[i].h)) {
            return 0;
        }
    }
    return -1;
}*/

/**
 * @brief Check if a character had a collision on the bottom
 * @param plevel
 * @param character
 * @return 0 if collision, -1 either
 */
/*int collision_character_bottom(Level * plevel, Character * character) {
    for(int i = 0; i < plevel->pmap->nb_blocks; i++) {
        if(collision_bottom(character->phit_box, plevel->pmap->blocks[i].h)) {
            return 0;
        }
    }
    return -1;
}*/



/**
 * @brief
 * Renders the map and characters of the level.
 */
void render_level(Level* plevel) {
    // Clear the window
    sfRenderWindow_clear(plevel->pwindow, sfWhite);

    // Render the map
    render_map(plevel->pmap,plevel->pwindow);

    // All animations on characters are rendered
    for (int i=0 ; i<plevel->nb_characters ; i++){
        if (plevel->pcharacters[i]!=NULL && plevel->pcharacters[i]->pcoords!=NULL){
            render_character(plevel->pcharacters[i], plevel->pwindow, *plevel->pcharacters[i]->pcoords); // Not sure about the pos
        }
    }


    sfRenderWindow_display(plevel->pwindow);
}

/**
 * @brief
 * Computes one simple step.
 */
void iterate(Level* plevel, double dt) {
    for (int i=0 ; i<plevel->nb_characters ; i++){
        if(plevel->pcharacters[i] != NULL) {
            // All characters are updated
            add_dt_character(plevel->pcharacters[i], dt);

            //Collisions
            // Get the blocks neighbouring the character's position
            int index = 0;
            Block** pblocks = get_neighbours(plevel->pmap, plevel->pcharacters[i]->phit_box, &index);
            uint8_t mask;// Contains all the collisions with the neighbouring blocks
            for (int j=0 ; j<index ; j++){//TODO
                mask|=find_collision(plevel->pcharacters[i]->phit_box, pblocks[j]->h);
            }

            printf("\n######mask:\n");
            printBinaryChar(mask);
            printf("\n");

            // Apply gravit acc on the character's speed if the character is in the air (nothing under him).
            if ((mask & COLLIDE_BOTTOM) != 0) {
                printf("translate gravit\n");
                translate(plevel->pcharacters[i]->pspeed, 0, G);
            }else if ((mask & COLLIDE_BOTTOM) == COLLIDE_BOTTOM// If hit the grounfd at more than the speed limit for Fall damage (TODO: move cst to character)
                    && distance(plevel->pcharacters[i]->pspeed, init_at_origin()) >= MAX_FALL_SPEED) {
                printf("losing a life\n");
                lose_life(plevel->pcharacters[i]);
            }

            // Manage top collision
            if((mask & COLLIDE_TOP) == COLLIDE_TOP) {
                printf("collides with roof\n");
                plevel->pcharacters[i]->pspeed->y = 0;
                //plevel->pcharacters[i]->pspeed->y = -1*plevel->pcharacters[i]->pspeed->y;// Mirror speed
            }


            // Manage keyboard input


            int mv_left=sfKeyboard_isKeyPressed(sfKeyLeft); //&& ((mask & COLLIDE_LEFT) == COLLIDE_NONE);
            int mv_right=sfKeyboard_isKeyPressed(sfKeyRight); //&& ((mask & COLLIDE_RIGHT) == COLLIDE_NONE);
            printf("press left %d\n", sfKeyboard_isKeyPressed(sfKeyLeft));
            printf("press right %d\n", sfKeyboard_isKeyPressed(sfKeyRight));
            printf("mv_left %d\n", mv_left);
            printf("mv_right %d\n", mv_right);

            if (mv_left!=0) {
                printf("go left\n");
                left_character(plevel->pcharacters[i], dt);
            }
            if (mv_right!=0) {
                printf("go right\n");
                right_character(plevel->pcharacters[i], dt);
            }
            if (mv_right==0 && mv_left==0){// Reset the speed to 0
                printf("speed to 0\n");
                Point speed={0.0, get_y(plevel->pcharacters[i]->pspeed)};
                set_speed(plevel->pcharacters[i], speed);
            }
        }
    }
    //add_dt_map(plevel->pmap, dt);
}

/**
 * @brief
 * Run for the number of frames provided.
 * If @steps=0 infinite loop
 */
int main_loop(Level* plevel, unsigned int steps) {
    Button *btnPause = initButton("./resources/others/btn.png", (sfVector2f){265,163}, 207,90, (sfVector2f){0.5,0.5}, (sfVector2f){0,0});
    
    //time_t t1=time(NULL);// First time point
    clock_t t1=clock();
    unsigned int i=0;
    while (i<=steps){
        //time_t t2=time(NULL);// Second time point
        clock_t t2=clock();
        //double dt=difftime(t2, t1);// Delta t
        double dt=(double)(t2 - t1)/CLOCKS_PER_SEC;// Delta t
<<<<<<< HEAD
        
        //valeur pour affichage après "play" lors de la pause"
        int valgame = 0;  
        while (sfRenderWindow_isOpen(plevel->pwindow)) {
          sfEvent event;
          
          if(valgame==0){
            render_level(plevel);
            sfRenderWindow_drawSprite(plevel->pwindow, btnPause->spt, NULL);
            sfRenderWindow_display(plevel->pwindow);
            iterate(plevel, dt);
          }
          valgame=1; //pour ne pas réafficher la map tout le temps
          
          if ((double)1./dt<=(double)plevel->fps){ //condition ne fonctionne jamais
          
              printf("FPS %lf / %lf\n", (double)1./dt, (double)plevel->fps); //remplit trop le terminal
              printf("dt %lf\n", dt); //remplit trop le terminal
              t1=t2;
              if (steps!=0){//If steps is not null (if steps=0 infinite loop)
                  i++;
              }
          }
          while (sfRenderWindow_pollEvent(plevel->pwindow, &event)) {
      
            if (event.type == sfEvtClosed || event.key.code==sfKeyEscape) {
             sfRenderWindow_close(plevel->pwindow);
             return STATE_EXIT;
=======

        if ((double)1./dt<=(double)plevel->fps){
            // Renders the level to the window
            render_level(plevel);
            // Iterate (physics, game logic, ...)
            iterate(plevel, dt);//.

            printf("FPS %lf / %lf\n", (double)1./dt, (double)plevel->fps);
            //printf("dt %lf\n", dt);
            t1=t2;
            if (steps!=0){//If steps is not null (if steps=0 infinite loop)
                i++;
>>>>>>> 5f84157 (added printBianary to print masks - for example - in binary)
            }
            if(event.mouseButton.button==sfMouseLeft){
              if (inHitbox_Sprite(btnPause->spt, (sfVector2f){event.mouseButton.x, event.mouseButton.y})) {
                int state = menuPause_loop(plevel->pwindow);  // returns STATE_MENU, STATE_EXIT, etc.
                if(state == STATE_EXIT){
                  destroy_Button(btnPause);
                  return STATE_EXIT;
                }
                if(state == STATE_MENU){ 
                  destroy_Button(btnPause);
                  return STATE_MENU;
                }
                if(state == STATE_GAME){ 
                  valgame=0; //pour réafficher la map sans le cadre de pause
                }
              }
            }
            if(event.type==sfEvtKeyPressed && event.key.code==sfKeyUp){
              jump_character(plevel->pcharacters[0]);
              valgame=0;
            }
            if(event.key.code==sfKeyDown){
              
            }
            if(event.key.code==sfKeyLeft){
              left_character(plevel->pcharacters[0],2.0);
              valgame=0;
            }
            if(event.key.code==sfKeyRight){
              right_character(plevel->pcharacters[0],2.0);
               valgame=0;
            }
          }
        }
    }
    destroy_Button(btnPause);
    return STATE_EXIT;
}
