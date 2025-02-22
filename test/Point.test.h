//
// Created by Eliott N
//

#ifndef POINT_TEST_H_
#define POINT_TEST_H_

#include <stdlib.h>
#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <cmocka.h>

#include "../core/Point.h"


//static int setup_point(void **state);                     // Tries initializing a point at (0,0)
//static void test_init_at_origin(void **state) {     // Tests if the init was successfull
//static int teardown_point(void **state);                        // Free used variables



static int setup_group_point(void **state) {
    Point* ppoint=init_at_origin();
    *state=ppoint;
    return 0;
}


static void test_init_at_origin(void **state) {
    Point* ppoint=(Point*)(*state);
    assert_int_equal(0, get_x(ppoint));
    assert_int_equal(0, get_y(ppoint));
}


static int teardown_group_point(void **state) {
    if ((*state)!=NULL) {
        free(*state);
    }
    return 0;
}


#endif
