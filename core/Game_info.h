//
// Created by Friday on 2/6/25.
//

#ifndef GAME_INFO_H
#define GAME_INFO_H

#define SIZEMAX 100

#define BLOCK_SIZE 5

typedef enum {Void,Stone,Quarts,Sand,Water,Lava,tree} Block_type;


static char image_path [7][SIZEMAX] ={"nothing",
    "/game_project/image/stone.png",
    "/game_project/image/quarts.png",
    "/game_project/image/sand.png",
    "/game_project/image/water.png",
    "/game_project/image/lava.png",
    "/game_project/image/tree.png"
};



#endif //GAME_INFO_H
