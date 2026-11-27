#ifndef MY_REQUEST_H
#define MY_REQUEST_H

#define _POSIX_C_SOURCE 200809L

// self headers
#include "consts.h"
#include "lean_helper.h"

// ISO C
#include <stdlib.h> // calloc
#include <string.h> // strnlen

// POSIX
#include <sys/socket.h> // recv



/**
 * @param req_ptr pointer to result
 * @param req_ptr_size pointer to result size
 * @param conn accepted socket descriptor
 * @return ok: (0<) content_len (< *req_size_ptr) | error: -1
 *
 * example usage:
 * @code
 * int conn = accept(..);
 * char* req = NULL;
 * size_t req_size = 0;
 * int result = handle_request(&req, &req_size, conn);
 * if (result < 0) {
 *   // error handling
 * }
 * // from here, we can use *req and *req_size.
 * close(conn); // close connection after handle_request
 * @endcode
 */
//@ ghost ssize_t recv_result__handle_request = 1;
/*@
requires \valid(req_ptr) && \valid(req_size_ptr);
assigns *req_ptr, *req_size_ptr;
behavior ok:
  assumes recv_result__handle_request > 0;
  ensures \result > 0;
  ensures (*req_ptr != \old(*req_ptr) && *req_size_ptr != \old(*req_size_ptr));
  ensures 0 <= *req_size_ptr;
  ensures (*req_ptr)[*req_size_ptr] == '\0';
behavior error:
  assumes recv_result__handle_request <= 0;
  ensures \result == -1;
  ensures \old(req_ptr) == req_ptr;
  ensures \old(req_size_ptr) == req_size_ptr;
complete behaviors;
disjoint behaviors;
 */
int handle_request(char** req_ptr, size_t* req_size_ptr, uint32_t conn);


/**
 String -> Nat -> List (String x String)
 */
lean_object* parse_request(char* req, size_t req_size);

#endif
