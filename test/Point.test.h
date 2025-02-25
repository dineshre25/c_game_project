//
// Created by Eliott N
//

#ifndef POINT_TEST_H_
#define POINT_TEST_H_

#include <stdint.h>
#include <stdlib.h>
#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <cmocka.h>
#include <float.h>


#include "../core/Point.h"
#include "../core/Point.h"


//static int setup_point(void **state);                     // Tries initializing a point at (0,0)
//static void test_init_at_origin(void **state) {     // Tests if the init was successfull
//static int teardown_point(void **state);                        // Free used variables



static int setup_group_point(void **state) {
    Point* ppoint=init_at_origin();
    *state=ppoint;
    return 0;
}

/*
static void* __wrap_malloc(size_t size) {      // wrap for all malloc failures
    return mock_type(void *);
}
*/

static void test_init_at_origin(void **state) {
    Point* ppoint=(Point*)(*state);
    assert_int_equal(0, get_x(ppoint));
    assert_int_equal(0, get_y(ppoint));
}

static void test_init_point(void **state) {
    Point *p = init_point(1.0, 2.0);
    assert_non_null(p);
    assert_double_equal(get_x(p), 1.0, 0.001);
    assert_double_equal(get_y(p), 2.0, 0.001);
    free(p);

    /*
    will_return(__wrap_malloc, NULL);   // test if malloc failure
    Point *q = init_point(1.0, 2.0);
    assert_null(q);
    */
}

static void test_free_point(void **state) {
    Point* ppoint=(Point*)(*state);
    free_point(ppoint);     // test if ppoint not null
    free_point(NULL);       // test if ppoint null
}


static void test_getters_setters_point(void **state) {
    Point* ppoint=(Point*)(*state);

    assert_double_equal(FLT_MAX, get_x(NULL), 0.001);   // test get_x with null pointeur
    assert_double_equal(get_x(ppoint), 0, 0.001);       // test get_x with ppoint

    assert_double_equal(FLT_MAX, get_y(NULL), 0.001);   // test get_y with null pointeur
    assert_double_equal(get_y(ppoint), 0, 0.001);       // test get_y with ppoint

    set_to(ppoint, 1.0, 1.0);
    assert_double_equal(get_x(ppoint), 1.0, 0.001);
    assert_double_equal(get_y(ppoint), 1.0, 0.001);

    set_to(NULL, 1.0, 1.0);
}


static int teardown_group_point(void **state) {
    if ((*state)!=NULL) {
        free(*state);
    }
    return 0;
}


#endif
