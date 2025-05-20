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
    // Window
    plevel->pwindow=pwindow;
    // Map
    plevel->pmap = load_map(MapPaths[0]);
    // Characters
    plevel->pcharacters = (Character**)malloc(sizeof(Character*));
    plevel->pcharacters[0] = new_character(PEASANT, (Point){8,7});
    plevel->nb_characters = 1;
    // Camera
    plevel->pcamera = new_camera_default(plevel->pwindow);
    plevel->pcamera->scale=50;
    plevel->pcamera->pview_center->x=0;
    plevel->pcamera->pview_center->y=5;

    if(plevel->pmap == NULL || plevel->pcharacters == NULL || plevel->pcharacters[0] == NULL || plevel->pcamera == NULL) {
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
/*Level* new_level(sfRenderWindow* pwindow, unsigned char fps, Map* pmap, Character** pcharacters,
    unsigned int nb_characters) {
    Level * plevel = (Level*)malloc(sizeof(Level));
    if(plevel == NULL) {
        fprintf(stderr, "new_level - malloc failure\n");
        return NULL;
    }
    // Window
    plevel->pwindow=pwindow;
    // Map
    plevel->pmap = pmap;
    // Character
    plevel->pcharacters = pcharacters;
    plevel->nb_characters = nb_characters;

    plevel->pcamera = new_camera_default(plevel->pwindow);
    plevel->pcamera->pview_center->x=0;
    plevel->pcamera->pview_center->y=5;


    return plevel;
}*/

/**
 * @brief
 * Free the memory allocated by the Level
 */
void free_level(Level * plevel) {
    if (plevel == NULL) return;
    //if (plevel->filename_bkgrd != NULL) free(plevel->filename_bkgrd);

    if (plevel->pcharacters != NULL) {
        for (unsigned int i = 0 ; i < plevel->nb_characters ; i++) {
            if (plevel->pcharacters[i] != NULL) {
                free_character(plevel->pcharacters[i]); // Libère chaque personnage
            }
        }
        free(plevel->pcharacters); // Puis libère le tableau de pointeurs
    }

    free_map(plevel->pmap);
    free_camera(plevel->pcamera);
    free(plevel);
}





// Getters/Setters
/**
 * @brief
 * Returns the actual fps at wich the level is rendered.
 */
/*unsigned char get_fps(Level* plevel) {
	return plevel->fps;
}*/

/**
 * @brief
 * Sets the fps at wich the level is rendered.
 */
/*void set_fps(Level* plevel, unsigned char fps) {
	plevel->fps=fps;
}*/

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




/**
 * @brief
 * Renders the map and characters of the level.
 */
void render_level(Level* plevel) {

    printf("render_level\n");
    // Render the map
    render_map_camera(plevel->pcamera, plevel->pmap);

    // All animations on characters are rendered
    for (int i=0 ; i<plevel->nb_characters ; i++){
        if (plevel->pcharacters[i]!=NULL && plevel->pcharacters[i]->pcoords!=NULL){
            printf("Rendering a character !\n");
            render_character_camera(plevel->pcamera, plevel->pcharacters[i]);
        }
    }

    /* -- Affiche les hitbox des blocks -- */
    /*for (int j=0 ; j < (plevel->pmap->height/BLOCK_SIZE); j++){
        for (int k=0; k < (plevel->pmap->width/BLOCK_SIZE) ; k++){
            if(plevel->pmap->blocks[j][k] != NULL){
                render_hitbox(plevel->pmap->blocks[j][k]->h, plevel->pwindow);
            }
        }
    }*/

    // Tests
    /*render_animation(plevel->pcharacters[0]->panimation_group->panimations[0],
                     (sfVector2f){0, 0},
                     plevel->pwindow,
                     2,
                     plevel->pcharacters[0]->panimation_group->ptexture,
                     plevel->pcharacters[0]->panimation_group->psprite);

    sfRectangleShape *box = sfRectangleShape_create();

    sfRectangleShape_setPosition(box, (sfVector2f){100,100});// upper left corner
    sfRectangleShape_setSize(box, (sfVector2f){100, 100});
    sfRectangleShape_setOutlineColor(box, sfGreen);
    sfRectangleShape_setOutlineThickness(box, 1);
    sfRenderWindow_drawRectangleShape(plevel->pwindow, box, NULL);

    sfRectangleShape_destroy(box);*/
}

/**
 * @brief
 * Computes one simple step.
 */
void iterate(Level* plevel, double dt) {
    for (int i = 0; i < plevel->nb_characters; i++) {
        Character* pchar = plevel->pcharacters[i];
        if (pchar == NULL) continue;

        // Met à jour position et animation
        uint8_t mask = add_dt_character(plevel->pcharacters[i], dt, plevel->pmap);

        // --- GRAVITÉ ---
        if (!(mask & COLLIDE_BOTTOM)) {
            // Pas de sol sous le perso → appliquer la gravité
            translate(pchar->pspeed, 0, G * dt);
            if (pchar->pspeed->y > pchar->max_speed) {
                pchar->pspeed->y = pchar->max_speed;
            }
        } else {
            // Sol sous le perso
            if (distance(pchar->pspeed, init_at_origin()) >= MAX_FALL_SPEED) {
                lose_life(pchar);
            }
            // Stopper la vitesse verticale
            pchar->pspeed->y = 0;
        }

        // --- INPUT CLAVIER ---
        int mv_left = sfKeyboard_isKeyPressed(sfKeyLeft);
        int mv_right = sfKeyboard_isKeyPressed(sfKeyRight);
        int jump = sfKeyboard_isKeyPressed(sfKeyUp);

        // Gauche
        if (mv_left && !mv_right && !(mask & COLLIDE_LEFT)) {
            left_character(pchar, dt);
        }

        // Droite
        if (mv_right && !mv_left && !(mask & COLLIDE_RIGHT)) {
            right_character(pchar, dt);
        }

        // Saut uniquement si au sol
        if (jump && (mask & COLLIDE_BOTTOM)) {
            jump_character(pchar, dt);
        }

        // DEBUG
        printf("Coordonnées : (%0.2f, %0.2f)\n", 
               pchar->phit_box->point->x, 
               pchar->phit_box->point->y);
        printf("Collision mask : ");
        printBinaryUChar(mask);
        printf("\n");
    }
}


/**
 * @brief
 * Run for the number of frames provided.
 * If @steps=0 infinite loop
 */
int main_loop(Level* plevel, unsigned int steps) {
	sfVector2u size_window = get_sizeWindow(plevel->pwindow);
    Button *btnPause = initButton("./resources/others/btn.png", (sfVector2f){265,163}, 207,90, (sfVector2f){0.5,0.5}, (sfVector2f){0,0});
    //Background of the map
    Backg *bgMap=initBackg(plevel->pwindow,"./resources/others/backg.png", (sfVector2f){0,0}, 626, 351);
    Case *heart_zero = initCase("./resources/others/heart_zero_47x13.png",(sfVector2f){0,0}, 47, 13, (sfVector2f){2.0,2.0}, (sfVector2f){size_window.x - 101, 5});
    Case *heart_one = initCase("./resources/others/heart_one_47x13png",(sfVector2f){0,0}, 47, 13, (sfVector2f){2.0,2.0}, (sfVector2f){size_window.x - 101, 5});
    Case *heart_two = initCase("./resources/others/heart_two_47x13.png",(sfVector2f){0,0}, 47, 13, (sfVector2f){2.5,2.5}, (sfVector2f){size_window.x - 101, 5});
    Case *heart_all = initCase("./resources/others/heart_all_47x13.png",(sfVector2f){0,0}, 47, 13, (sfVector2f){2.0,2.0}, (sfVector2f){size_window.x - 101, 5});

    //time_t t1=time(NULL);// First time point
    clock_t t1=clock();
    unsigned int i=0;
    
    //tRef va prendre pour valeur la clock lorsque le niveau démarre, "key" va pemettre à ce que tRef ne change qu'une seule fois. "chrono" sera le delta start-end.
    clock_t tRef;
    int key=0;
    double chrono;
    double late=0;
    
    while (i<=steps && sfRenderWindow_isOpen(plevel->pwindow)){

        clock_t t2=clock();
        double dt=(double)(t2 - t1)/CLOCKS_PER_SEC;// Delta t
        
        sfEvent event;

        if ((double)1./dt<=(double)plevel->pcamera->fps){

            // Clear the window
            sfRenderWindow_clear(plevel->pwindow, sfWhite);
            //Render the background
            sfRenderWindow_drawSprite(plevel->pwindow, bgMap->spt, NULL);
            // Render the button
            sfRenderWindow_drawSprite(plevel->pwindow, btnPause->spt, NULL);

            // Render life
            for(int i = 0; i < plevel->nb_characters; i++){
                if(plevel->pcharacters[i]->life[0] == 3){
                    sfRenderWindow_drawSprite(plevel->pwindow, heart_all->spt, NULL);
                }else if(plevel->pcharacters[i]->life[0] == 2){
                    sfRenderWindow_drawSprite(plevel->pwindow, heart_two->spt, NULL);
                }else if(plevel->pcharacters[i]->life[0] == 1){
                    sfRenderWindow_drawSprite(plevel->pwindow, heart_one->spt, NULL);
                }else if(plevel->pcharacters[i]->life[0] == 0){
                    sfRenderWindow_drawSprite(plevel->pwindow, heart_zero->spt, NULL);
                }else{
                    printf("main_loop - error when rending life\n");
                }
            }

            sfRenderWindow_clear(plevel->pwindow, sfBlack);

            // Renders the level to the window
            render_level(plevel);
            // Iterate (physics, game logic, ...)
            iterate(plevel, dt);

            // Render the button
            sfRenderWindow_drawSprite(plevel->pwindow, btnPause->spt, NULL);
            
            //Render Chrono
            if(key!=0){
              chrono=(double)(clock()-tRef-late);
              sfText *chronoScore=chronoText(chrono,(sfVector2f){1,1}, (sfVector2f){900,10},sfWhite);
            sfRenderWindow_drawText(plevel->pwindow,chronoScore,NULL);
            destroy_Text(chronoScore);
            }
          
            
            // Actualise the window
            sfRenderWindow_display(plevel->pwindow);
            
            
            //Start of chrono level
            if(key==0){
              tRef=clock();
              key=1;
            }
            
            // Friendly print
            printf("FPS %lf / %lf\n", (double)1./dt, (double)plevel->pcamera->fps);
            t1=t2;
            if (steps!=0){//If steps is not null (if steps=0 infinite loop)
                i++;
            }
        }
            
        while (sfRenderWindow_pollEvent(plevel->pwindow, &event)) {

                if (event.type == sfEvtClosed) {
                            destroy_Button(btnPause);
                            destroy_Backg(bgMap);
                    sfRenderWindow_close(plevel->pwindow);
                    return STATE_EXIT;
                }

                if (event.mouseButton.button==sfMouseLeft || (event.key.code==sfKeyEscape && event.type == sfEvtKeyReleased)){
                    if (inHitbox_Sprite(btnPause->spt, (sfVector2f){event.mouseButton.x, event.mouseButton.y})){
                        double dtlate=clock();
                        int state = menuPause_loop(plevel->pwindow);
                        if(state == STATE_MENU){
                            destroy_Button(btnPause);
                            destroy_Backg(bgMap);
                            return STATE_MENU;
                        }
                        late+=clock()-dtlate;
                        if(state == STATE_GAME){
                            break;
                        }
                    }
                }
                //Seulement pour tester les loops de fin de level
                /*if(event.key.code==sfKeyEscape){
                  menuWin_loop(plevel->pwindow,chrono);
                  menuLose_loop(plevel->pwindow,chrono);
                  return STATE_EXIT;
                }*/
        }
    }
    destroy_Button(btnPause);
    destroy_Backg(bgMap);
    return STATE_EXIT;
}
