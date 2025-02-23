//
// Created by Friday on 2/4/25.
//

#include "Map.h"

Map* init_map(int w, int h, char * image){
  Map *m=(Map*)malloc(sizeof(Map));
  if(m==NULL){
    printf("%s","Problème d'allocation de la map");
    return NULL;
  }
  m->height = h;
  m->width =w;
  m->background_image = (char *) malloc(sizeof(SIZEMAX));
  if(image!=NULL) strcpy(m->background_image, image);
  int math=h/BLOCK_SIZE;
  int matw=w/BLOCK_SIZE;
  m->map_matrix=(char **)(malloc(sizeof(char*)*matw));
  int i;
  for (i=0;i<matw;i++){
    m->map_matrix[i]=(char*)(malloc(sizeof(char)*math));
    int j;
    for(j=0;j<math;j++){
      m->map_matrix[i][j]='0';
    }
  }
  return m;
}


void set_map_image(Map*m,char *image){
  strcpy(m->background_image, image);
}


void init_block_list(Map *m, int *map_size){
  int i,j,h;
  h=0;
  for(i=0; i<m->height/BLOCK_SIZE; i++){
    for(j=0; j<m->width/BLOCK_SIZE; j++){
      if(m->map_matrix[i][j]!='0'){
        h++;
      }
   	}
  }
  m->blocks=(Block*)malloc(sizeof(Block)*h);
  *map_size=(int)h;
}

void generate_blocks(Map *m){
  int i,j,h = 0;
  for(j=0; j<m->height/BLOCK_SIZE; j++){
    for(i=0; i<m->width/BLOCK_SIZE; i++){
      if(m->map_matrix[i][j]!='0'){
        m->blocks[h] = generate_block((int)(m->map_matrix[i][j]-'0'),i,j);
        h++;
      }
   	}
  }
}


Map * load_map(char * filename, int *map_size){
  FILE *f=fopen(filename,"r");
  if(f==NULL){
    printf("Map could not be opened\n");
    return NULL;
  }
  int w,h;
  char image[SIZEMAX];
  fscanf(f,"%d",&w);
  fscanf(f,"%d",&h);
  fscanf(f,"%s",image);

  Map *m= init_map(w,h,image);

  if(m==NULL){
    printf("Map could not be created\n");
    fclose(f);
    return NULL;
  }


  int x=w/BLOCK_SIZE;
  int y=h/BLOCK_SIZE;
  int i,j;

  for(j=0; j<y; j++){
    for(i=0; i<x; i++){
      int temp;
      fscanf(f,"%d",&temp);
      m->map_matrix[i][j]=(char)('0'+temp);
    }
  }

  fclose(f);
  init_block_list(m,map_size);
  generate_blocks(m);
  return m;

}


void print_map(Map *m){
  int i,j;
  printf("%s\n",m->background_image);
  for(j=0; j<(m->height/BLOCK_SIZE); j++){
    for(i=0; i<(m->width/BLOCK_SIZE); i++){
      if(m->map_matrix[i][j]=='0'){
        printf(" ");
      }
      else{
      	printf("%c",m->map_matrix[i][j]);
      }
    }
    printf("\n");
  }
}



void free_map(Map *m){
  int i;
  for(i=0; i<m->height/BLOCK_SIZE; i++){
    free(m->map_matrix[i]);
  }
  free(m->map_matrix);
  //free(m->blocks);
  free(m);
}

