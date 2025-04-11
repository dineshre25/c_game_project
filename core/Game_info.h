//
// Created by Friday on 2/6/25.
//


#define IGNORE_PRINTF 0

#if IGNORE_PRINTF == 1
	#define printf(fmt, ...) (0)
#endif


#ifndef GAME_INFO_H
#define GAME_INFO_H





/***************
 * General info
 ***************/
#define G 9.81			// Gravity (m/s²)
#define MAX_FALL_SPEED 10		// Max fall speed after wich you take damage
#define MAX_LEN_FILENAME 100			// Max length of a filename




/********
 * Block
 ********/
#define SIZEMAX 100		// Chai pas c quoi
#define BLOCK_SIZE 5
#define BLOCK_TYPE_SIZE 7
typedef enum {Void,Stone,Quarts,Sand,Water,Lava,Bush,Start,Finish} Block_type;

static const char image_path [9][SIZEMAX] ={"nothing",
    "./resources/imgs/32x/stone32x.png",
    "/game_project/image/quarts32x.png",
    "/game_project/image/sand32x.png",
    "/game_project/image/water32x.png",
    "/game_project/image/lava32x.png",
    "/game_project/image/bush32x.png",
    "/game_project/image/start.png",
    "/game_project/image/finish.png"
};


static const char map_paths [9][SIZEMAX] ={"nothing",
    "./resources/imgs/32x/stone32x.png",
    "/game_project/image/quarts32x.png",
    "/game_project/image/sand32x.png",
    "/game_project/image/water32x.png",
    "/game_project/image/lava32x.png",
    "/game_project/image/bush32x.png",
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


#endif /* GAME_INFO_H */
