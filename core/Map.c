//
// Created by Friday on 2/4/25.
//

#include "Map.h"

Map* init_map(int l, int w, char * image){
  Map *m=(Map*)malloc(sizeof(Map));
  if(m==NULL){
    printf("%s","Problème d'allocation");
    return NULL;
  }
  m->length = l;
  m->width =w;
  m->background_image = image;
  int matl=l/BLOCK_SIZE;
  int matw=w/BLOCK_SIZE;
  m->map_matrix=(char **)(malloc(sizeof(char)*matl));
  int i;
  for (i=0;i<matl;i++){
    m->map_matrix[i]=(char*)(malloc(sizeof(char)*matw));
    int j;
    for(j=0;j<matw;j++){
      m->map_matrix[i][j]=0;
    }
  }
  return m;
}


void set_map_image(Map*m,char *image){
  m->background_image =image;
}

