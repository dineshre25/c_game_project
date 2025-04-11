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
    assert_int_equal(m->height, 100);
    assert_int_equal(m->width, 100);
    assert_int_equal(m->nb_sprites, 0);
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

static void test_load_map(void **state) {

    // load_map
    char * filename = "resources/levels/map1_test.txt";
    FILE * ptr_fic = fopen(filename, "r");
    Map * m = load_map(filename);

    assert_non_null(m);
    assert_int_equal(m->width, 100);
    assert_int_equal(m->height, 100);
    assert_string_equal(m->background_image, "backgroundimage");

    int x=m->width/BLOCK_SIZE;
    int y=m->height/BLOCK_SIZE;
    int i,j;

    // Jump the 3 lines of size and image description
    char line[256];
    for (i = 0; i < 3; i++) {
        fgets(line, sizeof(line), ptr_fic);
    }

    for(j = 0; j < y; j++) {
        for(i = 0; i < x; i++) {
            int temp;
            fscanf(ptr_fic, "%d", &temp);
            assert_int_equal(m->map_matrix[i][j], temp);
        }
    }

    fclose(ptr_fic);

    // init_block_list
    assert_int_equal(m->nb_blocks, 120);

    // generate_blocks
    int h = 0;
    for(j=0; j<m->height/BLOCK_SIZE; j++){
        for(i=0; i<m->width/BLOCK_SIZE; i++){
            if(m->map_matrix[i][j]!=0){
                assert_int_equal(m->blocks[h].blocktype, m->map_matrix[i][j]); // generate_block has been already test
                h++;
            }
        }
    }
    free_map(m);

    load_map(NULL);
}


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
    assert_string_equal(buffer, "11111111111111111111\n");
    for(i = 0; i < 4; i++) {
        fgets(buffer, sizeof(buffer), output);
        assert_string_equal(buffer, "                    \n");
    }
    for(i = 0; i < 2; i++) {
        fgets(buffer, sizeof(buffer), output);
        assert_string_equal(buffer, "11111111111111111111\n");
    }
    for(i = 0; i < 6; i++) {
        fgets(buffer, sizeof(buffer), output);
        assert_string_equal(buffer, "                    \n");
    }
    for(i = 0; i < 2; i++) {
        fgets(buffer, sizeof(buffer), output);
        assert_string_equal(buffer, "11111111111111111111\n");
    }
    for(i = 0; i < 4; i++) {
        fgets(buffer, sizeof(buffer), output);
        assert_string_equal(buffer, "                    \n");
    }
    fgets(buffer, sizeof(buffer), output);
    assert_string_equal(buffer, "11111111111111111111\n");

    free_map(m);
}

static void test_free_map(void **state) {
    Map * m = (Map *)(*state);
    free_map(m);
}


static int teardown_group_map(void **state) {
    Map * m = (Map *)(*state);
    free_map(m);
    return 0;
}

#endif //MAP_TEST_H
