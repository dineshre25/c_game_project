//
// Created by Friday on 2/6/25.
//


#define IGNORE_PRINTF 1

#if IGNORE_PRINTF == 1
	#define printf(fmt, ...) (0)
#endif


#ifndef GAME_INFO_H
#define GAME_INFO_H





/***************
 * General info
 ***************/
#define G 9.81			// Gravity (m/s²)
#define SPEED 10		// Au pif pour l'instant
#define MAX_LEN_FILENAME 100			// Max length of a filename




/********
 * Block
 ********/
#define SIZEMAX 100		// Chai pas c quoi
#define BLOCK_SIZE 5
#define BLOCK_TYPE_SIZE 7
typedef enum {Void,Stone,Quarts,Sand,Water,Lava,tree} Block_type;

static const char image_path [9][SIZEMAX] ={"nothing",
    "./resources/imgs/32x/rock32x.png",
    "/game_project/image/quarts.png",
    "/game_project/image/sand.png",
    "/game_project/image/water.png",
    "/game_project/image/lava.png",
    "/game_project/image/tree.png",
    "/game_project/image/start.png",
    "/game_project/image/finish.png"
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
	{3.0, 10.0, 10.0, 5.0, 5.0, 15.0}, 		//PEASANT
	{3.0, 10.0, 10.0, 5.0, 5.0, 15.0}, 		//KNIGHT
	{3.0, 10.0, 10.0, 5.0, 5.0, 15.0}, 		//WIZARD
	{3.0, 10.0, 10.0, 5.0, 5.0, 15.0}, 		//FIREELEMENTAL
	{3.0, 10.0, 10.0, 5.0, 5.0, 15.0}		//ENT
};

static const char* CharacterAnimationPaths[5]={
	"/resources/animation/16x/man2-sprite_sheet",
	"/resources/animation/16x/man2-sprite_sheet",
	"/resources/animation/16x/man2-sprite_sheet",
	"/resources/animation/16x/man2-sprite_sheet",
	"/resources/animation/16x/man2-sprite_sheet",
};

/**
 * Infos on the animation sheets (TODO: move this to a separate folder/file)
 * {
 * 		{
 * 			{w, h, scale, nb_sprites, duration, offsetx, offsety},//First anim (idle)
 * 			{w, h, scale, nb_sprites, duration, offsetx, offsety},//Second anim (walk)
 * 			...
 * 		}
 * 		...
 * }
 */
static const float CharacterAnimationGroupInfos[5][2][7]={
	{										//man2-sprite_sheet
		{16, 16, 1, 2, 1, 0, 0},
		{16, 16, 1, 8, 1, 0, 0}
	},
	{
		{16, 16, 1, 2, 1, 0, 0},
		{16, 16, 1, 8, 1, 0, 0}
	},
	{
		{16, 16, 1, 2, 1, 0, 0},
		{16, 16, 1, 8, 1, 0, 0}
	},
	{
		{16, 16, 1, 2, 1, 0, 0},
		{16, 16, 1, 8, 1, 0, 0}
	},
	{
		{16, 16, 1, 2, 1, 0, 0},
		{16, 16, 1, 8, 1, 0, 0}
	}
};

static const char* CharacterFiles[5]={
    "/game",
};


#endif /* GAME_INFO_H */
