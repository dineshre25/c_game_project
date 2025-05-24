//
// Created by parallels on 5/24/25.
//

#ifndef COIN_H
#define COIN_H

#include "Map.h"
#include "Character.h"


typedef struct {
    int i;
    int j;
} Position_coin;

Position_coin* find_coin_positions(Map* map, int* out_count);
Position_coin* spawn_coins(Map *map, unsigned char *nb_coin);
void collect_coin(Character* pcharacter);
void free_position_coin(Position_coin* pos);

#endif //COIN_H
