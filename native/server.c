#define _POSIX_C_SOURCE 200809L

// self healders
#include "consts.h"
#include "lean_helper.h"
#include "request1.h"

// ISO C
#include <errno.h> // errno

// POSIX
#include <signal.h> // sigaction, sigemptyset
#include <sys/socket.h> // recv
#include <sys/un.h> // sockaddr_un



// shutting down flag ----------------------------------------------------------

static volatile _Bool should_shutdown = false;

LEAN_EXPORT lean_obj_res get_should_shutdown_flag() {
  return lean_io_result_mk_ok(lean_box(should_shutdown));
}

void start_shutdown(int sig) {
  fprintf(stderr, "signal caught: %d\n", sig);
  should_shutdown = true;
}

/**
 IO Unit
 */
LEAN_EXPORT lean_object* register_shutdown_handler() {
  struct sigaction sa;
  sigemptyset(&sa.sa_mask);
  sa.sa_handler = start_shutdown;

  if (sigaction(SIGINT, &sa, NULL) < 0) {
    return lean_mk_io_pseudo_sys_error("sigaction failed", errno);
  }

  return lean_io_result_mk_ok(unit());
}



// socket functions ------------------------------------------------------------

/**
 * UInt32 -> IO Unit
 */
LEAN_EXPORT lean_object* close_file_descriptor(uint32_t conn) {
  if (close(conn) < 0) {
    return lean_mk_io_pseudo_sys_error("failed to close file", errno);
  }
  return lean_io_result_mk_ok(unit());
}

/**
 * @&UInt32 -> IO UInt32
 * sys/socket::accept - accept a new connection on a socket
 */
/*@
requires socket >= 0;
assigns \nothing;
ensures \result != \null;
*/
LEAN_EXPORT lean_object* accept_socket(uint32_t socket) {
  int conn = accept(socket, NULL, NULL);
  if (conn < 0) {
    return lean_mk_io_pseudo_sys_error("failed to accept", 0);
  }
  return lean_io_result_mk_ok(lean_box(conn));
}

/**
 * UInt32 -> IO (List (String \x String))
 */
LEAN_EXPORT lean_object* get_scgi_request(uint32_t conn) {
  char* raw_req = NULL;
  size_t raw_req_size = 0;
  size_t header_size = 0;

  if ((header_size = handle_request(&raw_req, &raw_req_size, conn)) < 0) {
    return lean_mk_io_user_error(lean_mk_string("failed to handle_request"));
  }

  fprintf(stderr, "SIZE=%zu\n%s\n", raw_req_size, raw_req);

  lean_object* result = parse_request(raw_req, raw_req_size);
  if (result == lean_box(0)) {
    //^ TODO make this cond work
    return lean_mk_io_pseudo_sys_error("failed to parse request", 0);
  }
  free(raw_req);
  return lean_io_result_mk_ok(result);
}

/**
 * IO Unit
 */
LEAN_EXPORT lean_object* send_scgi_response(uint32_t conn, b_lean_obj_arg header, b_lean_obj_arg  body) {
  const char* h = lean_string_cstr(header);
  const char* b = lean_string_cstr(body);
  char* msg = calloc(strlen(h) + strlen(b) + 1, sizeof(char));
  // ^ + 1 needed because write() reads invalid memory without \0 termination
  if (msg == NULL) {
    return lean_mk_io_pseudo_sys_error("failed to allocate memory", errno);
  }
  memcpy(msg, h, strlen(h));
  memcpy(msg + strlen(h), b, strlen(b));
  write(conn, msg, strlen(msg));
  free(msg);
  return lean_io_result_mk_ok(unit());
}





// UNUSED FUNCTIONS ------------------------------------------------------------


/**
 * @[extern "listen_socket"]
 * opaque listenSocket (socket : @&UInt32) : IO Unit
 *
 * sys/socket::listen - listen for connections on a socket
 */
/*@
requires socket >= 0;
assigns \nothing;
ensures \result != \null;
*/
LEAN_EXPORT lean_object* listen_socket(uint32_t socket) {
  if (listen(socket, SOMAXCONN) < 0) {
    return lean_mk_io_pseudo_sys_error("failed to listen", errno);
  }
  return lean_io_result_mk_ok(unit());
}

/**
 * @[extern "get_unix_socket"]
 * opaque getUnixSocket (socketAddr : @&String) : IO UInt32
 *
 * sys/socket::socket - create an endpoint for communication
 * sys/socket::bind - bind a name to a socket
 * sys/socket::listen - listen for socket connections and limit
 *                      the queue of incoming connections
 */
/*@
requires \valid(sock_addr);
assigns \nothing;
ensures \result != \null;
*/
LEAN_EXPORT lean_object* get_unix_socket(lean_obj_arg lean_sock_addr) {
  const char* sock_addr = lean_string_cstr(lean_sock_addr);
  lean_dec(lean_sock_addr);

  int sock = socket(AF_UNIX, SOCK_STREAM, 0);
  if (sock < 0) {
    return lean_mk_io_pseudo_sys_error( "socket failed", errno);
  }
  //@ assert sock >= 0

  struct sockaddr_un addr;
  memset(&addr, 0, sizeof(struct sockaddr_un));
  addr.sun_family = AF_UNIX;

  // strncpy(addr.sun_path, sock_addr, sizeof(addr.sun_path) - 1);
  // addr.sun_path[sizeof(addr.sun_path) - 1] = '\0';
  // ^ manual termination causes an error if the source is large.
  // Use snprintf to safely copy and null-terminate the path.
  // This is guaranteed to be safer than strncpy + manual termination.

  int len = snprintf(addr.sun_path, sizeof(addr.sun_path), "%s", sock_addr);
  if (len >= sizeof(addr.sun_path)) {
    close(sock);
    char err_msg_buff[BUFFSIZE];
    snprintf(err_msg_buff, sizeof(err_msg_buff), "socket address %s is too long. (%d chars max)", sock_addr, (int)sizeof(addr.sun_path) - 1);
    return lean_mk_io_pseudo_sys_error(err_msg_buff, EINVAL);
  }

  if (unlink(addr.sun_path) < 0 && errno != ENOENT) {
    close(sock);
    return lean_mk_io_pseudo_sys_error( "unlink failed", errno);
  }

  if (bind(sock, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
    close(sock);
    return lean_mk_io_pseudo_sys_error("bind failed", errno);
  }

  lean_object* result = lean_io_result_mk_ok(lean_box_uint32((uint32_t)sock));
  return result;
}
