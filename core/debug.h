
#ifndef DEBUG_H_
#define DEBUG_H_


#define IGNORE_PRINTF 0

#if IGNORE_PRINTF == 1
	#define printf(fmt, ...) {}
#endif

#endif /* DEBUG_H_ */
