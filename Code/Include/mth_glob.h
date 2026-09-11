/* This is the include file for all math.h source files */

.EXTERN	___float_divide;	    /*Provides quick division*/

/*****
#include "dbl_glob.h"
#include "flt_glob.h"
#include "fxd_glob.h"
*****/

#define HUGE_VAL_MSW 0x7FFEFFFF
#define HUGE_VAL_LSW 0xFFFFFFFF

#define D_ONE_MSW 0x3FF00000
#define	D_ONE_LSW 0x00000000

#define EDOM 33
#define ERANGE 34

.EXTERN	_errno;

