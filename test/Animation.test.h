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
	float info[7]={16,16,0,0,1,4,1};
	
    Animation* panim=new_animation("../resources/animation/16x/", info);
    
    *state=panim;
    
    return 0;
}



static void test_get_filename_animation(void **state) {
	// Test if created correctly.
    Animation* panim=(Animation*)(*state);
    
    assert_string_equal("../resources/animation/16x/", get_filename_animation(panim));
}

static void test_get_id(void **state) {
    Animation* panim=(Animation*)(*state);
    
    assert_int_equal(0, get_id(panim));
}

static void test_get_nb_sprites(void **state) {
    Animation* panim=(Animation*)(*state);
    
    assert_int_equal(4, get_nb_sprites(panim));
}

static void test_get_duration(void **state) {
    Animation* panim=(Animation*)(*state);
    
	assert_int_equal(1, get_duration(panim));
}

static void test_get_width(void **state) {
    Animation* panim=(Animation*)(*state);
    
	assert_int_equal(16, get_width(panim));
}

static void test_get_height(void **state) {
    Animation* panim=(Animation*)(*state);
    
	assert_int_equal(16, get_height(panim));
}

static void test_get_start_x(void **state) {
    Animation* panim=(Animation*)(*state);
    
	assert_int_equal(0, get_start_x(panim));
}

static void test_get_start_y(void **state) {
    Animation* panim=(Animation*)(*state);
    
	assert_int_equal(0, get_start_y(panim));
}

static void test_get_scale(void **state) {
    Animation* panim=(Animation*)(*state);
    
	assert_int_equal(1, get_scale(panim));
}

static void test_set_filename_animation(void **state) {
    Animation* panim=(Animation*)(*state);
    
	// Test setters.
	set_filename_animation(panim, "Toto");
    assert_string_equal("Toto", get_filename_animation(panim));
    
	set_filename_animation(panim, "../resources/animation/16x/");//Reset
    assert_string_equal("../resources/animation/16x/", get_filename_animation(panim));
}

static void test_set_id(void **state) {
    Animation* panim=(Animation*)(*state);
    
	set_id(panim, 1);
    assert_int_equal(1, get_id(panim));
	set_id(panim, 0);//Reset
    assert_int_equal(0, get_id(panim));
}

static void test_set_nb_sprites(void **state) {
    Animation* panim=(Animation*)(*state);
    
    set_nb_sprites(panim, 6);
    assert_int_equal(6, get_nb_sprites(panim));
    set_nb_sprites(panim, 4);
    assert_int_equal(4, get_nb_sprites(panim));
}

static void test_set_duration(void **state) {
    Animation* panim=(Animation*)(*state);
    
    set_duration(panim, 2);
	assert_int_equal(2, get_duration(panim));
    set_duration(panim, 1);
	assert_int_equal(1, get_duration(panim));
}

static void test_set_width(void **state) {
    Animation* panim=(Animation*)(*state);
    
    set_width(panim, 32);
	assert_int_equal(32, get_width(panim));
    set_width(panim, 16);
	assert_int_equal(16, get_width(panim));
}

static void test_set_height(void **state) {
    Animation* panim=(Animation*)(*state);
    
    set_height(panim, 32);
	assert_int_equal(32, get_height(panim));
    set_height(panim, 16);
	assert_int_equal(16, get_height(panim));
}

static void test_set_start_x(void **state) {
    Animation* panim=(Animation*)(*state);
    
    set_start_x(panim, 66);
	assert_int_equal(66, get_start_x(panim));
    set_start_x(panim, 0);
	assert_int_equal(0, get_start_x(panim));
}

static void test_set_start_y(void **state) {
    Animation* panim=(Animation*)(*state);
    
    set_start_y(panim, 66);
	assert_int_equal(66, get_start_y(panim));
    set_start_y(panim, 0);
	assert_int_equal(0, get_start_y(panim));
}

static void test_next_animation(void **state) {
    Animation* panim=(Animation*)(*state);
    
    next_animation(panim);
    assert_int_equal(1, get_id(panim));
}

static void test_previous_animation(void **state) {
    Animation* panim=(Animation*)(*state);

    previous_animation(panim);
    assert_int_equal(0, get_id(panim));
}

static void test_first_animation(void **state) {
    Animation* panim=(Animation*)(*state);
    
    next_animation(panim);
    first_animation(panim);
    assert_int_equal(0, get_id(panim));
}

static void test_last_animation(void **state) {
    Animation* panim=(Animation*)(*state);
    
    last_animation(panim);//3
    assert_int_equal(3, get_id(panim));
}

static void test_modulo_navigation_animation(void **state) {
    Animation* panim=(Animation*)(*state);
    
    last_animation(panim);//3
    next_animation(panim);//0
    assert_int_equal(0, get_id(panim));
    previous_animation(panim);//3
    assert_int_equal(3, get_id(panim));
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
