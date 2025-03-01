/*
 * f
 */

#ifndef CHARACTER_TEST_H
#define CHARACTER_TEST_H

/*#include <stdint.h>
#include <stdlib.h>
#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>*/
#include <cmocka.h>
//#include <float.h>

#include "../core/Character.h"


static int setup_group_character(void **state) {
    Character * pcharacter = new_character_default();
    *state = pcharacter;
    return 0;
}

// Constructors / Destructors

static void test_init_character(void **state) {
    Point* ppoint = init_point(1.0, 2.0);
    Character * pcharacter = new_character(PEASANT, *ppoint);
    assert_non_null(pcharacter);
    
    free(pcharacter);
    free(ppoint);
}



// Getters / Setters

static void test_getters_setters_character(void **state) {
    Point* ppoint = init_point(1.0, 2.0);
    Character * pcharacter = new_character(PEASANT, *ppoint);
    assert_non_null(pcharacter);

	assert_int_equal(get_life(pcharacter), 3);
	assert_int_equal(get_max_life(pcharacter), 3);
	
	assert_double_equal(get_position(pcharacter).x, 1.0, 0.001);
	assert_double_equal(get_position(pcharacter).y, 2.0, 0.001);
	
	assert_double_equal(get_speed(pcharacter).x, 0, 0.001);
	assert_double_equal(get_speed(pcharacter).y, 0, 0.001);
	
	assert_double_equal(get_max_speed(pcharacter), 10, 0.001);

    free_point(pcharacter);
    free_point(ppoint);
}

static void test_getters_setters_character(void **state) {
    Point* ppoint = init_point(1.0, 2.0);
    Character * pcharacter = new_character(PEASANT, *ppoint);
    assert_non_null(pcharacter);

	set_life(pcharacter, 1);
	assert_int_equal(get_life(pcharacter), 1);
	set_life(pcharacter, 5);
	assert_int_not_equal(get_life(pcharacter), 5);
	set_max_life(pcharacter, 10);
	assert_int_equal(get_max_life(pcharacter), 10);
	set_max_life(pcharacter, -7);
	assert_int_not_equal(get_max_life(pcharacter), -7);
	
	Point* ppoint2 = init_point(-1.0, 3.5);
	set_position(pcharacter, *ppoint2);
	assert_double_equal(get_position(pcharacter).x, -1.0, 0.001);
	assert_double_equal(get_position(pcharacter).y, 3.5, 0.001);
	
	Point* ppoint3 = init_point(1.2, 1.0);
	set_speed(pcharacter, *ppoint3);
	assert_double_equal(get_speed(pcharacter).x, 1.2, 0.001);
	assert_double_equal(get_speed(pcharacter).y, 1.0, 0.001);
	
	set_max_speed(pcharacter, 12)
	assert_double_equal(get_max_speed(pcharacter), 12, 0.001);

    free_point(pcharacter);
    free_point(ppoint);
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
    assert_double_equal(get_point_Hitbox(hit1)->x, 1.0, 0.001);
    assert_double_equal(get_point_Hitbox(hit1)->y, 2.0, 0.001);
    assert_double_equal(get_point_Hitbox(hit2)->x, 0.0, 0.001);
    assert_double_equal(get_point_Hitbox(hit2)->y, 0.0, 0.001);
    assert_double_equal(get_width_hitbox(hit1), 4.0, 0.001);
    assert_double_equal(get_heigth_hitbox(hit1), 3.0, 0.001);
    assert_double_equal(get_width_hitbox(hit2), 1.0, 0.001);
    assert_double_equal(get_heigth_hitbox(hit2), 1.0, 0.001);

    copy_hitbox(hit1, hit2);
    assert_double_equal(get_point_Hitbox(hit2)->x, 1.0, 0.001);
    assert_double_equal(get_point_Hitbox(hit2)->y, 2.0, 0.001);
    assert_double_equal(get_width_hitbox(hit2), 4.0, 0.001);
    assert_double_equal(get_heigth_hitbox(hit2), 3.0, 0.001);

    free_hitbox(hit2);
    free_point(p);
}

static void test_collision(void **state) {
    Hitbox * hit1 = (Hitbox *)(*state);
    Point * p = init_at_origin();
    Hitbox * hit2 = init_hitbox(p, 1.0, 1.0);

    assert_int_equal(collision(NULL, hit2), INT_MAX);
    assert_int_equal(collision(hit1, NULL), INT_MAX);

    assert_int_equal(collision(hit1, hit2), COLLISION_LEFT); // Left collision
    set_to(hit2->point, 2.0, 3.0);
    assert_int_equal(collision(hit1, hit2), COLLISION_TOP); // Up collision
    set_to(hit2->point, 5.0, 1.0);
    assert_int_equal(collision(hit1, hit2), COLLISION_RIGHT); // Right collision
    set_to(hit2->point, 2.0, -1.0);
    assert_int_equal(collision(hit1, hit2), COLLISION_BOTTOM); // Down collision
    set_to(hit2->point, 2.0, 1.0);
    assert_int_equal(collision(hit1, hit2), 0); // Inside collision


    // Test when no collision
    set_to(hit2->point, -1.0, 1.0);
    assert_int_equal(collision(hit1, hit2), NO_COLLISION); // Left no collision
    set_to(hit2->point, 2.0, 4.0);
    assert_int_equal(collision(hit1, hit2), NO_COLLISION); // Up no collision
    set_to(hit2->point, 6.0, 1.0);
    assert_int_equal(collision(hit1, hit2), NO_COLLISION); // Right no collision
    set_to(hit2->point, 2.0, -2.0);
    assert_int_equal(collision(hit1, hit2), NO_COLLISION); // Down no collision

    free_hitbox(hit2);
    free_point(p);
}



static int teardown_group_character(void **state) {
    free_hitbox(*state);
    return 0;
}


#endif /* CHARACTER_TEST_H */
