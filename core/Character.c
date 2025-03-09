/*
 * Character.c
 */
 
#include "Character.h"



/**
 * @brief
 * Constructor to a new Character
 * @param[in] : no arguments
 * @return :
 */
Character* new_character_default() {
	Character* newCharacter = malloc(sizeof(Character));
	
	newCharacter->type = PEASANT;
	newCharacter->pcoords = init_at_origin();
	newCharacter->pspeed = init_at_origin();
	
	newCharacter->max_speed = CharacterSpecifics[newCharacter->type][0];
	newCharacter->acc = 10;							//10 gu/s^2
	
	newCharacter->LIFE=3;
	newCharacter->MAX_LIFE=3;
	
	newCharacter->phit_box=init_hitbox(newCharacter->pcoords, CharacterSpecifics[newCharacter->type][0], CharacterSpecifics[newCharacter->type][0]);
	newCharacter->panimation_group=new_animation_group();
	
	return newCharacter;
}


/**
 * @brief
 * Constructor to a new Character
 * @param[in] : \coords : Point
 */
Character * new_character(Character_type type, Point coords) {
	Character* newCharacter = malloc(sizeof(Character));
	
	newCharacter->type = type;
	newCharacter->pcoords = create_copy(&coords);
	newCharacter->pspeed = init_at_origin();
	
	newCharacter->max_speed = 50;
	newCharacter->acc = 10;							//10 gu/s^2
	
	newCharacter->phit_box=init_hitbox();
	newCharacter->panimation=new_animation_group();
	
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
Character* copy_character(Character* pcharacter) {
	if (pcharacter!=NULL) {
		Character* newCharacter = malloc(sizeof(Character));
		
		newCharacter->type = pcharacter->type;
		newCharacter->pcoords = create_copy(pcharacter->pcoords);
		newCharacter->pspeed = init_at_origin();

		newCharacter->max_speed = pcharacter->max_speed;
		newCharacter->acc = pcharacter->acc;							//10 gu/s^2
		
		copy_hitbox(pcharacter->phit_box, newCharacter->phit_box);
		newCharacter->panimation_group = copy_animation(pcharacter->panimation);
		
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
    free_point(pcharacter->pcoords);
    free_hitbox(pcharacter->phit_box);
    free_animation_group(pcharacter->panimation_group);
    free(pcharacter);
}





// Getters/setters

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
 * TODO: Changes the whole character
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
		pcharacter->LIFE=life;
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
}

/**
 * @brief
 * Returns a pointer to the AnimationGroup of this Character
 */
AnimationGroup* get_animation_group(Character* pcharacter){
	if (pcharacter!=NULL){
		return pcharacter->panimation_group;
	}
}


/**
 * @brief
 * Move the character given its speed
 */
void add_dt_character(Character* pcharacter, double dt){
	if(pcharacter == NULL) {
		fprintf(stderr, "add_dt_character - NULL character pointer\n");
		return;
	}
	// Move the character's coords
	move(pcharacter, dt);
	// Add dt to the animation
	add_dt_animation_group(pcharacter->panimation_group, dt);
}




// Methods
/**
 * @brief
 * Substract 1 life
 */
void lose_life(Character* pcharacter) {
	if (pcharacter!=NULL) {
	pcharacter->LIFE--;
	}else{
		printf(stderr, "Error: loseLife passed with NULL pointer\n");
		return EXIT_FAILURE;
	}
}

/**
 * @brief
 * Moves the character given its speed
 */
void move(Character* pcharacter, double dt) {
	if(pcharacter!=NULL && pcharacter->pcoords != NULL) {
		translate(pcharacter->pcoords, pcharacter->pspeed->x * dt, pcharacter->pspeed->y * dt);
	}
}

/**
 * @brief
 * Add vertical speed to the character
 */
void jump(Character* pcharacter){
	if (pcharacter!=NULL && pcharacter->pspeed!=NULL){
		pcharacter->pspeed->y += 10.0;
	}
}

/**
 * @brief
 * Checks if the Character is alive.
 * @return
 * 0 if alive, 1 if dead (life is 0).
 */
int is_dead(Character* pcharacter) {
	if (pcharacter!=NULL) {
		return pcharacter->LIFE<=0;
	}else{
		printf(stderr, "Error: isDead passed with NULL pointer\n");
		return EXIT_FAILURE;
	}
}







