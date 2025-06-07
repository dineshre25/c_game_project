
#ifndef MAPCOIN_TEST_H
#define MAPCOIN_TEST_H


#include <stdint.h>
#include <stdlib.h>
#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <cmocka.h>
#include <float.h>

#include "../core/Map.h"


int rand(void) {
    return mock_type(int);  // Controlled by will_return()
}

static void test_generate_coins(void **state) {
    Map *m = load_map("./resources/levels/map_test.txt");
    assert_non_null(m);
    
    // Mock the random function to always return 0
    will_return(rand, 1);
    
    generate_coins(m);
    
    // Check if coins are generated correctly
    
    
    assert_int_equal(m->blocks[1][1]->blocktype, Gold); // Check if a coin is generated at (1, 1)
    
    free_map(m);
}