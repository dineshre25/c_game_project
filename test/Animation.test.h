//
// Created by Eliott N
//

#ifndef ANIMATION_TEST_H_
#define ANIMATION_TEST_H_

#include <stdlib.h>
#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <cmocka.h>

//#include "../core/Game_info.h"
#include "../core/Animation.h"



// Group Setup
static int setup_group_animation(void **state) {
	printf("\nsetup_group_animation\n");
	float info[7]={16,16,1,2,3,0,0};
	
    Animation* panim=new_animation("../resources/animation/16x/", info);
    
    *state=panim;
    
    return 0;
}



static void test_get_filename_animation(void **state) {
	// Test if created correctly.
    Animation* panim=(Animation*)(*state);
    
    assert_string_equal("../resources/animation/16x/", panim->filename);
}

static void test_get_id(void **state) {
    Animation* panim=(Animation*)(*state);
    
    assert_int_equal(0, panim->id);
}

static void test_get_nb_sprites(void **state) {
    Animation* panim=(Animation*)(*state);
    
    assert_int_equal(2, get_nb_sprites(panim));
    assert_int_equal(0, get_nb_sprites(NULL));
}

static void test_get_duration(void **state) {
    Animation* panim=(Animation*)(*state);
    
	assert_int_equal(3, panim->duration);
}

static void test_get_width(void **state) {
    Animation* panim=(Animation*)(*state);
    
	assert_int_equal(16, get_width(panim));
    assert_int_equal(0, get_width(NULL));
}

static void test_get_height(void **state) {
    Animation* panim=(Animation*)(*state);
    
	assert_int_equal(16, get_height(panim));
    assert_int_equal(0, get_height(NULL));
}

static void test_get_start_x(void **state) {
    Animation* panim=(Animation*)(*state);
    
	assert_int_equal(0, get_start_x(panim));
    assert_int_equal(-1, get_start_x(NULL));
}

static void test_get_start_y(void **state) {
    Animation* panim=(Animation*)(*state);
    
	assert_int_equal(0, get_start_y(panim));
    assert_int_equal(-1, get_start_y(NULL));
}

static void test_get_scale(void **state) {
    Animation* panim=(Animation*)(*state);
    
	assert_int_equal(1, panim->scale);
}

static void test_next_animation(void **state) {
    Animation* panim=(Animation*)(*state);
    
    next_animation(panim);
    assert_int_equal(1, panim->id);
}

static void test_previous_animation(void **state) {
    Animation* panim=(Animation*)(*state);

    previous_animation(panim);
    assert_int_equal(0, panim->id);
    previous_animation(panim);
    assert_int_equal(1, panim->id);
}

static void test_first_animation(void **state) {
    Animation* panim=(Animation*)(*state);
    
    next_animation(panim);
    first_animation(panim);
    assert_int_equal(0, panim->id);
}

static void test_last_animation(void **state) {
    Animation* panim=(Animation*)(*state);
    
    last_animation(panim);//1
    assert_int_equal(1, panim->id);
}

static void test_modulo_navigation_animation(void **state) {
    Animation* panim=(Animation*)(*state);
    
    last_animation(panim);//1
    next_animation(panim);//0
    assert_int_equal(0, panim->id);
    next_animation(panim);
    previous_animation(panim);//0
    assert_int_equal(0, panim->id);
}

void static test_get_dt_animation(void **state) {
    Animation* panim=(Animation*)(*state);

    assert_double_equal(0, get_dt_animation(panim), 0.001);
    assert_double_equal(-1, get_dt_animation(NULL), 0.001);
}

void static test_add_dt_animation(void **state) {
    Animation* panim=(Animation*)(*state);

    add_dt_animation(panim, 4.0);
    assert_double_equal(0.0, panim->dt, 0.001);
    assert_int_equal(0, panim->id);

    add_dt_animation(NULL, 1.0);
}


// Teardown
static int teardown_group_animation(void **state) {
	printf("\nteardown_group_animation\n");
    Animation* panim=(Animation*)(*state);
    
    // Suppress the animation
    free_animation(panim);
    
    return 0;
}


#endif /* ANIMATION_TEST_H_ */
