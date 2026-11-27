#include "request1.h"

int handle_request(char** req_ptr, size_t* req_size_ptr, uint32_t conn) {
  size_t req_capacity = BUFFSIZE;
  char req_buff[BUFFSIZE];
  ssize_t read_bytes;
  size_t req_size = 0;

  memset(req_buff, 0, sizeof(req_buff));

  char* req = calloc(req_capacity, sizeof(char));
  if (req == NULL) {
    perror("handle_request: failed to allocate memory");
    return -1;
  }

  size_t header_size;
  /*@
  loop assigns read_bytes, req, req_size, req_capacity;
  */
  while ((read_bytes = recv(conn, req_buff, sizeof(req_buff), 0)) > 0) {
    //@ ghost recv_result__handle_request = read_bytes;
    fwrite(req_buff, sizeof(char), sizeof(req_buff), stderr);
    if (req_size > SIZE_MAX - read_bytes) {
      free(req);
      perror("request is too large");
      return -1;
    }

    if (req_size + read_bytes > req_capacity) {
      if (req_size + read_bytes > SIZE_MAX / 2) {
        free(req);
        perror("request is too large");
        return -1;
      }
      req_capacity = (req_size + read_bytes) * 2;
      if (req_capacity > SIZE_MAX) {
        free(req);
        perror("request is too large");
        return -1;
      }
      char* new_req = calloc(req_capacity, sizeof(char));
      if (new_req == NULL) {
        free(req);
        perror("failed to allocate memory for request");
        return -1;
      }
      memcpy(new_req, req, req_size);
      free(req);
      req = new_req;
      //@ assert \valid(req);
    } // if

    memcpy(req + req_size, req_buff, read_bytes);
    req_size += read_bytes;

    /* parsing scgi data
     * SCGI request structure example
     * > "70:"
     * > "CONTENT_LENGTH" <00> "27" <00>
     * > (other attributes)
     * > ","
     * > "What is the answer to life?"
     */
    char* sep = memchr(req, ':', req_size);
    if (sep == NULL) continue;
    ptrdiff_t offset = sep - req;
    char header_size_str[32] = {0};
    memcpy(header_size_str, req, offset);
    header_size = strtoul(header_size_str, NULL, 10);
    //^ strtoul requires C23 feature but lean doesn't recognize C23 ABI.
    //  we need use legacy strtoul instead.
    if (req_size >= header_size + offset + 2) break;
    //^ +2 implies the colon separator and the last comma
    //^ TODO implement receiving body
  } // while

  if (read_bytes < 0) {
    free(req);
    perror("failed to read request");
    return -1;
  }

  if (req_size == 0) {
    free(req);
    perror("request is empty");
    return -1;
  }

  //@ assert req_size < req_capacity;
  //@ assert \valid(req + req_size);
  req[req_size] = '\0';
  *req_ptr = req;
  *req_size_ptr = req_size;

  return header_size;
}


lean_object* parse_request(char* req, size_t req_size) {
  lean_object* list_prod = lean_box(0);

  char* sep = memchr(req, ':', req_size);
  if (sep == NULL) {
    return list_prod;
  }

  char* p = sep + 1; // +1 implies colon separator
  char* end = req + req_size;
  while (*p && p < end) {
    char* key = p;
    size_t limit_k = end - key;
    size_t keylen = strnlen(key, limit_k);
    if (keylen == limit_k) break;
    p += keylen + 1;
    if (end < p) break; // if this case holds the header key is malformed.
    if (end == p) {
      //^ the case that the last key is followed by empty value.
      lean_object* prod = lean_mk_product(lean_mk_string(key), lean_mk_string(""));
      lean_object* head = lean_alloc_ctor(1, 2, 0);
      lean_ctor_set(head, 0, prod);
      lean_ctor_set(head, 1, list_prod);
      list_prod = head;
      break;
    }
    char* value = p;
    size_t limit_v = end - value;
    size_t valuelen = strnlen(value, limit_v);
    if (valuelen == limit_v) break; // if this case holds the header value is malformed.
    lean_object* prod = lean_mk_product(lean_mk_string(key), lean_mk_string(value));
    lean_object* head = lean_alloc_ctor(1, 2, 0);
    lean_ctor_set(head, 0, prod);
    lean_ctor_set(head, 1, list_prod);
    list_prod = head;
    p += valuelen + 1;
  }
  return list_prod;
}
