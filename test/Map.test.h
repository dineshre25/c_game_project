//
// Created by parallels on 3/4/25.
//

#ifndef MAP_TEST_H
#define MAP_TEST_H

#include "../core/Map.h"

static int setup_group_map(void **state) {
    char * path_image = "/test";
    Map * m = init_map(100, 100, path_image);
    (*state) = m;
    return 0;
}

static void test_init_map(void **state) {
    char * path_image = "/test";
    Map * m = init_map(100, 100, path_image);
    assert_non_null(m);
    assert_float_equal(m->height, 100, 0.001);
    assert_float_equal(m->width, 100, 0.001);
    assert_int_equal(m->nb_blocks, 0);
    assert_string_equal(m->background_image, path_image);
    assert_non_null(m->map_matrix);

    int math=m->height/BLOCK_SIZE;
    int matw=m->width/BLOCK_SIZE;

    int i, j = 0;
    for(i = 0; i < matw; i++) {
        assert_non_null(m->map_matrix[i]);
        for(j = 0; j < math; j++) {
            assert_int_equal(m->map_matrix[i][j], 0);
        }
    }

    free_map(m);
}

static void test_set_map_image(void **state) {
    Map * m = (Map *)(*state);
    char * path = "/image";
    set_map_image(m, path);
    assert_string_equal(m->background_image, path);
}

static int teardown_group_map(void **state) {
    Map * m = (Map *)(*state);
    free_map(m);
    return 0;
}

#endif //MAP_TEST_H
