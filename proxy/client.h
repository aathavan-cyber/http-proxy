#ifndef CLIENT_H
#define CLIENT_H

typedef enum { FD_ROLE_NONE, FD_CLIENT, FD_SERVER } fd_role_t;
typedef enum { CONN_TYPE_NONE, CONN_HTTP, CONN_HTTPS_TUNNEL } conn_type_t;

void client_handle_request(int fd);
void client_handle_write(int fd);
void client_close(int fd);

#endif