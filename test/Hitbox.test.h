//
// Created by parallels on 2/26/25.
//

#ifndef HITBOX_TEST_H
#define HITBOX_TEST_H

#include <stdint.h>
#include <stdlib.h>
#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <cmocka.h>
#include <float.h>

//#include "../core/Game_info.h"
#include "../core/Hitbox.h"
#include "../core/Map.h"


static int setup_group_hitbox(void **state) {
	printf("\nsetup_group_hitbox\n");
	
    Point * point = init_point(1.0, 3.0);// Top Left corner
    Hitbox * hitbox = init_hitbox(point, 4.0, 4.0);//Box {(1;3), (5;-1})
    
    *state = hitbox;
    
    return 0;
}

// Constructors / Destructors

static void test_init_null_point_hitbox(void **state) {
    Hitbox *h1 = init_hitbox(NULL, 3.0, 4.0);
    assert_null(h1);
}

static void test_free_hitbox(void **state) {
    // A new hitbox
    Point * point = init_point(1.0, 3.0);// Top Left corner
    Hitbox * hitbox = init_hitbox(point, 3.0, 4.0);;
    
    assert_non_null(hitbox);
    
    free_hitbox(NULL);
    free_hitbox(hitbox);
    free_point(point);
}

//Methods

static void test_copy_hitbox(void **state) {
    Hitbox * hit1 = (Hitbox *)(*state);
    assert_non_null(hit1);
    Point * p = init_at_origin();
    assert_non_null(p);
    Hitbox * hit2 = init_hitbox(p, 1.0, 1.0);
    assert_non_null(hit2);

    copy_hitbox(NULL, hit2);
    copy_hitbox(hit1, NULL);
    assert_float_equal(hit1->point->x, 1.0, 0.001);
    assert_float_equal(hit1->point->y, 3.0, 0.001);
    assert_float_equal(hit2->point->x, 0.0, 0.001);
    assert_float_equal(hit2->point->y, 0.0, 0.001);
    assert_float_equal(hit1->width, 4.0, 0.001);
    assert_float_equal(hit1->height, 4.0, 0.001);
    assert_float_equal(hit2->width, 1.0, 0.001);
    assert_float_equal(hit2->height, 1.0, 0.001);

    copy_hitbox(hit1, hit2);
    assert_float_equal(hit2->point->x, 1.0, 0.001);
    assert_float_equal(hit2->point->y, 3.0, 0.001);
    assert_float_equal(hit2->width, 4.0, 0.001);
    assert_float_equal(hit2->height, 4.0, 0.001);
    free_hitbox(hit2);
    free_point(p);
}

static void test_find_collision(void **state) {
    Hitbox * hit1 = (Hitbox *)(*state);
    assert_non_null(hit1);
    Point * p = init_point(2.0, 2.0);
    Hitbox * hit2 = init_hitbox(p, 1.0, 1.0);
    assert_non_null(p);
    assert_non_null(hit2);
    float deltas[4] = {1.0, 2.0, 3.0, 4.0};

    uint8_t mask1 = find_collision(NULL, hit1, deltas);
    assert_int_equal(0, mask1);

    // Test top collision
    mask1 = find_collision(hit1, hit2, deltas);
    assert_int_equal(1, mask1);
    free_hitbox(hit2);
    free_point(p);

    // Test right collision
    Point * p1 = init_point(5.0, 4.0);
    Hitbox * hit3 = init_hitbox(p1, 1.0, 1.0);
    assert_non_null(p1);
    assert_non_null(hit3);
    mask1 = find_collision(hit1, hit3, deltas);
    assert_int_equal(2, mask1);
    free_hitbox(hit3);
    free_point(p1);

    // Test bottom collision
    Point * p2 = init_point(2.0, 7.0);
    Hitbox * hit4 = init_hitbox(p2, 1.0, 1.0);
    assert_non_null(p2);
    assert_non_null(hit4);
    mask1 = find_collision(hit1, hit4, deltas);
    assert_int_equal(4, mask1);
    free_hitbox(hit4);
    free_point(p2);

    // Test bottom collision
    Point * p3 = init_point(2.0, 7.0);
    Hitbox * hit5 = init_hitbox(p3, 1.0, 1.0);
    assert_non_null(p3);
    assert_non_null(hit5);
    mask1 = find_collision(hit1, hit5, deltas);
    assert_int_equal(4, mask1);
    free_hitbox(hit5);
    free_point(p3);

    // Test left collision
    Point * p4 = init_point(0.0, 4.0);
    Hitbox * hit6 = init_hitbox(p4, 1.0, 1.0);
    assert_non_null(p4);
    assert_non_null(hit6);
    mask1 = find_collision(hit1, hit6, deltas);
    assert_int_equal(8, mask1);
    free_hitbox(hit6);
    free_point(p4);

    // Test no collision
    Point * p5 = init_point(6.0, 4.0);
    Hitbox * hit7 = init_hitbox(p5, 1.0, 1.0);
    assert_non_null(p5);
    assert_non_null(hit7);
    mask1 = find_collision(hit1, hit7, deltas);
    assert_int_equal(0, mask1);
    free_hitbox(hit7);
    free_point(p5);
}

static void test_resolve_collision(void **state) {
    Hitbox * hit2 = (Hitbox *)(*state);
    assert_non_null(hit2);
    resolve_collision_to_closer(NULL, NULL, 0, 0);

    float deltas[4] = {1.0, 1.0, 1.0, 1.0};
    int mirror = 1;

    uint8_t mask = 0;
    resolve_collision_to_closer(hit2, deltas, mask, mirror);
    assert_float_equal(hit2->point->x, 1.0, 0.001);
    assert_float_equal(hit2->point->y, 3.0, 0.001);

    mask = 1;
    resolve_collision_to_closer(hit2, deltas, mask, mirror);
    assert_float_equal(hit2->point->x, 1.0, 0.001);
    assert_float_equal(hit2->point->y, 2.0, 0.001);

    mask = 2;
    resolve_collision_to_closer(hit2, deltas, mask, mirror);
    assert_float_equal(hit2->point->x, 0.0, 0.001);
    assert_float_equal(hit2->point->y, 2.0, 0.001);

    mask = 4;
    resolve_collision_to_closer(hit2, deltas, mask, mirror);
    assert_float_equal(hit2->point->x, 0.0, 0.001);
    assert_float_equal(hit2->point->y, 1.0, 0.001);

    mask = 8;
    resolve_collision_to_closer(hit2, deltas, mask, mirror);
    assert_float_equal(hit2->point->x, -1.0, 0.001);
    assert_float_equal(hit2->point->y, 1.0, 0.001);
}


static int teardown_group_hitbox(void **state) {
	printf("\nteardown_group_hitbox\n");
	
    free_hitbox(*state);
    return 0;
}


#endif //HITBOX_TEST_H
