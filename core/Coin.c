//
// Created by parallels on 5/24/25.
//

#include "Coin.h"


/**
 * @brief
 * Find the possible positions for coins
 * @return tab with all possible positions of coins
 */
Position_coin* find_coin_positions(Map* map, int* out_count) {
    Position_coin* positions = malloc(sizeof(Position_coin) * map->nb_sprites);
    if(positions == NULL){
        printf("find_coin_positions - error malloc nul\n");
        return NULL;
    }
    int count = 0;

    for (int i = 0; i < (map->width / BLOCK_SIZE - 1); i++) {
        for (int j = 0; j < (map->height / BLOCK_SIZE - 1); j++) {
            if (map->blocks[i][j] == NULL &&
                map->blocks[i][j + 1] != NULL) {
                positions[count++] = (Position_coin){i, j};
            }
        }
    }

    *out_count = count;
    return realloc(positions, sizeof(Position_coin) * count);
}

/**
 * @brief
 * Find and choose randomly nb_coin positions for coins
 * @param map
 * @param nb_coin pointeur of number of coins wanted
 * @return tab with nb_coin positions in the map
 */
Position_coin* spawn_coins(Map *map, unsigned char *nb_coin) {
    if (map == NULL || nb_coin == NULL) {
        printf("spawn_coins - pointeur nul\n");
        return NULL;
    }

    // find possible positions for coins
    int out_count = 0;
    Position_coin* possible_positions = find_coin_positions(map, &out_count);
    if (possible_positions == NULL || out_count == 0) {
        printf("spawn_coins - no possible positions\n");
        return NULL;
    }

    // If more coin than possible positions
    if (*nb_coin > out_count) {
        *nb_coin = out_count;
    }

    // Allocate a tab with positions of the nb_coin coins
    Position_coin* coin_pos = malloc(sizeof(Position_coin) * (*nb_coin));
    if (coin_pos == NULL) {
        printf("spawn_coins - malloc failed\n");
        free_position_coin(possible_positions);
        return NULL;
    }

    // Complete tab with random positions without double
    for (int i = 0; i < *nb_coin; i++) {
        int idx = rand() % out_count;
        coin_pos[i] = possible_positions[idx];

        // eliminate double
        possible_positions[idx] = possible_positions[out_count - 1];
        out_count--;
    }

    free_position_coin(possible_positions);
    return coin_pos;
}


void collect_coin(Character* pcharacter){
    if(pcharacter == NULL){
        printf("collect_coin - pointer nul\n");
        return;
    }
    pcharacter->pcoins++;
}



void free_position_coin(Position_coin* pos){
    free(pos);
}
