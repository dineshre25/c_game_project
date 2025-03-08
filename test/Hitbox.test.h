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

#include "../core/Hitbox.h"


static int setup_group_hitbox(void **state) {
	printf("\nsetup_group_hitbox\n");
	
    Point * point = init_point(1.0, 2.0);
    Hitbox * hitbox = init_hitbox(point, 4.0, 3.0);
    *state = hitbox;
    return 0;
}

// Constructors / Destructors

static void test_init_hitbox(void **state) {
    Hitbox *h1 = init_hitbox(NULL, 3.0, 4.0);
    assert_null(h1);

    Point *point = init_point(1.0, 2.0);
    assert_non_null(point);
    assert_float_equal(point->x, 1.0, 0.001);
    assert_float_equal(point->y, 2.0, 0.001);

    Hitbox *h2 = init_hitbox(point, 4.0, 3.0);
    assert_non_null(h2);
    assert_ptr_equal(h2->point, point);
    assert_float_equal(h2->point->x, 1.0, 0.001);
    assert_float_equal(h2->point->y, 2.0, 0.001);
    assert_float_equal(h2->width, 4.0, 0.001);
    assert_float_equal(h2->height, 3.0, 0.001);

    free(h2);
    free_point(point);
}

static void test_free_hitbox(void **state) {
    Hitbox * hitbox = (Hitbox*)(*state);
    assert_non_null(hitbox);
    free_hitbox(NULL);
    free_hitbox(hitbox);
}



// Getters / Setters

static void test_getters_setters_hitbox(void **state) {
    Hitbox * hit = (Hitbox *)(*state);
    assert_non_null(hit);

    Point * p1 = get_point_hitbox(NULL);
    assert_null(p1);
    Point * p2 = get_point_hitbox(hit);
    assert_non_null(p2);
    assert_float_equal(p2->x, 1.0, 0.001);
    assert_float_equal(p2->y, 2.0, 0.001);

    assert_float_equal(get_width_hitbox(NULL), FLT_MAX, 0.001);
    assert_float_equal(get_width_hitbox(hit), 4.0, 0.001);

    assert_float_equal(get_heigth_hitbox(NULL), FLT_MAX, 0.001);
    assert_float_equal(get_heigth_hitbox(hit), 3.0, 0.001);

    Point * p3 = init_at_origin();
    set_point_hitbox(NULL, p3);
    set_point_hitbox(hit, p3);
    assert_float_equal(hit->point->x, 0.0, 0.001);
    assert_float_equal(hit->point->y, 0.0, 0.001);

    set_width_hitbox(NULL, 1.0);
    set_width_hitbox(hit, 1.0);
    assert_float_equal(hit->width, 1.0, 0.001);

    set_heigth_hitbox(NULL, 1.0);
    set_heigth_hitbox(hit, 1.0);
    assert_float_equal(hit->height, 1.0, 0.001);

    free_point(p2);
    free_point(p3);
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
    assert_float_equal(get_point_hitbox(hit1)->x, 1.0, 0.001);
    assert_float_equal(get_point_hitbox(hit1)->y, 2.0, 0.001);
    assert_float_equal(get_point_hitbox(hit2)->x, 0.0, 0.001);
    assert_float_equal(get_point_hitbox(hit2)->y, 0.0, 0.001);
    assert_float_equal(get_width_hitbox(hit1), 4.0, 0.001);
    assert_float_equal(get_heigth_hitbox(hit1), 3.0, 0.001);
    assert_float_equal(get_width_hitbox(hit2), 1.0, 0.001);
    assert_float_equal(get_heigth_hitbox(hit2), 1.0, 0.001);

    copy_hitbox(hit1, hit2);
    assert_float_equal(get_point_hitbox(hit2)->x, 1.0, 0.001);
    assert_float_equal(get_point_hitbox(hit2)->y, 2.0, 0.001);
    assert_float_equal(get_width_hitbox(hit2), 4.0, 0.001);
    assert_float_equal(get_heigth_hitbox(hit2), 3.0, 0.001);

    free_hitbox(hit2);
    free_point(p);
}

static void test_collisions_hitbox(void **state) {
    Hitbox * hit1 = (Hitbox *)(*state);
    Point * p = init_point(0.0, 2.0);
    Hitbox * hit2 = init_hitbox(p, 1.0, 1.0);

    assert_int_equal(collision(NULL, hit2), INT_MAX);
    assert_int_equal(collision(hit1, NULL), INT_MAX);


    assert_int_equal(collision_left(hit2, hit1), 1); // Left collision
    assert_int_equal(collision(hit2, hit1), 1);
    set_to(hit2->point, 2.0, 1.0);
    assert_int_equal(collision_top(hit2, hit1), 1); // Up collision
    assert_int_equal(collision(hit2, hit1), 1);
    set_to(hit2->point, 5.0, 3.0);
    assert_int_equal(collision_right(hit2, hit1), 1); // Right collision
    assert_int_equal(collision(hit2, hit1), 1);
    set_to(hit2->point, 2.0, 5.0);
    assert_int_equal(collision_bottom(hit2, hit1), 1); // Down collision
    assert_int_equal(collision(hit2, hit1), 1);


    // Test when no collision
    set_to(hit2->point, -1.0, 3.0);
    assert_int_equal(collision(hit2, hit1), 0); // Left no collision
    set_to(hit2->point, 2.0, 0.0);
    assert_int_equal(collision(hit2, hit1), 0); // Up no collision
    set_to(hit2->point, 6.0, 3.0);
    assert_int_equal(collision(hit2, hit1), 0); // Right no collision
    set_to(hit2->point, 2.0, 6.0);
    assert_int_equal(collision(hit2, hit1), 0); // Down no collision

    free_hitbox(hit2);
    free_point(p);
}



static int teardown_group_hitbox(void **state) {
	printf("\nteardown_group_hitbox\n");
	
    free_hitbox(*state);
    return 0;
}


#endif //HITBOX_TEST_H
