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

static void test_get_active(void **state) {
	AnimationGroup* panim_group=(AnimationGroup*)(*state);

	Animation* panim = get_active(panim_group);
	Animation* panim2 = get_active(NULL);
	assert_null(panim2);
}

static void test_set_id_active(void **state) {
	// Test setters.
    AnimationGroup* panim_group=(AnimationGroup*)(*state);
    
	set_id_active(panim_group, 1);
    assert_int_equal(1, panim_group->id_active);
	set_id_active(panim_group, 0);//Reset
    assert_int_equal(0, panim_group->id_active);
	set_id_active(panim_group, 100);
	//assert_int_equal(panim_group->id_active, panim_group->nb_animations-1);
}

static void test_add_dt_animation_group(void **state) {
	AnimationGroup* panim_group=(AnimationGroup*)(*state);

	add_dt_animation_group(panim_group, 1.0);
	add_dt_animation_group(NULL, 1.0);
}



static int teardown_group_animation_group(void **state) {
	printf("\nteardown_group_animation_group\n");
    AnimationGroup* panim_group=(AnimationGroup*)(*state);
    
    free_animation_group(panim_group);
    
    return 0;
}

#endif /* ANIMATION_GROUP_TEST_H_ */

