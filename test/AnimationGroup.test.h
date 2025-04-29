//
// Created by Eliott N
//


#ifndef ANIMATION_GROUP_TEST_H_
#define ANIMATION_GROUP_TEST_H_

#include <stdlib.h>
#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <cmocka.h>

//#include "../core/Game_info.h"
#include "../core/AnimationGroup.h"



// Group Setup
static int setup_group_animation_group(void **state){
	printf("\nsetup_group_animation_group\n");
	float info[][7]={
        {16, 16, 1, 4, 1, 0, 0}
    };
    
    AnimationGroup* panim_group=new_animation_group("../resources/animation/16x/", info, 3);
    
    *state=panim_group;
    
    return 0;
}


static void test_get_filename_animation_group(void **state) {
	// Test if created correctly.
    AnimationGroup* panim_group=(AnimationGroup*)(*state);
    
    assert_string_equal("../resources/animation/16x/", get_filename_animation_group(panim_group));
}

static void test_get_nb_animations(void **state) {
	// Test if created correctly.
    AnimationGroup* panim_group=(AnimationGroup*)(*state);
    
    assert_int_equal(3, get_nb_animations(panim_group));
}

static void test_get_id_active(void **state) {
	// Test if created correctly.
    AnimationGroup* panim_group=(AnimationGroup*)(*state);
    
    assert_int_equal(0, get_id_active(panim_group));
}

static void test_get_dt_animation_group(void **state) {
	// Test if created correctly.
    AnimationGroup* panim_group=(AnimationGroup*)(*state);
    
    assert_float_equal(0, get_dt_animation_group(panim_group), 0.00001);
}

static void test_set_filename_animation_group(void **state) {
	// Test setters.
    AnimationGroup* panim_group=(AnimationGroup*)(*state);
    
	set_filename_animation_group(panim_group, "Toto");
    assert_string_equal("Toto", get_filename_animation_group(panim_group));
	set_filename_animation_group(panim_group, "../resources/animation/16x/");//Reset
    assert_string_equal("../resources/animation/16x/", get_filename_animation_group(panim_group));
}

static void test_set_id_active(void **state) {
	// Test setters.
    AnimationGroup* panim_group=(AnimationGroup*)(*state);
    
	set_id_active(panim_group, 1);
    assert_int_equal(1, get_id_active(panim_group));
	set_id_active(panim_group, 0);//Reset
    assert_int_equal(0, get_id_active(panim_group));
}

/*static void test_navigation_frames_animation_group(void **state) {
    ;
}*/


static int teardown_group_animation_group(void **state) {
	printf("\nteardown_group_animation_group\n");
    AnimationGroup* panim_group=(AnimationGroup*)(*state);
    
    free_animation_group(panim_group);
    
    return 0;
}

#endif /* ANIMATION_GROUP_TEST_H_ */

