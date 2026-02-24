#ifndef HTTP_H
#define HTTP_H

typedef enum {
    HTTP_UNKNOWN = 0,
    HTTP_GET,
    HTTP_POST,
    HTTP_CONNECT
  } http_method_t;

typedef struct {
    http_method_t method;
    char host[512];
    int  port;
    char path[1024];
    int  content_length;
} http_request_t;

int http_parse_request(const char *buf, http_request_t *req);
int http_build_server_request(const char *client_req,
                              char *server_req,
                              int server_req_size);

/* ✅ NEW: find end of HTTP headers in received buffer */
int http_find_header_end(const char *buf, int n);

#endif