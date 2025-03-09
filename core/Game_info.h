//
// Created by Friday on 2/6/25.
//


#ifndef GAME_INFO_H
#define GAME_INFO_H



// General info
#define G 9.81			// Gravity (m/s²)
#define SPEED 10		// Au pif pour l'instant

// Block
#define SIZEMAX 100		// Chai pas c quoi
#define BLOCK_SIZE 5
typedef enum {Void,Stone,Quarts,Sand,Water,Lava,tree} Block_type;

static const char image_path [7][SIZEMAX] ={"nothing",
    "./resources/imgs/32x/rock32x.png",
    "/game_project/image/quarts.png",
    "/game_project/image/sand.png",
    "/game_project/image/water.png",
    "/game_project/image/lava.png",
    "/game_project/image/tree.png"
};

// Character
typedef enum {PEASANT, KNIGHT, WIZARD, FIREELEMENTAL, ENT} CharacterType;

static const float CharacterSpecifics[5][4]={						// Specifics (max_speed, acc, jump_speed_x, jump_speed_y, ...) attached to a certain class of character.
	{10, 10, 10, 5}, 	//PEASANT
	{10, 10, 10, 5}, 	//KNIGHT
	{10, 10, 10, 5}, 	//WIZARD
	{10, 10, 10, 5}, 	//FIREELEMENTAL
	{10, 10, 10, 5}		//ENT
};


#endif //GAME_INFO_H
