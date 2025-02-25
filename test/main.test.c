
#ifndef MAIN_TEST_C_
#define MAIN_TEST_C_

#include <stdint.h>
#include <limits.h>
#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <cmocka.h>

#include "Point.test.h"
#include "Animation.test.h"
//#include "AnimationGroup.test.h"



int main()
{
	const struct CMUnitTest tests_group_point[] = {
		cmocka_unit_test_setup_teardown(test_init_at_origin, setup_group_point, teardown_group_point),
		cmocka_unit_test(test_init_point),
		cmocka_unit_test_setup(test_free_point, setup_group_point),
		cmocka_unit_test_setup_teardown(test_getters_setters_point, setup_group_point, teardown_group_point),
	};
	
	/*const struct CMUnitTest tests_group_point[] = {
		cmocka_unit_test(test_init_at_origin),
	};*/
	
	const struct CMUnitTest tests_group_animation[] = {
		cmocka_unit_test(test_getters_setters),
		cmocka_unit_test(test_navigation_frames),
	};

	return cmocka_run_group_tests(tests_group_point, NULL, NULL) && cmocka_run_group_tests(tests_group_animation, setup_group_animation, teardown_group_animation);
}


#endif
