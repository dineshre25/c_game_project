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
Character* new_character() {
	Character* newCharacter = malloc(sizeof(Character));
	
	newCharacter->pcoords = createPoint();
	
	newCharacter->min_speed = 20;
	newCharacter->speed = 0;
	newCharacter->max_speed = 50;
	newCharacter->accx = 10;							//10 gu/s^2
	
	newCharacter->phit_box=createHitbox();
	newCharacter->panimation=copyAnimation(pcharacter->panimation);
	
	return newCharacter;
}


/**
 * @brief
 * Constructor to a new Character
 * @param[in] : \coords : Point
 */
Character * newCharacter(Point coords) {
	Character* newCharacter = malloc(sizeof(Character));
	
	newCharacter->pcoords = copyPoint(&coords);
	
	newCharacter->min_speed = 20;
	newCharacter->speed = 0;
	newCharacter->max_speed = 50;
	newCharacter->accx = 10;							//10 gu/s^2
	
	newCharacter->phit_box=createHitbox();
	newCharacter->panimation=copyAnimation(pcharacter->panimation);
	
	return newCharacter;
}


/**
 * Constructor to a new Character
 * @param[in] : Point coords, float speed_max, Hitbox* phit_box
 */
/*Character* newCharacter(Point coords, float speed_max, Hitbox* phit_box) {
    Character* newChar = malloc(sizeof(Character));
    Character* newChar = malloc(sizeof(Hitbox));
}*/


/**
 * Constructor to a new Character
 * @param[in] : no arguments
 */
Character* copyCharacter(Character* pcharacter) {
	if (pcharacter!=NULL) {
		Character* newCharacter = malloc(sizeof(Character));
		
		newCharacter->pcoords = copyPoint(pcharacter->pcoords);
		
		newCharacter->min_speed = pcharacter->min_speed;
		newCharacter->speed = 0;
		newCharacter->max_speed = pcharacter->max_speed;
		newCharacter->accx = 10;							//10 gu/s^2
		
		newCharacter->phit_box=createHitbox();
		newCharacter->panimation=copyAnimation(pcharacter->panimation);
		
		return newCharacter;
	}else {
		printf(stderr, "Error: Call copyCharacter with NULL pointer\n");
		return NULL;
	}
}

/**
 * Free memory to a new Character
 * @param[in] : pcharacter: the character to be freed
 */
void freeCharacter(Character* pcharacter) {
    free(pcharacter->pcoords);
    free(pcharacter->phit_box);
    free(pcharacter->panimation);
    free(pcharacter);
}


// Getters/setters
/**
 * Returns the life of the character
 */
unsigned int getLife(Character* pcharacter) {
	if (pcharacter!=NULL) {
		return pcharacter->LIFE;
	}else{
		printf(stderr, "Error: getLife passed with NULL pointer\n");
		return EXIT_FAILURE;
	}
}

/**
 * Sets the life of the character
 */
void setLife(Character* pcharacter, unsigned int life) {
	if (pcharacter!=NULL) {
		pcharacter->LIFE=life;
	}else{
		printf(stderr, "Error: setLife passed with NULL pointer\n");
		return EXIT_FAILURE;
	}
}

/**
 * Returns the maximum life of the character
 */
unsigned int getMaxLife(Character* pcharacter) {
	if (pcharacter!=NULL) {
		return pcharacter->MAX_LIFE;
	}else{
		printf(stderr, "Error: getMaxLife passed with NULL pointer\n");
		return EXIT_FAILURE;
	}
}

/**
 * Sets the maximum life of the character
 */
void setMaxLife(Character* pcharacter, unsigned int max_life) {
	if (pcharacter!=NULL) {
		pcharacter->MAX_LIFE=max_life;
	}else{
		printf(stderr, "Error: setMaxLife passed with NULL pointer\n");
		return EXIT_FAILURE;
	}
}

/**
 * Returns the speed of the character
 */
unsigned int getSpeed(Character* pcharacter) {
	if (pcharacter!=NULL) {
		return pcharacter->SPEED;
	}else{
		printf(stderr, "Error: getSpeed passed with NULL pointer\n");
		return EXIT_FAILURE;
	}
}

/**
 * Sets the speed of the character
 */
void setSpeed(Character* pcharacter, unsigned int speed) {
	if (pcharacter!=NULL) {
		pcharacter->SPEED=speed;
	}else{
		printf(stderr, "Error: setSpeed passed with NULL pointer\n");
		return EXIT_FAILURE;
	}
}

/**
 * Returns the minimum speed of the character
 * (immediate speed when pressing the button)
 */
unsigned int getMinSpeed(Character* pcharacter) {
	if (pcharacter!=NULL) {
		return pcharacter->MIN_SPEED;
	}else{
		printf(stderr, "Error: getMinSpeed passed with NULL pointer\n");
		return EXIT_FAILURE;
	}
}

/**
 * Sets the minimum speed of the character
 * (immediate speed when pressing the button)
 */
void setMinSpeed(Character* pcharacter, unsigned int min_speed) {
	if (pcharacter!=NULL) {
		pcharacter->MIN_SPEED=min_speed;
	}else{
		printf(stderr, "Error: setMinSpeed passed with NULL pointer\n");
		return EXIT_FAILURE;
	}
}

/**
 * Gets the maximum speed of the character (top speed)
 */
unsigned int getMaxSpeed(Character* pcharacter) {
	if (pcharacter!=NULL) {
		return pcharacter->MAX_SPEED;
	}else{
		printf(stderr, "Error: getMaxSpeed passed with NULL pointer\n");
		return EXIT_FAILURE;
	}
}

/**
 * Sets the maximum speed of the character (top speed)
 */
void setMaxSpeed(Character* pcharacter, unsigned int max_speed) {
	if (pcharacter!=NULL) {
		pcharacter->MAX_SPEED=max_speed;
	}else{
		printf(stderr, "Error: setMaxSpeed passed with NULL pointer\n");
		return EXIT_FAILURE;
	}
}



// Methods
/**
 * Substract 1 life
 */
void loseLife(Character* pcharacter) {
	if (pcharacter!=NULL) {
	pcharacter->LIFE--;
	}else{
		printf(stderr, "Error: loseLife passed with NULL pointer\n");
		return EXIT_FAILURE;
	}
}

/**
 * Moves the character to the 
 */
void move(Character* pcharacter, int direction, float dt) {
	if (pcharacter!=NULL){
		*pcharacter->pcoords+=*pcharacter->pspeed*dt;
	}
}

void jump(Character* pcharacter, int direction){
	if (pcharacter!=NULL){
		*pcharacter->pspeed+=*dt;
	}
}

/**
 * @return 0 if alive, 1 if dead (life is 0).
 */
int isDead(Character* pcharacter) {
	if (pcharacter!=NULL) {
		return pcharacter->LIFE<=0;
	}else{
		printf(stderr, "Error: isDead passed with NULL pointer\n");
		return EXIT_FAILURE;
	}
}



/**
 * @brief Renders the character to a position in the window.
 * @param[in] : Point \p position to be rendered
 */
void renderCharacter(Window* pwindow, Renderer* prenderer, Point position) {
    //Character* character = (Character*)pcharacter->pcoords;
}




