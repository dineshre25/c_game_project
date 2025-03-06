
#ifndef MAIN_TEST_C_
#define MAIN_TEST_C_

#include <stdint.h>
#include <limits.h>
#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <cmocka.h>

#include "Point.test.h"
#include "Hitbox.test.h"
#include "Animation.test.h"
#include "AnimationGroup.test.h"
#include "Block.test.h"
#include "Map.test.h"



int main()
{
	const struct CMUnitTest tests_group_point[] = {
		cmocka_unit_test_setup_teardown(test_init_at_origin, setup_group_point, teardown_group_point),
		cmocka_unit_test(test_init_point),
		cmocka_unit_test_setup(test_free_point, setup_group_point),
		cmocka_unit_test_setup_teardown(test_create_copy, setup_group_point, teardown_group_point),
		cmocka_unit_test_setup_teardown(test_copy_point, setup_group_point, teardown_group_point),

		cmocka_unit_test_setup_teardown(test_getters_setters_point, setup_group_point, teardown_group_point),

		cmocka_unit_test_setup_teardown(test_all_distance, setup_group_point, teardown_group_point),
		cmocka_unit_test_setup_teardown(test_translate, setup_group_point, teardown_group_point),
		cmocka_unit_test(test_scale_point),
	};

	const struct CMUnitTest tests_group_hitbox[] = {
		cmocka_unit_test(test_init_hitbox),
		cmocka_unit_test_setup(test_free_hitbox, setup_group_hitbox),
		cmocka_unit_test_setup_teardown(test_getters_setters_hitbox, setup_group_hitbox, teardown_group_hitbox),
		cmocka_unit_test_setup_teardown(test_copy_hitbox, setup_group_hitbox, teardown_group_hitbox),
		cmocka_unit_test_setup_teardown(test_collisions_hitbox, setup_group_hitbox, teardown_group_hitbox),
	};
	
	const struct CMUnitTest tests_group_block[] = {
		cmocka_unit_test(test_init_block),
		cmocka_unit_test_setup_teardown(test_set_point_block, setup_group_block, teardown_group_block),
		cmocka_unit_test_setup(test_free_block, setup_group_block),
		cmocka_unit_test_setup_teardown(test_generate_block, setup_group_block, teardown_group_block),
	};

	const struct CMUnitTest tests_group_map[] = {
		cmocka_unit_test(test_init_map),
		cmocka_unit_test_setup_teardown(test_set_map_image, setup_group_map, teardown_group_map),
		cmocka_unit_test(test_load_map),
		cmocka_unit_test(test_print_map),
		cmocka_unit_test_setup(test_free_map, setup_group_map),
	};
	
	const struct CMUnitTest tests_group_animation[] = {
		cmocka_unit_test(test_getters_setters_animation),
		cmocka_unit_test(test_navigation_frames_animation),
	};

	const struct CMUnitTest tests_group_animation_group[] = {
		cmocka_unit_test(test_getters_setters_animation_group),
		cmocka_unit_test(test_navigation_frames_animation_group),
	};

	return cmocka_run_group_tests(tests_group_point, NULL, NULL)
		+ cmocka_run_group_tests(tests_group_animation, setup_group_animation, teardown_group_animation)
		+ cmocka_run_group_tests(tests_group_animation_group, setup_group_animation_group, teardown_group_animation_group)
		+ cmocka_run_group_tests(tests_group_hitbox, NULL, NULL)
		+ cmocka_run_group_tests(tests_group_block, NULL, NULL)
		+ cmocka_run_group_tests(tests_group_map, NULL, NULL);
}


#endif
