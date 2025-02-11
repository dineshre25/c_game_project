//
// Created by Eliott N
//


#include <stdlib.h>
#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <cmocka.h>

#include "../core/Animation.h"


static int setup_animation(void **state);                     	// Tries initializing an animation
static void test_navigation_frames(void **state) {     			// Tests
static int teardown(void **state);								// Free used variables




static int setup_animation(void **state){
    Animation* panim=new_animation("../resources/animation/16x/");
    *state=panim;
}


static void test_navigation_frames(void **state) {
    Animation* panim=(Animation*)(*state);
    assert_int_equal(0, get_X_point(ppoint));
    assert_int_equal(0, get_Y_point(ppoint));
}


static int teardown(void **state) {
    if ((*state)!=NULL) {
        free(*state);
    }
    return 0;
}
