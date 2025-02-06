//
// Created by Friday on 2/4/25.
//

#include "Map.h"

void init_map(Map * m, int l, int w, char * image){
  m=(Map*)malloc(sizeof(Map));
  if(m==NULL){
    printf("%s","Problème d'allocation");
    return;
  }
  m->length = l;
  m->width =w;
  m->background_image = image;
  m->=(Map*)malloc(sizeof(Map));
  if(m==NULL){
    printf("%s","Problème d'allocation");
    return;
  }

}


