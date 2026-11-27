#ifndef MY_LEAN_HELPER_H
#define MY_LEAN_HELPER_H

#define _POSIX_C_SOURCE 200809L
//^ activating POSIX function strerror_r in string.h

// ISO C
#include <stdio.h> // snprintf
#include <string.h> // strerror

// POSIX
#include <unistd.h> // unlink

// Third party
#include <lean/lean.h> // this should be placed after unistd.h

/**
 * Unit type
 */
/*@
assigns \nothing;
ensures \result != \null;
*/
lean_object* unit();

/**
 * returns a user error of IO.Error.
 * because there is not a helper function to return IO system error
 * this function returns user error instead, thus 'pseudo'
 * @code
 * return lean_mk_io_pseudo_sys_error("my error message", errno);
 * @endcode
 */
/*@
requires \valid(msg);
assigns \nothing;
ensures \result != \null;
*/
lean_obj_res lean_mk_io_pseudo_sys_error(const char* msg, int e);

/**
 a -> a -> (a × a)
 */
lean_object* lean_mk_product(lean_object* a, lean_object* b);

/**
 * `ok` data constructor for Lean `Except` type
 *
 * @see https://leanprover-community.github.io/mathlib4_docs/Init/Prelude.html#Except
 *
 * [NOTE] returning a value from C to Lean
 *
 * all values should be wrapped with `lean_box` and because lean owns them
 * we don't need to destruct/free in C code.
 * keep in mind that we should still manually close file descriptors
 * and that lean_box wraps small integers(≤ 2³⁰–1) as tagged immediate values.
 * it does not heap-allocate unless using specialized boxing functions like lean_box_uint64.
 *
 * [NOTE] returning algebraic data types
 *
 * we can also pass a result value of type, say Option from C to Lean.
 * algebraic data types are constructed with lean_alloc_ctor function.
 * the signature of the function is:
 * lean_object* lean_alloc_ctor(uint8_t tag, uint32_t num_fields, uint32_t num_scalar_fields);
 * where tag is constructor index (e.g. 0 for none, 1 for some)
 * and num_fields is number of boxed fields (i.e. lean_object*
 * and num_scalar_fields is Number of unboxed scalar fields (rarely used).
 *
 * as for tag, `Except` defines `error` and then `ok`.
 * so we can assign 0 for `error` and 1 for `ok` respectively.
 * @see https://github.com/leanprover/lean4/blob/744f98064b056ee27fc8c97f524797c8cc96f436/src/Init/Prelude.lean#L3884-L3896
 * then, defining FFI types in Lean bridges the gap.
 * @[extern "open_fd"]
 * opaque openFd : @& String → Except String UInt32
 *
 * as a supplement to num_scalar_fields, that is for unboxed fields (e.g. raw integers),
 * but is rarely used in FFI. most interop uses boxed fields only.
 */
/*@
requires \valid(val);
assigns \nothing;
ensures \result != \null;
*/
lean_object* lean_except_mk_ok(lean_object* val);

/**
 * `error` data constructor for Lean `Except` type
 * @see make_ok
 */
/*@
requires \valid(err);
assigns \nothing;
ensures \result != \null;
*/
lean_object* lean_except_mk_error(lean_object* err);


/*@
requires \valid(err);
assigns \nothing;
ensures \result != \null;
*/
lean_object* lean_option_mk_some(lean_object* val);

/*@
requires \nothing;
assigns \nothing;
ensures \result != \null;
*/
lean_object* lean_option_mk_none();

#endif
