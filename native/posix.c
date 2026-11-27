#include "posix.h"

lean_object* get_current_time_utc() {
  time_t now = time(NULL);
  struct tm *utc = gmtime(&now);

  char buff[64];
  strftime(buff, sizeof(buff), "%Y-%m-%d %H:%M:%S UTC", utc);

  return lean_io_result_mk_ok(lean_mk_string(buff));
}
