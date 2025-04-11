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
    
    plevel->pwindow=create_Window("Level", 800, 500);
    if (plevel->pwindow==NULL) {
        return NULL;
    }
    
    plevel->fps = 24;
    plevel->pmap = load_map("./resources/levels/map1.txt", plevel->pwindow);
    if(plevel->pmap == NULL) {
        printf("new_level_default - map loading failed\n");
        free(plevel);
        return NULL;
    }

    plevel->pcharacters = (Character**)malloc(sizeof(Character*));
    if(plevel->pcharacters == NULL) {
        printf("new_level_default - ppcharacter loading failed\n");
        free(plevel->pmap);
        free(plevel);
        return NULL;
    }

    plevel->pcharacters[0] = (Character*)malloc(sizeof(Character));
    if(plevel->pcharacters[0] == NULL) {
        printf("new_level_default - character loading failed\n");
        free(plevel->pcharacters);
        free(plevel->pmap);
        free(plevel);
        return NULL;
    }

    plevel->nb_characters = 1;

    const char * path_bkgrd = "./resources/others/backg_level.jpg";
    plevel->filename_bkgrd = (char*)malloc(strlen(path_bkgrd)+1);
    if(plevel->filename_bkgrd == NULL) {
        printf("new_level_default - background loading failed\n");
        free(plevel->pcharacters[0]);
        free(plevel->pcharacters);
        free(plevel->pmap);
        free(plevel);
        return NULL;
    }
    strcpy(plevel->filename_bkgrd, path_bkgrd);

    return plevel;
}

/**
 * @brief
 * Create a new Level from a Map, and a list of characters
 */
Level* new_level(unsigned char fps, Map* pmap, Character** pcharacters,
    unsigned int nb_characters, char* filename_bkgrd) {
    Level * plevel = (Level*)malloc(sizeof(Level));
    if(plevel == NULL) {
        fprintf(stderr, "new_level - malloc failure\n");
        return NULL;
    }
    plevel->fps = fps;
    plevel->pmap = pmap;
    plevel->pcharacters = pcharacters;
    plevel->nb_characters = nb_characters;

    plevel->filename_bkgrd = (char*)malloc(strlen(filename_bkgrd) + 1);
    if (plevel->filename_bkgrd == NULL) {
        fprintf(stderr, "new_level - filename allocation failure\n");
        free(plevel);
        return NULL;
    }
    strcpy(plevel->filename_bkgrd, filename_bkgrd);

    return plevel;
}

/**
 * @brief
 * Free the memory allocated by the Level
 */
void free_level(Level * plevel) {
    if(plevel == NULL) return;
    if (plevel->filename_bkgrd != NULL) free(plevel->filename_bkgrd);

    if (plevel->pcharacters != NULL) {
        for (unsigned int i = 0; i < plevel->nb_characters; i++) {
            if (plevel->pcharacters[i] != NULL) {
                free_character(plevel->pcharacters[i]); // Libère chaque personnage
            }
        }
        free(plevel->pcharacters); // Puis libère le tableau de pointeurs
    }

    if(plevel->pmap != NULL) free(plevel->pmap);
    destroy_Window(plevel->pwindow);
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
    // Render the map
    render_map(plevel->pmap,plevel->pwindow);

    // All animations on characters are rendered
    for (int i=0 ; i<plevel->nb_characters ; i++){
        render_character(plevel->pcharacters[i],plevel->pwindow, (Point){0,0}); //(pour 0 error) CHANGER POSITION 
    }

}

/**
 * @brief
 * Computes one simple step.
 */
void iterate(Level* plevel, double dt) {
    for (int i=0 ; i<plevel->nb_characters ; i++){
        if(plevel->pcharacters[i] == NULL) continue;

        // Get the blocks neighbouring the character's position
        std::pair<Block*, int> pblocks
        Block* pblocks[]=getNeighbours(plevel->pmap, plevel->pcharacters[i]->phitbox);//TODO

        for (int j=0 ; j<10 ; j++){//TODO
            // Apply gravit acc on the character's speed if the character is in the air (nothing under him).
            if ((find_collision(plevel->pcharacters[i]->phit_box, pblocks[j]->h) & COLLIDE_BOTTOM) != 0) {
                translate(plevel->pcharacters[i]->pspeed, 0, G*dt);
            }else if ((find_collision(plevel->pcharacters[i]->phit_box, pblocks[j]->h) & COLLIDE_BOTTOM) == COLLIDE_BOTTOM// If hit the grounfd at Speed limit for Fall damage (TODO: move cst to character)
                    && distance(plevel->pcharacters[i]->pspeed, init_at_origin()) >= MAX_FALL_SPEED) {
                lose_life(plevel->pcharacters[i]);
            }
            // Lose a life if the character collides with a block he doesn't like.
            if ((find_collision(plevel->pcharacters[i]->phit_box, pblocks[j]->h)) != COLLIDE_NONE) {
                lose_life(plevel->pcharacters[i]);
            }

            // Manage top collision
            if(find_collision(plevel->pcharacters[i]->phit_box, pblocks[j]->h)) {
                plevel->pcharacters[i]->pspeed->y = 0;
                //plevel->pcharacters[i]->pspeed->y = -1*plevel->pcharacters[i]->pspeed->y;// Mirror speed
            }
        }

        // All characters are updated with time (move + animations updated)
        add_dt_character(plevel->pcharacters[i], dt);


        // Manage keyboard input (if no collision on the direction)
        if (sfKeyboard_isKeyPressed(sfKeyLeft) && (find_collision(plevel->pcharacters[i]->phit_box, pblocks[j]->h) & COLLIDE_LEFT) != COLLIDE_LEFT) {
            left_character(plevel->pcharacters[i], dt);
        }
        if (sfKeyboard_isKeyPressed(sfKeyRight)  && (find_collision(plevel->pcharacters[i]->phit_box, pblocks[j]->h) & COLLIDE_RIGHT) != COLLIDE_RIGHT) {
            right_character(plevel->pcharacters[i], dt);
        }


        // Recenter character on the blocks if through


    }
    //add_dt_map(plevel->pmap, dt);
}

/**
 * @brief
 * Run for the number of frames provided.
 * If @steps=0 infinite loop
 */
void main_loop(Level* plevel, unsigned int steps) {

    time_t t1=time(NULL);// First time point

    unsigned int i=0;
    while (i<=steps){
        time_t t2=time(NULL);// Second time point

        double dt=difftime(t2, t1);// Delta t

        if (dt>=1/plevel->fps){
			render_level(plevel);
            iterate(plevel, dt);//.

            printf("FPS %f\n", 1/dt);
            t1=t2;
            if (steps!=0){//If steps is not null
                i++;
            }
        }
    }
}
