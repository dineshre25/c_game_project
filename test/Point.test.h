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

//#include "../core/Game_info.h"
#include "../core/Point.h"


static int setup_group_point(void **state) {
	printf("\nsetup_group_point\n");
    Point* ppoint=init_at_origin();
    *state=ppoint;
    return 0;
}

/*
static void* __wrap_malloc(size_t size) {      // wrap for all malloc failures
    return mock_type(void *);
}
*/

// Constructors / destructors

static void test_init_at_origin(void **state) {
    Point* ppoint=(Point*)(*state);
    assert_int_equal(0, get_x(ppoint));
    assert_int_equal(0, get_y(ppoint));
}

static void test_init_point(void **state) {
    Point *p = init_point(1.0, 2.0);
    assert_non_null(p);
    assert_float_equal(get_x(p), 1.0, 0.001);
    assert_float_equal(get_y(p), 2.0, 0.001);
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

static void test_create_copy(void **state) {
    Point* ppoint=(Point*)(*state);
    Point *pp = create_copy(ppoint);
    assert_non_null(pp);
    assert_float_equal(get_x(pp), get_y(ppoint), 0.001);
    assert_float_equal(get_y(pp), get_y(ppoint), 0.001);

    Point *pq = create_copy(NULL);   // test if pointer null
    assert_null(pq);
}

static void test_copy_point(void **state) {
    Point* ppoint=(Point*)(*state);
    Point* pdst = init_at_origin();
    assert_non_null(pdst);

    int test_result = copy_point(ppoint, pdst);
    assert_float_equal(get_x(ppoint), get_x(pdst), 0.001);
    assert_float_equal(get_y(ppoint), get_y(pdst), 0.001);
    assert_int_equal(test_result, 0);

    test_result = copy_point(NULL, pdst);
    assert_int_equal(test_result, -1);

    test_result = copy_point(ppoint, NULL);
    assert_int_equal(test_result, -1);
}

// getters / setters

static void test_getters_setters_point(void **state) {
    Point* ppoint=(Point*)(*state);

    assert_float_equal(FLT_MAX, get_x(NULL), 0.001);   // test get_x with null pointeur
    assert_float_equal(get_x(ppoint), 0, 0.001);       // test get_x with ppoint

    assert_float_equal(FLT_MAX, get_y(NULL), 0.001);   // test get_y with null pointeur
    assert_float_equal(get_y(ppoint), 0, 0.001);       // test get_y with ppoint

    set_to(ppoint, 1.0, 1.0);
    assert_float_equal(get_x(ppoint), 1.0, 0.001);
    assert_float_equal(get_y(ppoint), 1.0, 0.001);

    set_to(NULL, 1.0, 1.0);
}


// Methods

static void test_all_distance(void **state) {
    Point* ppoint=(Point*)(*state);
    Point* pp = init_point(1.0, 2.0);

    // test distance_x
    assert_float_equal(distance_x(ppoint, pp), 1.0, 0.001);
    assert_float_equal(distance_x(NULL, ppoint), -1, 0.001);

    //test distance_y
    assert_float_equal(distance_y(ppoint, pp), 2.0, 0.001);
    assert_float_equal(distance_y(NULL, ppoint), -1, 0.001);

    //test distance
    assert_float_equal(distance(ppoint, pp), 2.236, 0.001);
    assert_float_equal(distance(NULL, ppoint), -1, 0.001);
}

static void test_translate(void **state) {
    Point* ppoint=(Point*)(*state);
    translate(ppoint, 1.0, 2.0);
    assert_float_equal(get_x(ppoint), 1.0, 0.001);
    assert_float_equal(get_y(ppoint), 2.0, 0.001);

    translate(NULL, 1.0, 2.0);
}

static void test_scale_point(void **state) {
    Point* ppoint = init_point(1.0, 2.0);
    scale_point(ppoint, 2.0);
    assert_float_equal(get_x(ppoint), 2.0, 0.001);
    assert_float_equal(get_y(ppoint), 4.0, 0.001);

    scale_point(NULL, 2.0);
}

static int teardown_group_point(void **state) {
	printf("\nteardown_group_point\n");
    if ((*state)!=NULL) {
        free(*state);
    }
    return 0;
}


#endif
