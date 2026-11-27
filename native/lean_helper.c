#include "lean_helper.h"

lean_object* unit() {
  return lean_box(0);
}

lean_obj_res lean_mk_io_pseudo_sys_error(const char* msg, int e) {
  char buff_1[256];
  strerror_r(e, buff_1, sizeof(buff_1));

  char buff_2[512];
  snprintf(buff_2, sizeof(buff_2), "%s: %s (errno=%d)", msg, buff_1, e);

  lean_object* err_msg = lean_mk_string(buff_2);
  if (err_msg == NULL) {
    return lean_mk_io_user_error(lean_mk_string("[ERROR] lean_mk_io_pseudo_sys_error"));
  }

  lean_object* result = lean_mk_io_user_error(err_msg);
  if (result == NULL) {
    return lean_mk_io_user_error(lean_mk_string("[ERROR] lean_mk_io_pseudo_sys_error"));
  }

  return lean_io_result_mk_error(result);
}

lean_object* lean_mk_product(lean_object* a, lean_object* b) {
  lean_object* prod = lean_alloc_ctor(0, 2, 0);
  lean_ctor_set(prod, 0, a);
  lean_ctor_set(prod, 1, b);
  return prod;
}

lean_object* lean_except_mk_ok(lean_object* val) {
  lean_object* obj = lean_alloc_ctor(1, 1, 0); // tag=1 for ok
  lean_ctor_set(obj, 0, val);                  // field 0: α
  return obj; // #except-ok
}

lean_object* lean_except_mk_error(lean_object* err) {
  lean_object* obj = lean_alloc_ctor(0, 1, 0); // tag=0 for error
  lean_ctor_set(obj, 0, err);                 // field 0: ε
  return obj; // #except-error
}

lean_object* lean_option_mk_some(lean_object* val) {
  lean_object* obj = lean_alloc_ctor(1, 1, 0); //tag=1 for some
  lean_ctor_set(obj, 0, val);
  return obj;
}

lean_object* lean_option_mk_none() {
  return lean_box(0);
}
