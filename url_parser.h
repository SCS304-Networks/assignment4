#ifndef URL_PARSER_H
#define URL_PARSER_H

/* Maximum sizes for URL components */
#define MAX_HOST_LEN  256
#define MAX_PATH_LEN  512
#define MAX_URL_LEN   2048

/*
 * URL struct
 * Holds the three components extracted from a raw URL string.
 * e.g. http://example.com:8080/index.html
 *      host = "example.com"
 *      port = 8080
 *      path = "/index.html"
 */
typedef struct {
    char host[MAX_HOST_LEN];
    int  port;
    char path[MAX_PATH_LEN];
} URL;

/*
 * parse_url()
 * Breaks a raw URL string into host, port, and path.
 * Returns  0 on success.
 * Returns -1 on failure (bad format, missing http://, etc.)
 */
int parse_url(const char *raw_url, URL *out);

#endif /* URL_PARSER_H */
