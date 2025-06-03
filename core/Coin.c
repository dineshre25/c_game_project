//
// Created by parallels on 5/24/25.
//

#include "Coin.h"


void collect_coin(Map* pmap, Character* pcharacter, int i, int j){
    if(pcharacter == NULL){
        printf("collect_coin - pointer nul\n");
        return;
    }

    if (pmap->blocks[i][j] == NULL) {
        // Pas de bloc à collecter ici
        return;
    }

    pcharacter->pcoin++;  // incrémente le compteur de pièces

    sfSprite_destroy(pmap->blocks[i][j]->sprite);
    free(pmap->blocks[i][j]->h);  // aussi libérer la hitbox !
    free(pmap->blocks[i][j]);      // libérer le bloc lui-même

    pmap->blocks[i][j] = NULL;     // supprimer la référence au bloc
}

int find_collisions_coin(Block* pblock, Character* pcharacter) {
    int collision = 0; // Pas de collision au départ
    if (pblock != NULL && pblock->h != NULL && pblock->blocktype == Gold && find_collision(pcharacter->phit_box, pblock->h, NULL)) {
        collision = 1;  // Affecte 1 si collision avec une pièce
    }
    return collision;
}





void free_position_coin(Position_coin* pos){
    free(pos);
}
