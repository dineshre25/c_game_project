//
// Created by Eliott N
//

#ifndef LEVEL_TEST_H_
#define LEVEL_TEST_H_

#include <stdlib.h>
#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <cmocka.h>

#include "../control/Level.h"



// Group Setup
static int setup_group_animation(void **state) {
	printf("\nsetup_group_level\n");
	
    Level* plevel=new_level_default();
    
    *state=plevel;
    
    return 0;
}



static void test_get_fps(void **state) {
	// Test if created correctly.
    Level* plevel=(Level*)(*state);
    
    assert_int_equal(24, get_fps_level(plevel));
}

static void test_set_fps(void **state) {
	// Test if created correctly.
    Level* plevel=(Level*)(*state);

    set_fps_level(plevel, 60);
    assert_int_equal(60, get_fps_level(plevel));
}



// Teardown
static int teardown_group_animation(void **state) {
	printf("\nteardown_group_setup\n");
    Level* plevel=(Level*)(*state);
    
    // Suppress the animation
    free_level(plevel);
    
    return 0;
}


#endif /* LEVEL_TEST_H_ */
