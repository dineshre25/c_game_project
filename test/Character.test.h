/*
 * f
 */

#ifndef CHARACTER_TEST_H_
#define CHARACTER_TEST_H_

/*#include <stdint.h>
#include <stdlib.h>
#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>*/
#include <cmocka.h>
//#include <float.h>

#include "../core/Character.h"



static int setup_group_character(void **state) {
	printf("\nsetup_group_character\n");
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

static void test_getters_character(void **state) {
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

static void test_setters_character(void **state) {
    Character* pcharacter = (Character*)(*state);

	set_life(pcharacter, 1);
	assert_int_equal(get_life(pcharacter), 1);
	set_life(pcharacter, 5);
	assert_int_not_equal(get_life(pcharacter), 5);
	set_max_life(pcharacter, 10);
	assert_int_equal(get_max_life(pcharacter), 10);
	set_max_life(pcharacter, -7);
	assert_int_not_equal(get_max_life(pcharacter), -7);
	
	Point* ppoint1 = init_point(-1.0, 3.5);
	set_position(pcharacter, *ppoint1);
	assert_double_equal(get_position(pcharacter).x, -1.0, 0.001);
	assert_double_equal(get_position(pcharacter).y, 3.5, 0.001);
	
	Point* ppoint2 = init_point(1.2, 1.0);
	set_speed(pcharacter, *ppoint2);
	assert_double_equal(get_speed(pcharacter).x, 1.2, 0.001);
	assert_double_equal(get_speed(pcharacter).y, 1.0, 0.001);
	
	set_max_speed(pcharacter, 12)
	assert_double_equal(get_max_speed(pcharacter), 12, 0.001);

    free_point(ppoint1);
    free_point(ppoint2);
}





//Methods

static void test_copy_chracter(void **state) {
    Character* pcharacter1 = (Character*)(*state);
    assert_non_null(pcharacter1);
    Point* pp = init_at_origin();
    assert_non_null(pp);
    Character* pcharacter2 = new_character(PEASANT, *pp);
    assert_non_null(pcharacter2);

    Character* pcharacter3 = copy_character(pcharacter1);
    assert_non_null(pcharacter3);
    
    /*assert_double_equal(get_point_Hitbox(hit1)->x, 1.0, 0.001);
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
    assert_double_equal(get_heigth_hitbox(hit2), 3.0, 0.001);*/

    free_character(pcharacter1);
    free_character(pcharacter2);
    free_character(pcharacter3);
    free_point(pp);
}




static int teardown_group_character(void **state) {
	printf("\nteardown_group_character\n");
    free_character(*state);
    return 0;
}


#endif /* CHARACTER_TEST_H_ */
