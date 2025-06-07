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

void generate_coins(Map * map) {
    // Mock version — does nothing
    (void)map; // Suppress unused parameter warning
}

int rand(void) {
    return mock_type(int);  // Controlled by will_return()
}


static void setup_group_map(void **state) {
    char * path_image = "test";
    Map * m = (Map *)malloc(sizeof(Map));
    m->background_image = (char *)malloc(sizeof(char) * SIZEMAX);
    strcpy(m->background_image, "test");
    m->width = 10;
    m->height = 10;
    m->nb_blocks = 0;
    m->blocks = (Block ***)malloc(sizeof(Block **) * (m->width / BLOCK_SIZE));
    int i, j;
    for (i = 0; i < m->width / BLOCK_SIZE; i++) {
        m->blocks[i] = (Block **)malloc(sizeof(Block *) * (m->height / BLOCK_SIZE));
        for (j = 0; j < m->height / BLOCK_SIZE; j++) {
            m->blocks[i][j] = NULL;
        }
    }
    m->direction = 0; // Default direction is 0 (left)
    m->start = NULL;
    m->finish = NULL;
    (*state) = m;
    return;
}

static void test_init_map(void **state) {
    char * path_image = "test";
    Map * m = init_map(10, 10, path_image);
    assert_non_null(m);
    assert_int_equal(m->height, 10);
    assert_int_equal(m->width, 10);
    assert_int_equal(m->nb_blocks, 0);
    assert_string_equal(m->background_image, path_image);
    assert_non_null(m->blocks);
    assert_int_equal(m->direction, 0); // Default direction is 0 (left)
    assert_null(m->start);
    assert_null(m->finish);

    int math=m->height/BLOCK_SIZE;
    int matw=m->width/BLOCK_SIZE;

    int i, j = 0;
    for(i = 0; i < matw; i++) {
        assert_non_null(m->blocks[i]);
        for(j = 0; j < math; j++) {
            assert_null(m->blocks[i][j]);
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

    char * filename = "./resources/levels/map_test.txt";
    // load_map
    
    Map *m=load_map(filename);

    assert_non_null(m);
    assert_int_equal(m->width, 2);
    assert_int_equal(m->height, 2);
    assert_string_equal(m->background_image, "backgroundimage");
    assert_int_equal(m->nb_blocks, 6);

    assert_int_equal(m->blocks[0][0]->blocktype, 8);
    assert_int_equal(m->blocks[0][3]->blocktype, 2);
    assert_int_equal(m->blocks[1][3]->blocktype, 4);
    assert_int_equal(m->blocks[2][0]->blocktype, 3);
    assert_int_equal(m->blocks[2][1]->blocktype, 7);
    assert_int_equal(m->blocks[3][0]->blocktype, 5);
    assert_null(m->blocks[0][1]);
    assert_null(m->blocks[0][2]);
    assert_null(m->blocks[1][0]);
    assert_null(m->blocks[1][1]);
    assert_null(m->blocks[1][2]);
    assert_null(m->blocks[2][2]);
    assert_null(m->blocks[2][3]);  
    assert_null(m->blocks[3][1]);
    assert_null(m->blocks[3][2]);
    assert_null(m->blocks[3][3]);
    assert_int_equal(m->direction, 0); // Default direction is 0 (left)    
    assert_ptr_equal(m->start, m->blocks[2][1]); // Start block
    assert_ptr_equal(m->finish, m->blocks[0][0]); // Finish block
    
    //(*state)=m;
    free_map(m);
    
    //map null pointer
    m = load_map("./resources/levels/map_null.txt");
    assert_null(m); // Ensure that loading a null map returns NULL

}

static void test_map_infinite(void **state) {
    Map * m=NULL;
    Point * p = init_point(0, 0);
    Hitbox * c = init_hitbox(p, 1, 0.5); // Create a hitbox at (1, 1) with width and height of 2
    Map * infinite_map = map_infinite(m, c);
    m = load_map(RandomMapPaths[10]);

    
    assert_non_null(infinite_map);
    assert_int_equal(infinite_map->width, m->width); // Width should remain the same
    assert_int_equal(infinite_map->height, m->height); // Height should double
    assert_string_equal(infinite_map->background_image, m->background_image); // Background image should remain the same
    assert_int_equal(infinite_map->nb_blocks, m->nb_blocks);
    assert_int_equal(infinite_map->direction, m->direction);
    
    will_return(rand, 0); // Mock the random function to always return 0
    infinite_map = map_infinite(infinite_map, c);
    Map * random_map = load_map(RandomMapPaths[0]);
    // Check if the start and finish blocks are correctly set
    assert_float_equal(c->point->y, random_map->height, 0.01); // Hitbox should be moved up by the height of the random map
    assert_non_null(infinite_map);
    assert_int_equal(infinite_map->width, m->width); // Width should remain the same
    assert_int_equal(infinite_map->height, m->height+random_map->height); // Height should double
    assert_int_equal(infinite_map->nb_blocks, m->nb_blocks+ random_map->nb_blocks); // Number of blocks should increase
    assert_int_equal(infinite_map->direction, 1);

    free_hitbox(c);
    free_map(infinite_map);
    free_map(m);
    free_map(random_map);
}


static void test_print_map(void **state) {
    Map * test_map=load_map("./resources/levels/map_test.txt");
    // Redirect stdout to a buffer
    char buffer[256] = {0};
    FILE *original_stdout = stdout;
    FILE *temp = tmpfile();  // Create temp file

    assert_non_null(temp);

    stdout = temp;

    // Call the function
    print_map(test_map);

    // Flush and rewind to read from beginning
    fflush(stdout);
    rewind(temp);
    fread(buffer, 1, sizeof(buffer) - 1, temp);  // Read output into buffer

    // Restore stdout
    stdout = original_stdout;
    fclose(temp);

    // Check the content
    assert_string_equal(buffer, "backgroundimage\n"
                                "8035\n"
                                "0070\n"
                                "0000\n"
                                "2400\n"); // Expected output based on the map_test.txt file
    // Free the map
    free_map(test_map);

}


static void test_free_map(void **state) {
    Map * m = init_map(10, 10, "test");
    free_map(m);
    assert_null(m); // Ensure map is freed
    assert_null(m->blocks); // Ensure blocks are freed  
    assert_null(m->background_image); // Ensure background image is freed
    assert_null(m->start); // Ensure start block is freed
    assert_null(m->finish); // Ensure finish block is freed
}

static void test_free_map_pointer(void **state) {
    Map * m = init_map(10, 10, "test");
    free_map_pointer(m);
    assert_null(m); // Ensure map pointer is freed
    assert_null(m->blocks); // Ensure blocks are freed  
    assert_null(m->background_image); // Ensure background image is freed
    assert_null(m->start); // Ensure start block is freed
    assert_null(m->finish); // Ensure finish block is freed
}

static void test_get_neighbours(void **state) {
    Map * m = load_map("./resources/levels/map_test.txt");
    Point * p = init_point(0, 0);
    Hitbox * hit = init_hitbox(p, 1, 0.5); // Create a hitbox at (1, 1) with width and height of 2
    int nb_neighbours = 0;
    Block ** neighbours = get_neighbours(m, hit, &nb_neighbours);
    
    assert_non_null(neighbours);
    assert_int_equal(nb_neighbours, 5); // Expecting 5 neighbours 
    assert_int_equal(sizeof(neighbours), 5*sizeof(Block*));

    // Check if the neighbours are correct
    assert_int_equal(neighbours[0]->blocktype, Finish); // Top-left corner
    assert_int_equal(neighbours[1]->blocktype, 2); // Top-right corner
    assert_int_equal(neighbours[2]->blocktype, 4); // Bottom-left corner
    assert_int_equal(neighbours[3]->blocktype, 3); // Bottom-right corner
    assert_int_equal(neighbours[4]->blocktype, 7); // Middle block

    free_hitbox(hit);
    free(neighbours);
}

static void test_get_neighbours_collisions(void **state) {
    Map * m = load_map("./resources/levels/map_test.txt");
    Point * p = init_point(0, 0);
    Hitbox * hit = init_hitbox(p, 1, 0.5); // Create a hitbox at (1, 1) with width and height of 2
    uint8_t collisions = get_neighbours_collisions(m, hit);
    
    assert_int_not_equal(collisions, 0); 
    free_hitbox(hit);
    free_map(m);
}

static void test_solve_collisions(void **state) {
    Map * m = load_map("./resources/levels/map_test.txt");
    Point * p = init_point(0, 0);
    Hitbox * hit = init_hitbox(p, 1, 0.5); // Create a hitbox at (1, 1) with width and height of 2
    uint8_t collisions = solve_collisions(m, hit);
    assert_int_not_equal(collisions, 0); 

    free_hitbox(hit);
    free_map(m);
}


static int teardown_group_map(void **state) {
    Map * m = (Map *)(*state);
    free_map(m);
    return 0;
}

#endif //MAP_TEST_H
