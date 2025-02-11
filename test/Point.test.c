//
// Created by Eliott N
//


#include <stdlib.h>
#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <cmocka.h>

#include "../core/Point.h"


static int setup_point(void **state);                     // Tries initializing a point at (0,0)
static void test_init_at_origin(void **state) {     // Tests if the init was successfull
static int teardown(void **state);                        // Free used variables




static int setup_point(void **state){
    Point* ppoint=init_at_origin();
    *state=ppoint;
}


static void test_init_point_at_origin(void **state) {
    Point* ppoint=(Point*)(*state);
    assert_int_equal(0, get_X_point(ppoint));
    assert_int_equal(0, get_Y_point(ppoint));
}


static int teardown(void **state) {
    if ((*state)!=NULL) {
        free(*state);
    }
    return 0;
}
