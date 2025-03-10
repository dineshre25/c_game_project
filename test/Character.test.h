/*
 * Character.test.h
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

static void test_new_character_default(void **state) {
    Character * pcharacter = new_character_default();
    
    assert_non_null(pcharacter);
    
    free(pcharacter);
}

static void test_new_character(void **state) {
    Point* ppoint = init_point(1.0, 2.0);
    Character * pcharacter = new_character(PEASANT, *ppoint);
    
    assert_non_null(pcharacter);
    
    free(pcharacter);
    free(ppoint);
}




// Getters

static void test_get_type(void **state) {
    Character* pcharacter = (Character*)(*state);
    
	assert_int_equal(get_type(pcharacter), PEASANT);
}

static void test_get_life(void **state) {
    Character* pcharacter = (Character*)(*state);
    
	assert_int_equal(get_life(pcharacter), 3);
}

static void test_get_max_life(void **state) {
    Character* pcharacter = (Character*)(*state);
    
	assert_int_equal(get_max_life(pcharacter), 3);
}

static void test_get_position(void **state) {
    Character* pcharacter = (Character*)(*state);
    
	assert_float_equal(get_position(pcharacter).x, 0.0, 0.001);
	assert_float_equal(get_position(pcharacter).y, 0.0, 0.001);
}	

static void test_get_speed(void **state) {
    Character* pcharacter = (Character*)(*state);
    
	assert_float_equal(get_speed(pcharacter).x, 0, 0.001);
	assert_float_equal(get_speed(pcharacter).y, 0, 0.001);
}

static void test_get_max_speed(void **state) {
    Character* pcharacter = (Character*)(*state);
    
	assert_float_equal(get_max_speed(pcharacter), 10, 0.001);
}

static void test_get_jump_speed(void **state) {
    Character* pcharacter = (Character*)(*state);

	assert_float_equal(get_jump_speed(pcharacter), 10, 0.001);
}

static void test_get_acc(void **state) {
    Character* pcharacter = (Character*)(*state);

	assert_float_equal(get_acc(pcharacter), 5, 0.001);
}

static void test_get_hitbox_character(void **state) {
    Character* pcharacter = (Character*)(*state);

	assert_non_null(get_hitbox_character(pcharacter));
}

static void test_get_animation_group(void **state) {
    Character* pcharacter = (Character*)(*state);

	assert_non_null(get_animation_group(pcharacter));
}

// Setters
static void test_set_life(void **state) {
    Character* pcharacter = (Character*)(*state);

	set_life(pcharacter, 1);
	
	assert_int_equal(get_life(pcharacter), 1);
	
	set_life(pcharacter, 5);
	
	assert_int_not_equal(get_life(pcharacter), 5);

    //Reset
	set_life(pcharacter, 3);
}

static void test_set_max_life(void **state) {
    Character* pcharacter = (Character*)(*state);
    
	set_max_life(pcharacter, 10);
	
	assert_int_equal(get_max_life(pcharacter), 10);
	
	set_max_life(pcharacter, -7);
	
	assert_int_not_equal(get_max_life(pcharacter), -7);

    //Reset
	set_max_life(pcharacter, 3);
}

static void test_set_position(void **state) {
    Character* pcharacter = (Character*)(*state);
    
	Point* ppoint1 = init_point(-1.0, 3.5);
	set_position(pcharacter, *ppoint1);
	
	assert_float_equal(get_position(pcharacter).x, -1.0, 0.001);
	assert_float_equal(get_position(pcharacter).y, 3.5, 0.001);
	
	free_point(ppoint1);

    //Reset
	set_position(pcharacter, *init_at_origin());
}

static void test_set_speed(void **state) {
    Character* pcharacter = (Character*)(*state);
    
	Point* pspeed = init_point(1.2, 1.0);
	set_speed(pcharacter, *pspeed);
	
	assert_float_equal(get_speed(pcharacter).x, 1.2, 0.001);
	assert_float_equal(get_speed(pcharacter).y, 1.0, 0.001);
	
	free_point(pspeed);

    //Reset
	set_speed(pcharacter, *init_at_origin());
}

static void test_set_max_speed(void **state) {
    Character* pcharacter = (Character*)(*state);
    
	set_max_speed(pcharacter, 12);
	
	assert_float_equal(get_max_speed(pcharacter), 12, 0.001);

    //Reset
	set_max_speed(pcharacter, 10);
}





// Methods


/*static void test_add_dt_character(void **state) {
    Character* pcharacter = (Character*)(*state);

	add_dt_character(pcharacter, 12);

	//assert_float_equal(get_max_speed(pcharacter), 12, 0.001);
}

static void test_load_type_character(void **state) {
    Character* pcharacter = (Character*)(*state);

	add_dt_character(pcharacter, 12);

	//assert_float_equal(get_max_speed(pcharacter), 12, 0.001);
}*/

static void test_lose_life(void **state) {
    Character* pcharacter = (Character*)(*state);

	lose_life(pcharacter);

	assert_int_equal(get_life(pcharacter), 2);

    //Reset
    set_life(pcharacter, 3);
}

static void test_move_character(void **state) {
    Character* pcharacter = (Character*)(*state);
    Point* pspeed=init_point(10.0, 10.0);
    set_speed(pcharacter, *pspeed);
	move_character(pcharacter, 1.0);

	assert_float_equal(get_position(pcharacter).x, 10.0, 0.0001);
	assert_float_equal(get_position(pcharacter).y, 10.0, 0.0001);


	free_point(pspeed);
    //Point* pspeed=init_point(10, 10);

    //Reset
    set_speed(pcharacter, *init_at_origin());
    set_position(pcharacter, *init_at_origin());
}

static void test_left_character(void **state) {
    Character* pcharacter = (Character*)(*state);
	left_character(pcharacter, 1.0);

	assert_float_equal(get_speed(pcharacter).x, -5.0, 0.0001);
	assert_float_equal(get_speed(pcharacter).y, 0.0, 0.0001);

    //Reset
    set_speed(pcharacter, *init_at_origin());
    set_position(pcharacter, *init_at_origin());
}

static void test_right_character(void **state) {
    Character* pcharacter = (Character*)(*state);
	right_character(pcharacter, 1);

	assert_float_equal(get_speed(pcharacter).x, 5, 0.0001);
	assert_float_equal(get_speed(pcharacter).y, 0, 0.0001);

    //Reset
    set_speed(pcharacter, *init_at_origin());
    set_position(pcharacter, *init_at_origin());
}

static void test_jump_character(void **state) {
    Character* pcharacter = (Character*)(*state);
	jump_character(pcharacter);

	assert_float_equal(get_speed(pcharacter).x, 0, 0.0001);
	assert_float_equal(get_speed(pcharacter).y, 10, 0.0001);

    //Reset
    set_speed(pcharacter, *init_at_origin());
    set_position(pcharacter, *init_at_origin());
}

static void test_is_dead(void **state) {
    Character* pcharacter = (Character*)(*state);

	assert_int_equal(is_dead(pcharacter), 0);


	lose_life(pcharacter);
	lose_life(pcharacter);
	lose_life(pcharacter);

	assert_int_equal(is_dead(pcharacter), 1);

    //Reset
    set_life(pcharacter, 3);
}

/*static void test_copy_chracter(void **state) {
    Character* pcharacter1 = (Character*)(*state);
    
    Point* pp = init_at_origin();
    Character* pcharacter2 = new_character(PEASANT, *pp);
    assert_non_null(pcharacter2);

    Character* pcharacter3 = copy_character(pcharacter1);
    assert_non_null(pcharacter3);
    
    Character* pcharacter4 = copy_character(pcharacter2);
    assert_non_null(pcharacter4);
    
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

    free_character(pcharacter1);
    free_character(pcharacter2);
    free_character(pcharacter3);
    free_character(pcharacter4);
    free_point(pp);
}*/




static int teardown_group_character(void **state) {
	printf("\nteardown_group_character\n");
	
    free_character(*state);
    
    return 0;
}


#endif /* CHARACTER_TEST_H_ */
