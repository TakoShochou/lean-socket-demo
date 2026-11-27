#ifndef MY_POSIX_H
#define MY_POSIX_H

#define _POSIX_C_SOURCE 200809L

#include "lean_helper.h"

// C
#include <time.h>

// third party
#include <lean/lean.h>

/*@
requires \nothing;
assigns \nothing;
ensures \result != \null;
*/
lean_object* get_current_time_utc();

#endif
