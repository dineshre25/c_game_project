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

#include "../core/Level.h"



// Group Setup
static int setup_group_animation(void **state) {
	printf("\nsetup_group_level\n");
	
    Level* plevel=new_level_default();
    
    *state=plevel;
    
    return 0;
}



static void test_get_filename_animation(void **state) {
	// Test if created correctly.
    Level* plevel=(Level*)(*state);
    
    assert_string_equal("../resources/animation/16x/", get_filename_animation(panim));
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
