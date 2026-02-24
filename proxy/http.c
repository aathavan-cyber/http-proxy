#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "http.h"

/* ---------- helpers ---------- */

static http_method_t parse_method(const char *buf)
{
  if (!strncmp(buf, "GET ", 4)) return HTTP_GET;
  if (!strncmp(buf, "POST ", 5)) return HTTP_POST;
  if (!strncmp(buf, "CONNECT ", 8)) return HTTP_CONNECT;
  return HTTP_UNKNOWN;
}

static int parse_hostport(const char *s, char *host, size_t hsz, int *port, int defport)
{
  const char *c = strrchr(s, ':');
  if (c && isdigit((unsigned char)c[1])) {
    size_t len = (size_t)(c - s);
    if (len + 1 > hsz) return -1;
    memcpy(host, s, len);
    host[len] = '\0';
    *port = atoi(c + 1);
  } else {
    if (strlen(s) + 1 > hsz) return -1;
    strcpy(host, s);
    *port = defport;
  }
  return 0;
}

static int parse_target(const char *t, char *host, size_t hsz,
                        int *port, char *path, size_t psz)
{
  const char *p = strstr(t, "://");
  if (p) {
    p += 3;
    const char *slash = strchr(p, '/');
    char hp[512];
    size_t len = slash ? (size_t)(slash - p) : strlen(p);
    if (len >= sizeof(hp)) return -1;
    memcpy(hp, p, len);
    hp[len] = '\0';
    if (parse_hostport(hp, host, hsz, port, 80) < 0) return -1;
    snprintf(path, psz, "%s", slash ? slash : "/");
    return 0;
  }

  if (t[0] == '/') {
    snprintf(path, psz, "%s", t);
    return 0;
  }

  snprintf(path, psz, "/%s", t);
  return 0;
}

/* ---------- NEW: public helper ---------- */

int http_find_header_end(const char *buf, int n)
{
  for (int i = 0; i + 3 < n; i++) {
    if (buf[i] == '\r' && buf[i+1] == '\n' &&
        buf[i+2] == '\r' && buf[i+3] == '\n')
      return i + 4;
  }
  return -1;
}

/* ---------- public API ---------- */

int http_parse_request(const char *buf, http_request_t *req)
{
  memset(req, 0, sizeof(*req));
  req->method = parse_method(buf);

  if (req->method == HTTP_CONNECT) {
    char hp[256];
    if (sscanf(buf, "CONNECT %255s", hp) != 1) return -1;
    return parse_hostport(hp, req->host, sizeof(req->host),
                          &req->port, 443);
  }

  char target[1024];
  if (sscanf(buf, "%*s %1023s", target) != 1) return -1;

  char *h = strstr(buf, "Host:");
  if (h) {
    char hv[512];
    if (sscanf(h, "Host: %511s", hv) == 1)
      parse_hostport(hv, req->host, sizeof(req->host),
                     &req->port, 80);
  }

  char th[512] = "";
  int  tp = 80;
  if (parse_target(target, th, sizeof(th), &tp,
                   req->path, sizeof(req->path)) < 0)
    return -1;

  if (th[0]) {
    strcpy(req->host, th);
    req->port = tp;
  }

  char *cl = strstr(buf, "Content-Length:");
  if (cl) sscanf(cl, "Content-Length: %d", &req->content_length);

  return req->host[0] ? 0 : -1;
}

int http_build_server_request(const char *client_req,
                              char *server_req,
                              int sz)
{
  char method[16], target[1024];
  if (sscanf(client_req, "%15s %1023s", method, target) != 2) return -1;

  char path[1024];
  char h[256]; int p;
  if (parse_target(target, h, sizeof(h), &p, path, sizeof(path)) < 0) return -1;

  snprintf(server_req, sz, "%s %s HTTP/1.1\r\n", method, path);

  const char *hdr = strstr(client_req, "\r\n");
  if (!hdr) return -1;
  hdr += 2;

  while (*hdr && strncmp(hdr, "\r\n", 2)) {
    const char *e = strstr(hdr, "\r\n");
    if (!e) break;

    if (strncasecmp(hdr, "Proxy-Connection:", 17) &&
        strncasecmp(hdr, "Connection:", 11)) {
      strncat(server_req, hdr, (size_t)(e - hdr + 2));
    }
    hdr = e + 2;
  }

  strcat(server_req, "Connection: close\r\n\r\n");
  return 0;
}