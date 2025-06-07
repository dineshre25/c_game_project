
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
#include "Character.test.h"
<<<<<<< HEAD
#include "Camera.test.h"
#include "Map.test.h"
#include "Mapcoin.test.h"

=======
#include "Block.test.h"
#include "Map.test.h"
>>>>>>> ab83ba5 (push last saveafter all Delete)



int main() {
	// Points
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

	// Hitbox
	const struct CMUnitTest tests_group_hitbox[] = {
		cmocka_unit_test(test_init_null_point_hitbox),
		cmocka_unit_test(test_init_not_null_point_hitbox),
		cmocka_unit_test_setup(test_free_hitbox, setup_group_hitbox),
		cmocka_unit_test_setup_teardown(test_getters_setters_hitbox, setup_group_hitbox, teardown_group_hitbox),
		cmocka_unit_test_setup_teardown(test_copy_hitbox, setup_group_hitbox, teardown_group_hitbox),
		//cmocka_unit_test_setup_teardown(test_collisions_hitbox, setup_group_hitbox, teardown_group_hitbox),
		cmocka_unit_test_setup_teardown(test_find_collision_top_hitbox, setup_group_hitbox, teardown_group_hitbox),
		cmocka_unit_test_setup_teardown(test_find_collision_right_hitbox, setup_group_hitbox, teardown_group_hitbox),
		cmocka_unit_test_setup_teardown(test_find_collision_bottom_hitbox, setup_group_hitbox, teardown_group_hitbox),
		cmocka_unit_test_setup_teardown(test_find_collision_left_hitbox, setup_group_hitbox, teardown_group_hitbox),
	};
	
	// Blocks
	const struct CMUnitTest tests_group_block[] = {
		cmocka_unit_test(test_init_block),
		cmocka_unit_test_setup_teardown(test_get_block_type, setup_group_block, teardown_group_block),
		cmocka_unit_test_setup_teardown(test_set_point_block, setup_group_block, teardown_group_block),
		cmocka_unit_test_setup_teardown(test_get_image_path, setup_group_block, teardown_group_block),
		cmocka_unit_test_setup(test_free_block, setup_group_block),
		cmocka_unit_test(test_generate_block)
	};

<<<<<<< HEAD
	
=======
>>>>>>> ab83ba5 (push last saveafter all Delete)
	// Map
	const struct CMUnitTest tests_group_map[] = {
		cmocka_unit_test(test_init_map),
		cmocka_unit_test_setup_teardown(test_set_map_image, setup_group_map, teardown_group_map),
		cmocka_unit_test(test_load_map),
		cmocka_unit_test(test_map_infinite),
		cmocka_unit_test(test_print_map),
		cmocka_unit_test(test_free_map_pointer),
		cmocka_unit_test(test_get_neighbours),
		cmocka_unit_test(test_get_neighbours_collisions),
		cmocka_unit_test(test_generate_coins),
		cmocka_unit_test(test_solve_collisions),
		cmocka_unit_test(test_get_neighbours_collisions),
		cmocka_unit_test(test_free_map)
	};
	
	// Animation
	const struct CMUnitTest tests_group_animation[] = {
		cmocka_unit_test(test_get_filename_animation),
		cmocka_unit_test(test_get_id),
		cmocka_unit_test(test_get_nb_sprites),
		cmocka_unit_test(test_get_duration),
		cmocka_unit_test(test_get_width),
		cmocka_unit_test(test_get_height),
		cmocka_unit_test(test_get_start_x),
		cmocka_unit_test(test_get_start_y),
		cmocka_unit_test(test_get_scale),
		
		cmocka_unit_test(test_set_filename_animation),
		cmocka_unit_test(test_set_id),
		cmocka_unit_test(test_set_nb_sprites),
		cmocka_unit_test(test_set_duration),
		cmocka_unit_test(test_set_width),
		cmocka_unit_test(test_set_height),
		cmocka_unit_test(test_set_start_x),
		cmocka_unit_test(test_set_start_y),
		cmocka_unit_test(test_next_animation),
		cmocka_unit_test(test_previous_animation),
		cmocka_unit_test(test_first_animation),
		cmocka_unit_test(test_last_animation),
		cmocka_unit_test(test_modulo_navigation_animation),
	};

	// AnimationGroup
	const struct CMUnitTest tests_group_animation_group[] = {
		cmocka_unit_test(test_get_filename_animation_group),
		cmocka_unit_test(test_get_nb_animations),
		cmocka_unit_test(test_get_id_active),
		cmocka_unit_test(test_get_dt_animation_group),
		cmocka_unit_test(test_set_filename_animation_group),
		cmocka_unit_test(test_set_id_active),
		//cmocka_unit_test(),
		//cmocka_unit_test(),
		//cmocka_unit_test(),
		//cmocka_unit_test(),
		//cmocka_unit_test(),
		//cmocka_unit_test(),
		//cmocka_unit_test(),
		//cmocka_unit_test(),
	};
	
	// Character
	const struct CMUnitTest tests_group_character[] = {
		cmocka_unit_test(test_new_character_default),
		cmocka_unit_test(test_new_character),
		cmocka_unit_test(test_get_type),
		cmocka_unit_test(test_get_life),
		cmocka_unit_test(test_get_max_life),
		cmocka_unit_test(test_get_position),
		cmocka_unit_test(test_get_speed),
		cmocka_unit_test(test_get_max_speed),
		cmocka_unit_test(test_get_jump_speed),
		cmocka_unit_test(test_get_acc),
		cmocka_unit_test(test_get_hitbox_character),
		cmocka_unit_test(test_get_animation_group),
		
		cmocka_unit_test(test_set_life),
		cmocka_unit_test(test_set_max_life),
		cmocka_unit_test(test_set_position),
		cmocka_unit_test(test_set_speed),
		cmocka_unit_test(test_set_max_speed),
		
		cmocka_unit_test(test_lose_life),
		cmocka_unit_test(test_move_character),
		cmocka_unit_test(test_left_character),
		cmocka_unit_test(test_right_character),
		cmocka_unit_test(test_jump_character),
		cmocka_unit_test(test_is_dead),
	};
	

	// Launch tests
	return cmocka_run_group_tests(tests_group_point, NULL, NULL)
		+ cmocka_run_group_tests(tests_group_animation, setup_group_animation, teardown_group_animation)
		+ cmocka_run_group_tests(tests_group_animation_group, setup_group_animation_group, teardown_group_animation_group)
		+ cmocka_run_group_tests(tests_group_character, setup_group_character, teardown_group_character)
		+ cmocka_run_group_tests(tests_group_hitbox, NULL, NULL)
		+ cmocka_run_group_tests(tests_group_block, NULL, NULL)
		;//+ cmocka_run_group_tests(tests_group_map, NULL, NULL);
}


#endif /* MAIN_TEST_C_ */
