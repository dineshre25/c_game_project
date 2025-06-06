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

// Constructors / destructors

static void test_init_at_origin(void **state) {
    Point* ppoint=(Point*)(*state);
    assert_int_equal(0, ppoint->x);
    assert_int_equal(0, ppoint->y);
}

static void test_init_point(void **state) {
    Point *p = init_point(1.0, 2.0);
    assert_non_null(p);
    assert_float_equal(p->x, 1.0, 0.001);
    assert_float_equal(p->y, 2.0, 0.001);
    free(p);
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
    assert_float_equal(ppoint->x, ppoint->y, 0.001);
    assert_float_equal(pp->x, pp->y, 0.001);

    Point *pq = create_copy(NULL);   // test if pointer null
    assert_null(pq);
}

static void test_copy_point(void **state) {
    Point* ppoint=(Point*)(*state);
    Point* pdst = init_at_origin();
    assert_non_null(pdst);

    int test_result = copy_point(ppoint, pdst);
    assert_float_equal(ppoint->x, pdst->x, 0.001);
    assert_float_equal(ppoint->y, pdst->y, 0.001);
    assert_int_equal(test_result, 0);

    test_result = copy_point(NULL, pdst);
    assert_int_equal(test_result, -1);

    test_result = copy_point(ppoint, NULL);
    assert_int_equal(test_result, -1);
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
    assert_float_equal(ppoint->x, 1.0, 0.001);
    assert_float_equal(ppoint->y, 2.0, 0.001);

    translate(NULL, 1.0, 2.0);
}

static void test_scale_point(void **state) {
    Point* ppoint = init_point(1.0, 2.0);
    scale_point(ppoint, 2.0);
    assert_float_equal(ppoint->x, 2.0, 0.001);
    assert_float_equal(ppoint->y, 4.0, 0.001);

    scale_point(NULL, 2.0);
}

static void test_add_point(void **state) {
    Point * p1 = (Point *)(*state);
    Point * p2 = init_at_origin();
    assert_non_null(p1);
    assert_non_null(p2);
    Point* p3 = add(p1, p2);
    assert_float_equal(p3->x, p1->x + p2->x, 0.001);
    assert_float_equal(p3->y, p1->y + p2->y, 0.001);
    Point* p4 = add(NULL, NULL);
    assert_null(p4);
    free(p2);
    free(p3);
}

static void test_sub_point(void **state) {
    Point * p1 = (Point *)(*state);
    Point * p2 = init_at_origin();
    assert_non_null(p1);
    assert_non_null(p2);
    Point* p3 = substract(p1, p2);
    assert_float_equal(p3->x, p1->x - p2->x, 0.001);
    assert_float_equal(p3->y, p1->y - p2->y, 0.001);
    Point* p4 = substract(NULL, NULL);
    assert_null(p4);
    free(p2);
    free(p3);
}

static int teardown_group_point(void **state) {
	printf("\nteardown_group_point\n");
    if ((*state)!=NULL) {
        free(*state);
    }
    return 0;
}


#endif
