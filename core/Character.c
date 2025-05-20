/*
 * Character.c
 */
 
#include "Character.h"



/***************************
 * Constructors/Destructors
 ***************************/

/**
 * @brief
 * Constructor to a new Character
 * @param[in] : no arguments
 * @return :
 */
Character* new_character_default() {
	Character* newCharacter = malloc(sizeof(Character));
	
	newCharacter->type = PEASANT;
	newCharacter->LIFE=CharacterInfos[newCharacter->type][0];
	newCharacter->MAX_LIFE=CharacterInfos[newCharacter->type][0];
	
	newCharacter->pcoords = init_at_origin();
	newCharacter->pspeed = init_at_origin();
	
	newCharacter->max_speed = CharacterInfos[newCharacter->type][1];
	newCharacter->jump_speed = CharacterInfos[newCharacter->type][2];
	newCharacter->acc =  CharacterInfos[newCharacter->type][3];				//In gu/s^2
	
	newCharacter->phit_box=init_hitbox(
								newCharacter->pcoords, 
								CharacterInfos[newCharacter->type][4], 
								CharacterInfos[newCharacter->type][5]
								);

	newCharacter->panimation_group=new_animation_group(
								CharacterAnimationPaths[newCharacter->type],
								CharacterAnimationGroupInfos[newCharacter->type], 
								2
								);
	
	return newCharacter;
}

/**
 * @brief
 * Constructor to a new Character
 * @param[in] : \type : Type of the character
 * @param[in] : \coords : Point (Upper-left corner)
 */
Character * new_character(CharacterType type, Point coords) {
	Character* newCharacter = malloc(sizeof(Character));
	
	newCharacter->type = type;
	newCharacter->LIFE=CharacterInfos[newCharacter->type][0];
	newCharacter->MAX_LIFE=CharacterInfos[newCharacter->type][0];
	
	newCharacter->pcoords = create_copy(&coords);
	newCharacter->pspeed = init_at_origin();
	
	newCharacter->max_speed = CharacterInfos[newCharacter->type][1];
	newCharacter->jump_speed = CharacterInfos[newCharacter->type][2];
	newCharacter->acc =  CharacterInfos[newCharacter->type][3];				//In gu/s^2
	
	newCharacter->phit_box=init_hitbox(
								newCharacter->pcoords, 
								CharacterInfos[newCharacter->type][4], 
								CharacterInfos[newCharacter->type][5]
								);
	newCharacter->panimation_group=new_animation_group(
								CharacterAnimationPaths[newCharacter->type],
								CharacterAnimationGroupInfos[newCharacter->type], 
								2
								);
	
	return newCharacter;
}

/**
 * @brief
 * Constructor to a new Character
 * @param[in] : Point coords, float speed_max, Hitbox* phit_box
 */
/*Character* newCharacter(Point coords, float speed_max, Hitbox* phit_box) {
    Character* newChar = malloc(sizeof(Character));
    Character* newChar = malloc(sizeof(Hitbox));
}*/


/**
 * @brief
 * Constructor to a new Character
 * @param[in] : no arguments
 */
Character* copy_character(const Character* pcharacter) {
	if (pcharacter!=NULL) {
		Character* newCharacter = malloc(sizeof(Character));
		
		newCharacter->type = pcharacter->type;
		newCharacter->LIFE=CharacterInfos[newCharacter->type][0];
		newCharacter->MAX_LIFE=CharacterInfos[newCharacter->type][0];
		
		newCharacter->pcoords = create_copy(pcharacter->pcoords);
		newCharacter->pspeed = init_at_origin();

		newCharacter->max_speed = pcharacter->max_speed;
		newCharacter->jump_speed = pcharacter->jump_speed;
		newCharacter->acc = pcharacter->acc;							//10 gu/s^2
		
		copy_hitbox(pcharacter->phit_box, newCharacter->phit_box);
		newCharacter->panimation_group=new_animation_group(
									CharacterAnimationPaths[newCharacter->type],
									CharacterAnimationGroupInfos[newCharacter->type], 
									2
									);
		
		return newCharacter;
	}else {
		printf(stderr, "Error: Call copyCharacter with NULL pointer\n");
		return NULL;
	}
}

/**
 * @brief
 * Free memory to a new Character
 * @param[in] : pcharacter: the character to be freed
 */
void free_character(Character* pcharacter) {
    free_hitbox(pcharacter->phit_box);
    free_point(pcharacter->pcoords);
    free_point(pcharacter->pspeed);
    free_animation_group(pcharacter->panimation_group);
    free(pcharacter);
}





/******************
 * Getters/setters
 ******************/

/**
 * @brief
 * Returns the type of the character
 */
CharacterType get_type(Character* pcharacter) {
	if (pcharacter!=NULL) {
		return pcharacter->type;
	}
	return 0;
}

/**
 * @brief
 * Sets the type of the character
 */
void set_type(Character* pcharacter, CharacterType ch_type) {
	if (pcharacter!=NULL) {
		pcharacter->type=ch_type;
	}
}

/**
 * @brief
 * Returns the life of the character
 */
unsigned int get_life(Character* pcharacter) {
	if (pcharacter!=NULL) {
		return pcharacter->LIFE;
	}
	return 0;
}

/**
 * @brief
 * Sets the life of the character
 */
void set_life(Character* pcharacter, unsigned int life) {
	if (pcharacter!=NULL) {
		if (life<=pcharacter->MAX_LIFE){
			pcharacter->LIFE=life;
		}else{
			pcharacter->LIFE=pcharacter->MAX_LIFE;
		}
	}
}

/**
 * @brief
 * Returns the maximum life of the character
 */
unsigned int get_max_life(Character* pcharacter) {
	if (pcharacter!=NULL) {
		return pcharacter->MAX_LIFE;
	}
	return 0;
}

/**
 * @brief
 * Sets the maximum life of the character
 */
void set_max_life(Character* pcharacter, unsigned int max_life) {
	if (pcharacter!=NULL) {
		pcharacter->MAX_LIFE=max_life;
	}
}




/**
 * @brief
 * Returns the position of the character
 * @return
 * If @pcharacter or his coords are NULL returns the origin {0, 0}.
 */
Point get_position(Character* pcharacter) {
	if (pcharacter!=NULL && pcharacter->pcoords!=NULL){
		return *pcharacter->pcoords;
	}
	return *init_at_origin();
}

/**
 * @brief
 * Sets the position of the character
 */
void set_position(Character* pcharacter, Point pos) {
	if (pcharacter!=NULL){
		if (pcharacter->pcoords!=NULL){
			pcharacter->pcoords=init_point(pos.x, pos.y);
		}else{
			pcharacter->pcoords=init_at_origin();
			*pcharacter->pcoords=pos;				// TODO: Overrite = for points
		}
	}
}

/**
 * @brief
 * Returns the speed of the character
 */
Point get_speed(Character* pcharacter) {
	if (pcharacter!=NULL && pcharacter->pspeed!=NULL) {
		return *pcharacter->pspeed;
	}
	return *init_at_origin();
}

/**
 * @brief
 * Sets the speed of the character
 */
void set_speed(Character* pcharacter, Point speed) {
	if (pcharacter!=NULL && pcharacter->pspeed!=NULL) {
		*pcharacter->pspeed=speed;
	}
}

/**
 * @brief
 * Gets the maximum speed of the character (top speed), or -1 if @pcharacter=NULL
 */
float get_max_speed(Character* pcharacter) {
	if (pcharacter!=NULL) {
		return pcharacter->max_speed;
	}
	return -1;
}

/**
 * @brief
 * Sets the maximum speed of the character (top speed)
 */
void set_max_speed(Character* pcharacter, float max_speed) {
	if (pcharacter!=NULL) {
		pcharacter->max_speed=max_speed;
	}
}

/**
 * @brief
 * Gets the jump speed of the character, or -1 if @pcharacter=NULL
 */
float get_jump_speed(Character* pcharacter) {
	if (pcharacter!=NULL) {
		return pcharacter->jump_speed;
	}
	return -1;
}

/**
 * @brief
 * Sets the jump speed of the character
 */
void set_jump_speed(Character* pcharacter, float jump_speed) {
	if (pcharacter!=NULL) {
		pcharacter->jump_speed=jump_speed;
	}
}

/**
 * @brief
 * Returns the acc of the character or -1 if @pcharacter=NULL
 */
float get_acc(Character* pcharacter) {
	if (pcharacter!=NULL){
		return pcharacter->acc;
	}
	return -1;
}

/**
 * @brief
 * Sets the acceleration of the character when running
 */
void set_acc(Character* pcharacter, float acc) {
	if (pcharacter!=NULL){
		pcharacter->acc=acc;
	}
}




/**
 * @brief
 * Returns a pointer to the Hitbox of this Character
 */
Hitbox* get_hitbox_character(Character* pcharacter){
	if (pcharacter!=NULL){
		return pcharacter->phit_box;
	}
	return NULL;
}

/**
 * @brief
 * Returns a pointer to the AnimationGroup of this Character
 */
AnimationGroup* get_animation_group(Character* pcharacter){
	if (pcharacter!=NULL){
		return pcharacter->panimation_group;
	}
	return NULL;
}









/**********
 * Methods
 **********/

/**
 * @brief
 * Move the character given its speed
 */
uint8_t add_dt_character(Character* pcharacter, double dt, Map* pmap) {
    if (!pcharacter || !pmap) {
        fprintf(stderr, "add_dt_character - NULL pointer\n");
        return 0;
    }

    float dx = pcharacter->pspeed->x * dt;
    float dy = pcharacter->pspeed->y * dt;

    int nb_neighbours = 0;
    Block** pblocks = get_neighbours(pmap, pcharacter->phit_box, &nb_neighbours);
    if (!pblocks) {
        fprintf(stderr, "add_dt_character - get_neighbours failed\n");
        return 0;
    }

    uint8_t collision_mask = 0;
    uint8_t temp_mask = 0;

    // Déplacement horizontal (X)
    if (dx != 0) {
        pcharacter->phit_box->point->x += dx;

        temp_mask = 0;
        for (int i = 0; i < nb_neighbours; i++) {
            if (pblocks[i] != NULL) {
                temp_mask |= find_collision(pcharacter->phit_box, pblocks[i]);
            }
        }

        if ((temp_mask & COLLIDE_LEFT) || (temp_mask & COLLIDE_RIGHT)) {
            pcharacter->phit_box->point->x -= dx;
            pcharacter->pspeed->x = 0;
            collision_mask |= temp_mask & (COLLIDE_LEFT | COLLIDE_RIGHT);
        }
    }

    // Déplacement vertical (Y)
    if (dy != 0) {
        pcharacter->phit_box->point->y += dy;

        temp_mask = 0;
        for (int i = 0; i < nb_neighbours; i++) {
            if (pblocks[i] != NULL) {
                temp_mask |= find_collision(pcharacter->phit_box, pblocks[i]);
            }
        }

        if ((temp_mask & COLLIDE_TOP) || (temp_mask & COLLIDE_BOTTOM)) {
            pcharacter->phit_box->point->y -= dy;
            pcharacter->pspeed->y = 0;
            collision_mask |= temp_mask & (COLLIDE_TOP | COLLIDE_BOTTOM);
        }
    }

    free(pblocks);

    add_dt_animation_group(pcharacter->panimation_group, dt);

    return collision_mask;
}




/**
 * @brief
 * Reload the attributes of the character type given in arguments
 */
void load_type_character(Character* pcharacter, CharacterType type) {
	if (pcharacter!=NULL) {
		//pcharacter->LIFE--;
		;
	}
}

/**
 * @brief
 * Substract 1 life
 */
void lose_life(Character* pcharacter) {
	if (pcharacter!=NULL) {
		pcharacter->LIFE--;
	}
}

/**
 * @brief
 * Moves the character given its speed
 */
void move_character(Character* pcharacter, double dt) {
	if (pcharacter!=NULL && pcharacter->pcoords != NULL) {
		translate(pcharacter->pcoords, pcharacter->pspeed->x * dt, pcharacter->pspeed->y * dt);
	}
}

/**
 * @brief
 * Moves the character to the left
 */
void left_character(Character* pcharacter, double dt) {
	if (pcharacter!=NULL && pcharacter->pspeed != NULL) {
		//float dx=(float)((-1)*(float)pcharacter->acc * (float)dt);
		//printf("precedent speedx: %f\n", pcharacter->pspeed->x);
		//printf("left, dx: %f\n", dx);
		translate(pcharacter->pspeed, (-1)*pcharacter->acc * (float)dt, 0.0);
		if(pcharacter->pspeed->x <= -CharacterInfos[0][1]){
			pcharacter->pspeed->x = -CharacterInfos[0][1];
		}
		set_id_active(pcharacter->panimation_group, 0);

		//translate(pcharacter->pspeed, dx, 0.0);
	}
}

/**
 * @brief
 * Moves the character to the right
 */
void right_character(Character* pcharacter, double dt) {
	if(pcharacter!=NULL && pcharacter->pspeed != NULL) {
		translate(pcharacter->pspeed, pcharacter->acc * (float)dt, 0.0);
		if(pcharacter->pspeed->x >= CharacterInfos[0][1]){
			pcharacter->pspeed->x = CharacterInfos[0][1];
		}
		set_id_active(pcharacter->panimation_group, 0);
	}
}

/**
 * @brief
 * Add vertical speed to the character
 */
void jump_character(Character* pcharacter, double dt){
	if (pcharacter!=NULL && pcharacter->pspeed!=NULL){
		translate(pcharacter->pspeed, 0, pcharacter->jump_speed);
	}
}

/**
 * @brief
 * Checks if the Character is alive.
 * @return
 * 0 if alive, 1 if dead (life is 0), -1 if error
 */
int is_dead(Character* pcharacter) {
	if (pcharacter!=NULL) {
		int test=pcharacter->LIFE<=0;
		return test;
	}
	return -1;
}







