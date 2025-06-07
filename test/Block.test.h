//
// Created by parallels on 3/3/25.
//



#ifndef BLOCK_TEST_H
#define BLOCK_TEST_H

#include <cmocka.h>

//#include "../core/Game_info.h"
#include "../core/Block.h"



static int setup_group_block(void **state) {
	printf("\nsetup_group_block\n");

	//char * path = "../test";
	//float data[7] = {1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0};
	Point * p = init_point(1.0,1.0);
	//Animation * a = new_animation(path, data);
	Hitbox * h = init_hitbox(p, BLOCK_SIZE,BLOCK_SIZE);
	Block *b= (Block*) malloc(sizeof(Block));
	if (b==NULL){
		return -1;
	}

	b->blocktype = Sand;
	b->anim=NULL;
	b->p=p;
	b->h=h;
	b->sprite=NULL;
  	b->texture=NULL;
	(*state) = (Block *)b;
	return 0;
}

// Constructors / Destructors

static void test_init_block(void **state){
	Block *b = init_block(Sand);

	assert_non_null(b);
	assert_int_equal(b->blocktype, Sand);
	assert_null(b->anim);
	assert_null(b->p);
	assert_null(b->h);
	assert_null(b->sprite);
	assert_null(b->texture);
	free_block(b);


}


static void test_get_block_type(void **state) {
	assert_int_equal(get_block_type(*state), Sand);
}



static void test_get_image_path(void **state) {
  Block * b = *state;

  assert_string_equal(get_image_path(b),"./resources/imgs/32x/sand32x.png");
}


static void test_generate_block(void **state) {
	Block* b = generate_block(Sand, 0, 1);

	// generate_point_from_matrix
	assert_non_null(b->p);
	assert_int_equal((int)(b->p->x), 0);
	assert_int_equal((int)(b->p->y), 1*BLOCK_SIZE);

	// generate_hitbox
	assert_non_null(b->h);
	assert_float_equal(b->h->point->x, 0.0, 0.001);
	assert_float_equal(b->h->point->y, 1.0 * BLOCK_SIZE, 0.001);
	assert_float_equal(b->h->width, BLOCK_SIZE, 0.001);
	assert_float_equal(b->h->height, BLOCK_SIZE, 0.001);

	Block *b2 = generate_block(Start, 0, 1);
	assert_null(b2->h);

	Block *b3 = generate_block(Finish, 0, 1);
	assert_float_equal(b3->h->width, BLOCK_SIZE*2, 0.001);
	assert_float_equal(b3->h->height, BLOCK_SIZE*3, 0.001);

	// sprites and textures
	assert_non_null(b->sprite);
	assert_non_null(b->texture);

	// bt=0
	Block *b4 = generate_block(Void, 0, 1);
	assert_null(b4);

	// generate_animation
	assert_null(b->anim);

	free_block(b);
	free_block(b2);
	free_block(b3);
	free_block(b4);
}

static void test_free_block(void **state) {
	Block * b = *state;

	free_block(NULL);
	free_block(b);
	assert_null(b);
	assert_null(b->h);
	assert_null(b->p);
	assert_null(b->sprite);
	assert_null(b->texture);
	

}

static int teardown_group_block(void **state) {
	printf("\nteardown_group_block\n");

	free_block(*state);
	return 0;
}



#endif //BLOCK_TEST_H
