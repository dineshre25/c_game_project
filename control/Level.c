/*
 * Level.c
 */



#include "Level.h"

// Constructors / Destructors

/**
 * @brief
 * Returns a new level
 */
Level* new_level_default() {
    Level * plevel = (Level*)malloc(sizeof(Level));
    if(plevel == NULL) {
        fprintf(stderr, "new_level_defaut - malloc failure\n");
        return NULL;
    }
    
    plevel->pwindow=create_Window("Level", 1800, 700);
    plevel->fps = 10;

    plevel->pmap = load_map("../resources/levels/map1.txt");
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

    const char * path_bkgrd = "../resources/others/back_level_default.jpg";
    plevel->filename_bkgrd = (char*)malloc(sizeof(char));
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
 * @brief
 * Renders the map and cjaracters of the level.
 */
void render_level(Level* plevel) {
    // Render the map
    render_map(plevel->pmap);

    // All animations on characters are rendered
    for (int i=0 ; i<plevel->nb_characters ; i++){
        render_character(plevel->pcharacters[i]);
    }

}

/**
 * @brief
 * Computes one simple step.
 */
void iterate(Level* plevel, double dt) {
    // All animations on characters are updated
    for (int i=0 ; i<plevel->nb_characters ; i++){
        if(plevel->pcharacters[i] == NULL) continue;
        add_dt_character(plevel->pcharacters[i], dt);

        // Apply gravit acc on the character if the character is in the air.
        collision_character(plevel->pcharacters[i], plevel);
        if (plevel->pcharacters[i]->pcollision->bottom == 1) {
            translate(plevel->pcharacters[i]->pspeed, 0, G);
        }else if (plevel->pcharacters[i]->pcollision->bottom == 1)// Fall damage (TODO: move cst to character)
				&& get_distance(pcharacters[i]->pspeed, init_at_origin() >= 10)) {
			lose_life(plevel->pcharacters[i]);
		}

        // Manage keyboard input
        if (sfKeyboard_isKeyPressed(sfKeyLeft) && plevel->pcharacters[i]->pcollision->left == 0) {
            plevel->pcharacters[i]->pspeed->x -= SPEED;
        }
        if (sfKeyboard_isKeyPressed(sfKeyRight) && plevel->pcharacters[i]->pcollision->right == 1) {
            plevel->pcharacters[i]->pspeed->x += SPEED;
        }
        // Manage top collision
        if(plevel->pcharacters[i]->pcollision->top == 1) {
            plevel->pcharacters[i]->pspeed->y = 0;
            //plevel->pcharacters[i]->pspeed->y = -1*plevel->pcharacters[i]->pspeed->y;// Mirror speed
        }
    }
    add_dt_map(plevel->pmap, dt);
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
