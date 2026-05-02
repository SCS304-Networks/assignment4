#ifndef HTTP_H
#define HTTP_H

#include "network.h"
#include "url_parser.h"

/* Size of the outgoing request buffer */
#define REQUEST_BUF_SIZE  1024

/* Size of each chunk we read from the socket at a time */
#define RECV_CHUNK_SIZE   4096

/*
 * Response struct
 * Holds the full raw response from the server plus
 * pointers into it for headers and body separately.
 *
 * raw     — the entire response as received (dynamically allocated)
 * headers — points to the start of raw (everything before \r\n\r\n)
 * body    — points inside raw, just after the \r\n\r\n separator
 * total_len — total number of bytes in raw
 *
 * NOTE: headers and body are NOT separate allocations.
 *       They point into the same raw buffer.
 *       Only free(raw) is needed — never free headers or body.
 */
typedef struct {
    char *raw;
    char *headers;
    char *body;
    int   total_len;
} Response;

/*
 * build_request()
 * Constructs an HTTP/1.1 GET request string into out_buf.
 * Uses snprintf so it never overflows buf_size.
 */
void build_request(const URL *url, char *out_buf, int buf_size);

/*
 * send_request()
 * Sends the full request string over the open socket.
 * Loops until all bytes are sent.
 * Returns  0 on success.
 * Returns -1 on failure.
 */
int send_request(sock_t sockfd, const char *request);

/*
 * receive_response()
 * Reads all bytes from the server until the connection closes.
 * Dynamically grows the buffer as needed.
 * Splits result into headers and body inside the Response struct.
 * Returns  0 on success.
 * Returns -1 if nothing was received.
 */
int receive_response(sock_t sockfd, Response *out);

/*
 * display_response()
 * Prints the response based on user choice:
 *   1 = headers only
 *   2 = body only
 *   3 = both (full raw response)
 */
void display_response(const Response *res, int choice);

#endif /* HTTP_H */
