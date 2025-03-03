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

#include "../core/AnimationGroup.h"




static int setup_animation(void **state){
	float info[6]={16,16,0,0,0,1};
    Animation* panim=new_animation("../resources/animation/16x/", info);
    *state=panim;
}


static void test_navigation_frames(void **state) {
    Animation* panim=(Animation*)(*state);
    //assert_int_equal(0, get_X_point(ppoint));
    //assert_int_equal(0, get_Y_point(ppoint));
}


static int teardown(void **state) {
    if ((*state)!=NULL) {
        free(*state);
    }
    return 0;
}

#endif /* ANIMATION_GROUP_TEST_H_ */

