//
// Created by Friday on 2/6/25.
//



#ifndef GAME_INFO_H_
#define GAME_INFO_H_

#include <SFML/Graphics.h>


/***************
 * General info
 ***************/
// Physics
#define G 9.81			// Gravity (m/s²)
#define MAX_FALL_SPEED 3 		// Max fall speed after wich you take damage
// Files
#define MAX_LEN_FILENAME 100			// Max length of a filename
#define NB_COIN 20


/**
 * paths to the maps
 */
static const char* MapPaths[5]={
	"./resources/levels/map1.txt",
	"./resources/levels/map2.txt",
	"./resources/levels/map3.txt",
	"./resources/levels/map4.txt",
	"./resources/levels/map5.txt",
};

static const char* RandomMapPaths[12]={
	"./resources/levels/random_map1.txt",
	"./resources/levels/random_map2.txt",
	"./resources/levels/random_map3.txt",
	"./resources/levels/random_map4.txt",
	"./resources/levels/random_map5.txt",
	"./resources/levels/random_map6.txt",
	"./resources/levels/random_map7.txt",
	"./resources/levels/random_map8.txt",
	"./resources/levels/random_map9.txt",
	"./resources/levels/random_map10.txt",
	"./resources/levels/random_map_start.txt",
	"./resources/levels/random_map_end.txt"	
};



/********
 * Block
 ********/
#define SIZEMAX 100		// C'est la taille pour le nom de l'image dans Map.c ligne32
#define BLOCK_SIZE 0.5	// Used when rendering, actual size of the block in meters
#define BLOCK_TYPE_SIZE 10
typedef enum {Void,Stone,Quarts,Sand,Water,Lava,Bush,Start,Finish, Gold} Block_type;

static const char image_path [10][SIZEMAX] ={"nothing",
    "./resources/imgs/32x/stone32x.png",
    "./resources/imgs/32x/quarts32x.png",
    "./resources/imgs/32x/sand32x.png",
    "./resources/imgs/32x/water32x.png",
    "./resources/imgs/32x/lava32x.png",
    "./resources/imgs/32x/bush32x.png",
    "./resources/imgs/32x/start32x.png",
    "./resources/imgs/32x/finish32x.png",
	"./resources/imgs/32x/gold32x.png"
};


/************
 * Character
 ************/

/**
 * @brief
 * The different classes of character
 */
typedef enum {PEASANT, KNIGHT, WIZARD, FIREELEMENTAL, ENT} CharacterType;

/**
 * @brief
 * Specifics {max_life, max_speed, jump_speed, acc} attached to a certain class of character.
 * And the hitbox {w, h}
 */
static const float CharacterInfos[5][6]={
	{3.0, 20.0, -10.0, 5.0, 0.5, 1}, 		//PEASANT
	{3.0, 10.0, -1.0, 5.0, 1.0, 2.0}, 		//KNIGHT
	{3.0, 10.0, -1.0, 5.0, 1.0, 2.0}, 		//WIZARD
	{3.0, 10.0, -1.0, 5.0, 1.0, 2.0}, 		//FIREELEMENTAL
	{3.0, 10.0, -1.0, 5.0, 1.0, 2.0}		//ENT
};

static const char* CharacterAnimationPaths[5]={

	"./resources/animation/16x/man2-sprite_sheet.png",
	"./resources/animation/16x/man2-sprite_sheet.png",
	"./resources/animation/16x/man2-sprite_sheet.png",
	"./resources/animation/16x/man2-sprite_sheet.png",
	"./resources/animation/16x/man2-sprite_sheet.png",
};

/**
 * Infos on the animation sheets (TODO: move this to a separate folder/file)
 * {
 * 		{
 * 			{w, h, scale, nb_sprites, duration, offsetx, offsety, marginx1, marginx2, marginy1, marginy2},//First anim (idle)
 * 			{w, h, scale, nb_sprites, duration, offsetx, offsety, marginx1, marginx2, marginy1, marginy2},//Second anim (walk)
 * 			...
 * 		}
 * 		...
 * }
 */
static const float CharacterAnimationGroupInfos[5][2][11]={
	{										//man2-sprite_sheet
		{16, 16, 1, 2, 1, 0, 0, 4, 4, 0, 0},
		{16, 16, 1, 8, 1, 0, 0, 4, 4, 0, 0}
	},
	{
		{16, 16, 1, 2, 1, 0, 0, 7, 7, 0, 0},
		{16, 16, 1, 8, 1, 0, 0, 7, 7, 0, 0}
	},
	{
		{16, 16, 1, 2, 1, 0, 0, 7, 7, 0, 0},
		{16, 16, 1, 8, 1, 0, 0, 7, 7, 0, 0}
	},
	{
		{16, 16, 1, 2, 1, 0, 0, 7, 7, 0, 0},
		{16, 16, 1, 8, 1, 0, 0, 7, 7, 0, 0}
	},
	{
		{16, 16, 1, 2, 1, 0, 0, 7, 7, 0, 0},
		{16, 16, 1, 8, 1, 0, 0, 7, 7, 0, 0}
	}
};

static const char* CharacterFiles[5]={
    "/game",
};

static const Block_type CharacterDangerBlocks[5][2]={
	{
		Lava,
		Lava
	},
	{
		Lava,
		Lava
	},
	{
		Lava,
		Lava
	},
	{
		Lava,
		Lava
	},
	{
		Lava,
		Lava
	}
};



/********
 * Level
 ********/

/**
 * @brief
 * The different classes of character
 */
//typedef enum {LEVEL1, LEVEL2} LevelFiles;

/**
 * @brief
 * Specifics {max_life, max_speed, jump_speed, acc} attached to a certain class of character.
 * And the hitbox {w, h}
 */
/*static const float CharacterInfos[5][6]={
	{3.0, 10.0, 10.0, 5.0, 5.0, 15.0}, 		//PEASANT
	{3.0, 10.0, 10.0, 5.0, 5.0, 15.0}, 		//KNIGHT
	{3.0, 10.0, 10.0, 5.0, 5.0, 15.0}, 		//WIZARD
	{3.0, 10.0, 10.0, 5.0, 5.0, 15.0}, 		//FIREELEMENTAL
	{3.0, 10.0, 10.0, 5.0, 5.0, 15.0}		//ENT
};

static const char* LevelPaths[2]={
	"/resources/animation/16x/man2-sprite_sheet",
	"/resources/animation/16x/man2-sprite_sheet",
	"/resources/animation/16x/man2-sprite_sheet",
	"/resources/animation/16x/man2-sprite_sheet",
	"/resources/animation/16x/man2-sprite_sheet",
};*/


#endif /* GAME_INFO_H_ */
