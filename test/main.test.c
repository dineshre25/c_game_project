
#ifndef MAIN_TEST_C_
#define MAIN_TEST_C_

#include <limits.h>
#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <cmocka.h>

#include "Point.test.h"
#include "Animation.test.h"



int main()
{
	const struct CMUnitTest tests[] = {
			cmocka_unit_test_setup_teardown(test_init_at_origin, setup_point, teardown_point),
	};

	return cmocka_run_group_tests(tests, NULL, NULL);
}


#endif
