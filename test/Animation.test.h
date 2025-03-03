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

#include "../core/Animation.h"




static int setup_group_animation(void **state) {
	float info[7]={16,16,0,0,1,4,1};
    Animation* panim=new_animation("../resources/animation/16x/", info);
    *state=panim;
    return 0;
}


static void test_getters_setters_animation(void **state) {
	// Test if created correctly.
    Animation* panim=(Animation*)(*state);
    assert_string_equal("../resources/animation/16x/", get_filename_animation(panim));
    assert_int_equal(0, get_id(panim));
    assert_int_equal(4, get_nb_sprites(panim));
	assert_int_equal(1, get_duration(panim));
	assert_int_equal(16, get_width(panim));
	assert_int_equal(16, get_height(panim));
	assert_int_equal(0, get_start_x(panim));
	assert_int_equal(0, get_start_y(panim));
	assert_int_equal(1, get_scale(panim));
	
	// Test setters.
	set_filename_animation(panim, "Toto");
    assert_string_equal("Toto", get_filename_animation(panim));
	set_filename_animation(panim, "../resources/animation/16x/");//Reset
	
	set_id(panim, 1);
    assert_int_equal(1, get_id(panim));
	set_id(panim, 0);//Reset
    
    set_nb_sprites(panim, 6);
    assert_int_equal(6, get_nb_sprites(panim));
    set_nb_sprites(panim, -6);
    assert_int_not_equal(-6, get_nb_sprites(panim));
    set_nb_sprites(panim, 4);
    
    set_duration(panim, 2);
	assert_int_equal(2, get_duration(panim));
    set_duration(panim, 1);
    
    set_width(panim, 32);
	assert_int_equal(32, get_width(panim));
    set_width(panim, 16);
    
    set_height(panim, 32);
	assert_int_equal(32, get_height(panim));
    set_height(panim, 16);
    
    set_start_x(panim, 66);
	assert_int_equal(66, get_start_x(panim));
    set_start_x(panim, 0);
    
    set_start_y(panim, 66);
	assert_int_equal(66, get_start_y(panim));
    set_start_y(panim, 0);
}

static void test_navigation_frames_animation(void **state) {
    Animation* panim=(Animation*)(*state);
    
    next_animation(panim);
    assert_int_equal(1, get_id(panim));

    previous_animation(panim);
    assert_int_equal(0, get_id(panim));

    next_animation(panim);
    first_animation(panim);
    assert_int_equal(0, get_id(panim));

    last_animation(panim);//3
    next_animation(panim);//0
    assert_int_equal(0, get_id(panim));
    previous_animation(panim);//3
    assert_int_equal(3, get_id(panim));
}

/*static void test_navigation_frames(void **state) {
    Animation* panim=(Animation*)(*state);

    next_animation(panim);
    assert_int_equal(1, get_id(panim));

    previous_animation(panim);
    assert_int_equal(0, get_id(panim));

    next_animation(panim);
    first_animation(panim);
    assert_int_equal(0, get_id(panim));

    last_animation(panim);//3
    next_animation(panim);//0
    assert_int_equal(0, get_id(panim));
    previous_animation(panim);//3
    assert_int_equal(3, get_id(panim));
}
*/

static int teardown_group_animation(void **state) {
    Animation* panim=(Animation*)(*state);
    // Suppress the animation
    free_animation(panim);
    return 0;
}

#endif /* ANIMATION_TEST_H_ */
