//
// Created by parallels on 5/24/25.
//

#ifndef COIN_H
#define COIN_H

#include "Map.h"
#include "Character.h"


void collect_coin(Map* pmap, Character* pcharacter, int i, int j);
int find_collisions_coin(Block* pblock, Character* pcharacter);
void free_position_coin(Position_coin* pos);

#endif //COIN_H
