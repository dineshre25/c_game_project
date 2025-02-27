//
// Created by parallels on 2/26/25.
//

#ifndef HITBOX_TEST_H
#define HITBOX_TEST_H

#include <stdint.h>
#include <stdlib.h>
#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <cmocka.h>
#include <float.h>

#include "../core/Hitbox.h"


static int setup_group_hitbox(void **state) {
    Point * point = init_point(1.0, 2.0);
    Hitbox * hitbox = init_hitbox(point, 4.0, 3.0);
    *state = hitbox;
    return 0;
}

// Constructors / Destructors

static void test_init_hitbox(void **state) {
    Hitbox *h1 = init_hitbox(NULL, 3.0, 4.0);
    assert_null(h1);

    Point *point = init_point(1.0, 2.0);
    assert_non_null(point);
    assert_double_equal(point->x, 1.0, 0.001);
    assert_double_equal(point->y, 2.0, 0.001);

    Hitbox *h2 = init_hitbox(point, 4.0, 3.0);
    assert_non_null(h2);
    assert_ptr_equal(h2->point, point);
    assert_double_equal(h2->point->x, 1.0, 0.001);
    assert_double_equal(h2->point->y, 2.0, 0.001);
    assert_double_equal(h2->width, 4.0, 0.001);
    assert_double_equal(h2->heigth, 3.0, 0.001);

    free(h2);
    free_point(point);
}

static void test_free_hitbox(void **state) {
    Hitbox * hitbox = (Hitbox*)(*state);
    assert_non_null(hitbox);
    free_hitbox(NULL);
    free_hitbox(hitbox);
}



// Getters / Setters




/*
static int teardown_group_hitbox(void **state) {
    free_hitbox(*state);
    return 0;
}
*/

#endif //HITBOX_TEST_H
