//
// Created by parallels on 3/4/25.
//

#ifndef MAP_TEST_H
#define MAP_TEST_H

#include <stdint.h>
#include <stdlib.h>
#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <cmocka.h>
#include <float.h>

//#include "../core/Game_info.h"
#include "../core/Map.h"
#include "../view/display.h"

static int setup_group_map(void **state) {
    char * path_image = "test";
    Map * m = init_map(10, 10, path_image);
    (*state) = m;
    return 0;
}

static void test_init_map_default(void **state) {
    char * path_image = "test";
    Map * m = init_map_default();
    assert_non_null(m);
    assert_int_equal(m->height, 10);
    assert_int_equal(m->width, 10);
    assert_int_equal(m->nb_sprites, 0);
    assert_string_equal(m->background_image, path_image);
    assert_non_null(m->blocks);

    int math=m->height/BLOCK_SIZE;
    int matw=m->width/BLOCK_SIZE;

    int i, j = 0;
    for(i = 0; i < matw; i++) {
        assert_non_null(m->blocks[i]);
        for(j = 0; j < math; j++) {
            assert_null(m->blocks[i][j]);
        }
    }
    assert_int_equal(sizeof(m->blocks), sizeof(Block*)*matw);

    free_map(m);
}

static void test_init_map(void **state) {
    char * path_image = "test";
    Map * m = init_map(10, 10, path_image);
    assert_non_null(m);
    assert_int_equal(m->height, 10);
    assert_int_equal(m->width, 10);
    assert_int_equal(m->nb_sprites, 0);
    assert_string_equal(m->background_image, path_image);
    assert_non_null(m->blocks);

    int math=m->height/BLOCK_SIZE;
    int matw=m->width/BLOCK_SIZE;

    int i, j = 0;
    for(i = 0; i < matw; i++) {
        assert_non_null(m->blocks[i]);
        for(j = 0; j < math; j++) {
            assert_int_equal(m->blocks[i][j], 0);
        }
    }
    assert_int_equal(sizeof(m->blocks),sizeof(Block*)*matw);

    free_map(m);
}

static void test_set_map_image(void **state) {
    Map * m = (Map *)(*state);
    char * path = "/image";
    set_map_image(m, path);
    assert_string_equal(m->background_image, path);
}

static void test_load_map(void **state) {

    char * filename = "resources/levels/map_test.txt";
    // load_map
    sfVideoMode mode = {1000, 600, 32};
    sfRenderWindow *window = sfRenderWindow_create (mode,"Window",sfDefaultStyle,NULL);

    Map *m=load_map(filename, window);

    assert_non_null(m);
    assert_int_equal(m->width, 10);
    assert_int_equal(m->height, 10);
    assert_string_equal(m->background_image, "backgroundimage");
    assert_int_equal(m->nb_sprites, 4);

    assert_int_equal(m->blocks[0][0]->blocktype, 1);
    assert_int_equal(m->blocks[1][0]->blocktype, 2);
    assert_int_equal(m->blocks[0][1]->blocktype, 3);
    assert_null(m->blocks[1][1]);
    assert_non_null(m->sprites[0]);
    assert_non_null(m->sprites[1]);

    //coordinates test pending


    //(*state)=m;
    free_map(m);
    destroy_Window(window);;

}

/*
static void test_print_map(void **state) {
    char * filename = "resources/levels/map1_test.txt";
    FILE * ptr_fic = fopen(filename, "r");
    Map * m = load_map(filename);
    fclose(ptr_fic);

    FILE * output = freopen("test/test_print_map.log", "w", stdout);
    print_map(m);
    fclose(output);

    output = fopen("test/test_print_map.log", "r");
    char buffer[256];
    int i;
    fgets(buffer, sizeof(buffer), output);
    assert_string_equal(buffer, "backgroundimage\n");
    fgets(buffer, sizeof(buffer), output);
    assert_string_equal(buffer, "12\n");
    fgets(buffer, sizeof(buffer), output);
    assert_string_equal(buffer, "30\n");

}
*/

static void test_free_map(void **state) {
    Map * m = init_map(10, 10, "test");
    free_map(m);
}


static int teardown_group_map(void **state) {
    Map * m = (Map *)(*state);
    free_map(m);
    return 0;
}

#endif //MAP_TEST_H
