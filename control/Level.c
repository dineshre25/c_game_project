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
    plevel->id=0;
    plevel->pmap = load_map(MapPaths[0]);
    // Characters
    plevel->pcharacters = (Character**)malloc(sizeof(Character*));
    plevel->pcharacters[0] = new_character(PEASANT, (Point){plevel->pmap->start->p->x,plevel->pmap->start->p->y});
    plevel->nb_characters = 1;
    // Camera
    plevel->pcamera = new_camera_default(plevel->pwindow);
    plevel->pcamera->scale=50;
    plevel->pcamera->pview_center->x=0;
    plevel->pcamera->pview_center->y=0;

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
 * level between 0 and max nb of levels
 * set level to -1 for infinite level
 */
Level* new_level(sfRenderWindow* pwindow, int level) {
    Level * plevel = (Level*)malloc(sizeof(Level));
    if(plevel == NULL) {
        fprintf(stderr, "new_level_defaut - malloc failure\n");
        return NULL;
    }
    // Window
    plevel->pwindow=pwindow;
    // Map
    plevel->id=level;
    if (level==-1){
        plevel->pmap = map_infinite(NULL, NULL);
    }else{
        plevel->pmap = load_map(MapPaths[level]);
    }
    // Characters
    plevel->pcharacters = (Character**)malloc(sizeof(Character*));
    plevel->pcharacters[0] = new_character(PEASANT, (Point){plevel->pmap->start->p->x,plevel->pmap->start->p->y});
    plevel->nb_characters = 1;
    // Camera
    plevel->pcamera = new_camera_default(plevel->pwindow);
    plevel->pcamera->scale=50;
    plevel->pcamera->pview_center->x=0;
    plevel->pcamera->pview_center->y=0;

    if (plevel->pmap == NULL || plevel->pcharacters == NULL || plevel->pcharacters[0] == NULL || plevel->pcamera == NULL) {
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
}

/**
 * @brief
 * Computes one simple step.
 * L'axe des y est croissant vers le bas.
 */
void iterate(Level* plevel, double dt) {
    for (int i=0 ; i<plevel->nb_characters ; i++){
        if (plevel->pcharacters[i] != NULL) {
            // Map infinie
            if (plevel->id==-1){
                plevel->pmap=map_infinite(plevel->pmap, plevel->pcharacters[i]->phit_box);
            }

            // All characters are updated
            add_dt_character(plevel->pcharacters[i], dt);

            printf("plevel->pmap->width = %d \n", plevel->pmap->width);


            // Collisions management

            manage_collisions(plevel, plevel->pcharacters[i], dt);

            manage_key_inputs(plevel, plevel->pcharacters[i], dt);


            // Coins collisions
            for (int j=0 ; j < (plevel->pmap->width/BLOCK_SIZE); j++){
                for (int k=0; k < (plevel->pmap->height/BLOCK_SIZE) ; k++){
                    if (find_collisions_coin(plevel->pmap->blocks[j][k], plevel->pcharacters[i])) {
                        collect_coin(plevel->pmap, plevel->pcharacters[i], j, k);
                    }
                }
            }



        }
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
    Case *heart_zero = initCase("./resources/others/heart_zero_47x13.png",(sfVector2f){0,0}, 47, 13, (sfVector2f){2.0,2.0}, (sfVector2f){size_window.x - 101, 50});
    Case *heart_one = initCase("./resources/others/heart_one_47x13.png",(sfVector2f){0,0}, 47, 13, (sfVector2f){2.0,2.0}, (sfVector2f){size_window.x - 101, 50});
    Case *heart_two = initCase("./resources/others/heart_two_47x13.png",(sfVector2f){0,0}, 47, 13, (sfVector2f){2.0,2.0}, (sfVector2f){size_window.x - 101, 50});
    Case *heart_all = initCase("./resources/others/heart_all_47x13.png",(sfVector2f){0,0}, 47, 13, (sfVector2f){2.0,2.0}, (sfVector2f){size_window.x - 101, 50});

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

        if ((1.0/dt)<=((double)plevel->pcamera->fps)){

            // Clear the window
            sfRenderWindow_clear(plevel->pwindow, sfBlack);
            //Render the background
            sfRenderWindow_drawSprite(plevel->pwindow, bgMap->spt, NULL);
            // Render the button
            sfRenderWindow_drawSprite(plevel->pwindow, btnPause->spt, NULL);

            iterate(plevel, dt);
            // Update the camera
            Point p;
            p.x=plevel->pcharacters[0]->pcoords->x+(plevel->pcharacters[0]->phit_box->width/2);
            p.y=plevel->pcharacters[0]->pcoords->y+(plevel->pcharacters[0]->phit_box->height/2);
            update_camera(plevel->pcamera, *(plevel->pcharacters[0]->pcoords));

            // Renders the level to the window
            render_level(plevel);
            // Iterate (physics, game logic, ...)

            // Render the button
            sfRenderWindow_drawSprite(plevel->pwindow, btnPause->spt, NULL);
            
            //Render Chrono
            if(key!=0){
              chrono=(double)(clock()-tRef-late);
              sfText *chronoScore=chronoText(chrono,(sfVector2f){1,1}, (sfVector2f){size_window.x - 101,10},sfWhite);
            sfRenderWindow_drawText(plevel->pwindow,chronoScore,NULL);
            destroy_Text(chronoScore);
            }

            // Render coin's character
            sfTexture *textureCoin=create_Texture("./resources/imgs/32x/gold32x.png");
            sfSprite *sptCoin=create_Sprite(textureCoin);
            sfSprite_setScale(sptCoin,(sfVector2f){1.5,1.5});
            set_Position_Sprite(sptCoin, (sfVector2f){size_window.x - 105, 77});
            sfRenderWindow_drawSprite(plevel->pwindow,sptCoin,NULL);
            destroy_Texture(textureCoin);
            destroy_Sprite(sptCoin);
            
            char buffer[16];
            sprintf(buffer, "X %d", plevel->pcharacters[0]->pcoin);

            sfText *nb_coin = create_Text("./resources/fonts/BagelFatOne.ttf", buffer, (sfVector2f){1,1}, (sfVector2f){size_window.x - 76, 86}, sfWhite);
            sfRenderWindow_drawText(plevel->pwindow, nb_coin, NULL);
            destroy_Text(nb_coin);

            // Render life
            //for(int k = 0; k < plevel->nb_characters; k++){
                if(plevel->pcharacters[0]->life[0] == 3){
                    sfRenderWindow_drawSprite(plevel->pwindow, heart_all->spt, NULL);
                }else if(plevel->pcharacters[0]->life[0] == 2){
                    sfRenderWindow_drawSprite(plevel->pwindow, heart_two->spt, NULL);
                }else if(plevel->pcharacters[0]->life[0] == 1){
                    sfRenderWindow_drawSprite(plevel->pwindow, heart_one->spt, NULL);
                }else{
                    sfRenderWindow_drawSprite(plevel->pwindow, heart_zero->spt, NULL);
                }
            //}
          
            
            // Actualise the window
            sfRenderWindow_display(plevel->pwindow);
            
            
            //Start of chrono level
            if (key==0){
              tRef=clock();
              key=1;
            }
            
            // Friendly print
            //printf("FPS %lf / %lf\n", (double)1./dt, (double)plevel->pcamera->fps);
            t1=clock();

            if (steps!=0){//If steps is not null (if steps=0 infinite loop)
                i++;
            }
        }
        while (sfRenderWindow_pollEvent(plevel->pwindow, &event)) {

                if (event.type == sfEvtClosed) {
                    destroy_Case(heart_zero);
                    destroy_Case(heart_one);
                    destroy_Case(heart_two);
                    destroy_Case(heart_all);
                    destroy_Button(btnPause);
                    destroy_Backg(bgMap);
                    sfRenderWindow_close(plevel->pwindow);
                    return STATE_EXIT;
                }
                if (event.mouseButton.button==sfMouseLeft || (event.key.code==sfKeyEscape && event.type == sfEvtKeyReleased)){
                    if (inHitbox_Sprite(btnPause->spt, (sfVector2f){event.mouseButton.x, event.mouseButton.y})){
                        double dtlate=clock();
                        int state = menuPause_loop(plevel->pwindow);
                        t1=clock();
                        if(state == STATE_MENU){
                            destroy_Case(heart_zero);
                            destroy_Case(heart_one);
                            destroy_Case(heart_two);
                            destroy_Case(heart_all);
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

                 if((find_collision(plevel->pmap->finish->h,plevel->pcharacters[0]->phit_box, NULL)!=0) || event.key.code==sfKeyX){
                    destroy_Case(heart_zero);
                    destroy_Case(heart_one);
                    destroy_Case(heart_two);
                    destroy_Case(heart_all);
                    destroy_Button(btnPause);
                    destroy_Backg(bgMap);
                  return menuWin_loop(plevel->pwindow,chrono);
                }
                if((is_dead(plevel->pcharacters[0])==1) || event.key.code==sfKeyC){
                  destroy_Case(heart_zero);
                  destroy_Case(heart_one);
                  destroy_Case(heart_two);
                  destroy_Case(heart_all);
                  destroy_Button(btnPause);
                  destroy_Backg(bgMap);
                  return menuLose_loop(plevel->pwindow,chrono);
                }
        }
    }
    destroy_Case(heart_zero);
    destroy_Case(heart_one);
    destroy_Case(heart_two);
    destroy_Case(heart_all);
    destroy_Button(btnPause);
    destroy_Backg(bgMap);
    return STATE_EXIT;
}






void manage_collisions(Level* plevel, Character* pcharacter, double dt){

    // Smaller hitbox
    Point *ptr=init_at_origin();
    Hitbox* hitbox_k=init_hitbox(ptr, 1, 1);
    copy_hitbox(pcharacter->phit_box, hitbox_k);//Set the hitbox to the character
    hitbox_k->width*=5/7;       // Height of 5/7 compared to the character's height'





    // Register for collision
    uint8_t register_c = solve_collisions(plevel->pmap, pcharacter->phit_box);// Contains all the collisions with the neighbouring blocks

    // Manage top collision
    if ((register_c & COLLIDE_TOP) == COLLIDE_TOP || (register_c & COLLIDE_BOTTOM) == COLLIDE_BOTTOM) {
        printf("collides with roof or ground\n");
        // If hit the ground at more than the speed limit for Fall damage (TODO: move cst to character)
        if (fabs(pcharacter->pspeed->y) >= FALL_SPEED_DAMAGE){
            printf("losing a life\n");
            lose_life(pcharacter);
        }
        if ((register_c & COLLIDE_BOTTOM) == COLLIDE_BOTTOM) {
            pcharacter->flag_jmp=1;
        }
        pcharacter->pspeed->y = 0;//
        //pcharacter->pspeed->y = -1*pcharacter->pspeed->y;// Mirror speed
    }

    // Manage bottom collision
    // Apply gravit acc on the character's speed if the character is in the air (nothing under him).
    if ((register_c & COLLIDE_BOTTOM) != COLLIDE_BOTTOM) {
        printf("translate gravit\n");
        translate(pcharacter->pspeed, 0, G * dt);
    }
    free_point(ptr);
    free_hitbox(hitbox_k);
}


void manage_key_inputs(Level* plevel, Character* pcharacter, double dt){

    // Smaller hitbox
    Point *ptr=init_at_origin();
    Hitbox* hitbox_k=init_hitbox(ptr, 1, 1);
    copy_hitbox(pcharacter->phit_box, hitbox_k);//Set the hitbox to the character
    hitbox_k->height*=5/7;       // Height of 5/7 compared to the character's height'

    // Register for keyboard direction
    uint8_t register_k = get_neighbours_collisions(plevel->pmap, hitbox_k);// Contains all the collisions with the neighbouring blocks on the reduced hitbox


    // Keyboard input management
    int mv_left=sfKeyboard_isKeyPressed(sfKeyLeft) && ((register_k & COLLIDE_LEFT) != COLLIDE_LEFT);
    int mv_right=sfKeyboard_isKeyPressed(sfKeyRight);// && ((mask & COLLIDE_RIGHT) != COLLIDE_RIGHT);
    int jump=sfKeyboard_isKeyPressed(sfKeyUp) && ((register_k & COLLIDE_TOP) != COLLIDE_TOP);


    if (mv_left!=0) {
        printf("go left\n");
        left_character(pcharacter, dt);
    }
    if (mv_right!=0) {
        printf("go right\n");
        right_character(pcharacter, dt);
    }
    if (jump!=0) {
        printf("jump!\n");
        jump_character(pcharacter, dt);
    }

    // Reset the x speed to 0 if no keyboard input
    if (mv_right==0 && mv_left==0){
        printf("speedx to 0\n");
        Point speed={0.0, pcharacter->pspeed->y};
        set_speed(pcharacter, speed);
        set_id_active(pcharacter->panimation_group, 0);// TODO 0
    }
    free_point(ptr);
    free_hitbox(hitbox_k);
}

