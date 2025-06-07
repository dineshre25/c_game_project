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

	newCharacter->pcoin = 0;
	newCharacter->flag_jmp=0;
	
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

	newCharacter->pcoin = 0;
	newCharacter->flag_jmp=0;
	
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
 * Sets the speed of the character
 */
void set_speed(Character* pcharacter, Point speed) {
	if (pcharacter!=NULL && pcharacter->pspeed!=NULL) {
		*pcharacter->pspeed=speed;
	}
}


/**********
 * Methods
 **********/

/**
 * @brief
 * Move the character given its speed
 */
void add_dt_character(Character* pcharacter, double dt){
	if(pcharacter == NULL) {
		fprintf(stderr, "add_dt_character - NULL character pointer\n");
		return;
	}

	// Constrain to max fall speed
	if (pcharacter->pspeed->y > MAX_FALL_SPEED){// Set to max fall speed
		pcharacter->pspeed->y= MAX_FALL_SPEED;
	}
	// Move the character's coords
	move_character(pcharacter, dt);
	// Add dt to the animation
	add_dt_animation_group(pcharacter->panimation_group, dt);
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
		// Add acc to the speed
		translate(pcharacter->pspeed, (-1)*pcharacter->acc * (float)dt, 0.0);
		/*if (pcharacter->pspeed->x <= -CharacterInfos[0][1]){
			pcharacter->pspeed->x = -CharacterInfos[0][1];
		}*/
		set_id_active(pcharacter->panimation_group, 1);
		pcharacter->panimation_group->dir=-1;
	}
}

/**
 * @brief
 * Moves the character to the right
 */
void right_character(Character* pcharacter, double dt) {
	if (pcharacter!=NULL && pcharacter->pspeed != NULL) {
		translate(pcharacter->pspeed, pcharacter->acc * (float)dt, 0.0);
		/*if(pcharacter->pspeed->x >= CharacterInfos[0][1]){
			pcharacter->pspeed->x = CharacterInfos[0][1];
		}*/
		set_id_active(pcharacter->panimation_group, 1);
		pcharacter->panimation_group->dir=1;
	}
}

/**
 * @brief
 * Add vertical speed to the character
 */
void jump_character(Character* pcharacter, double dt){
	if (pcharacter!=NULL && pcharacter->pspeed!=NULL && pcharacter->flag_jmp!=0){
		translate(pcharacter->pspeed, 0, pcharacter->jump_speed);
		pcharacter->flag_jmp=0;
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







