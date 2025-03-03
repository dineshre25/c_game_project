//
// Created by parallels on 3/3/25.
//



#ifndef BLOCK_TEST_H
#define BLOCK_TEST_H

#include "../core/Block.h"

static int setup_group_block(void **state) {
  Block *b= init_block(Sand);
  (*state) = (Block *)b;
  return 0;
}

static void test_init_block(void **state){
  Block *b = init_block(Sand);
  assert_non_null(b);
  assert_int_equal(b->blocktype, Sand);
  assert_null(b->anim);
  assert_null(b->p);
  assert_null(b->h);
}

static void test_set_point_block(void **state) {
  Block * b = (Block*)(*state);
  Point * p = init_at_origin();
  assert_non_null(p);
  set_point_block(b,p);
  assert_double_equal(b->p->x, 0.0, 0.001);
  assert_double_equal(b->p->y, 0.0, 0.001);
}

static void test_free_block(void **state) {
  Block * b = (Block*)(*state);
  free_block(NULL);

}

static int teardown_group_block(void **state) {
  free_block(*state);
  return 0;
}



#endif //BLOCK_TEST_H
