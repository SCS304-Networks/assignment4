#include "network.h"
#include "http.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "http.h"

/*
 * build_request()
 *
 * Called by : main()
 * Calls     : snprintf()
 *
 * Constructs a valid HTTP/1.1 GET request string and writes it
 * into out_buf. The format is:
 *
 *   GET /path HTTP/1.1\r\n
 *   Host: example.com\r\n
 *   Connection: close\r\n
 *   \r\n
 *
 * "Connection: close" is critical — it tells the server to close
 * the socket after responding so we know when to stop reading.
 *
 * snprintf is used so the output can never overflow out_buf.
 */
void build_request(const URL *url, char *out_buf, int buf_size)
{
    snprintf(out_buf, buf_size,
        "GET %s HTTP/1.1\r\n"
        "Host: %s\r\n"
        "Connection: close\r\n"
        "\r\n",
        url->path,
        url->host
    );
}

/*
 * send_request()
 *
 * Called by : main()
 * Calls     : send()  [Windows]
 *             write() [Linux]
 *
 * Sends the request string over the open socket.
 * Loops until every byte has been sent because send()/write()
 * may not transmit everything in a single call on a busy system.
 *
 * Returns  0 on success.
 * Returns -1 on failure.
 */
int send_request(sock_t sockfd, const char *request)
{
    int total_len = (int)strlen(request);
    int sent      = 0;
    int result;

    while (sent < total_len) {
#ifdef _WIN32
        result = send(sockfd, request + sent, total_len - sent, 0);
        if (result == SOCKET_ERROR) {
            fprintf(stderr, "Error: Failed to send request to server.\n");
            return -1;
        }
#else
        result = (int)write(sockfd, request + sent, total_len - sent);
        if (result < 0) {
            fprintf(stderr, "Error: Failed to send request to server.\n");
            return -1;
        }
#endif
        sent += result;
    }

    return 0; /* success */
}

/*
 * receive_response()
 *
 * Called by : main()
 * Calls     : malloc(), realloc(), recv() [Windows] or read() [Linux],
 *             strstr()
 *
 * Reads all bytes the server sends back in a loop until the socket
 * closes. The socket closes because we sent "Connection: close".
 *
 * Uses malloc() + realloc() to grow the buffer dynamically so
 * responses of any size are handled without overflow.
 *
 * Once all data is received, uses strstr() to find the blank line
 * separator "\r\n\r\n" between headers and body, then sets
 * out->headers and out->body to point into the correct positions
 * inside the raw buffer.
 *
 * Returns  0 on success.
 * Returns -1 if nothing was received or allocation fails.
 */
int receive_response(sock_t sockfd, Response *out)
{
    char   chunk[RECV_CHUNK_SIZE];
    char  *buffer    = NULL;
    int    total_len = 0;
    int    capacity  = 0;
    int    bytes_in;
    char  *separator;
    char  *new_buf;

    out->raw     = NULL;
    out->headers = NULL;
    out->body    = NULL;
    out->total_len = 0;

    /* --- Read loop: keep reading until socket closes --- */
    while (1) {

#ifdef _WIN32
        bytes_in = recv(sockfd, chunk, RECV_CHUNK_SIZE - 1, 0);
        if (bytes_in == SOCKET_ERROR || bytes_in == 0) break;
#else
        bytes_in = (int)read(sockfd, chunk, RECV_CHUNK_SIZE - 1);
        if (bytes_in <= 0) break;
#endif

        /* grow the buffer if needed */
        if (total_len + bytes_in >= capacity) {
            capacity  = total_len + bytes_in + RECV_CHUNK_SIZE;
            new_buf   = realloc(buffer, capacity + 1);
            if (new_buf == NULL) {
                fprintf(stderr, "Error: Out of memory while reading response.\n");
                free(buffer);
                return -1;
            }
            buffer = new_buf;
        }

        memcpy(buffer + total_len, chunk, bytes_in);
        total_len += bytes_in;
        buffer[total_len] = '\0'; /* keep null-terminated */
    }

    if (total_len == 0) {
        fprintf(stderr, "Error: No response received from server.\n");
        free(buffer);
        return -1;
    }

    out->raw       = buffer;
    out->total_len = total_len;

    /* --- Split headers and body at \r\n\r\n --- */
    separator = strstr(buffer, "\r\n\r\n");
    if (separator != NULL) {
        out->headers = buffer;              /* headers start at beginning */
        out->body    = separator + 4;       /* body starts after \r\n\r\n */

        /* null-terminate the headers section for clean printing */
        *separator = '\0';
    } else {
        /* no separator found — treat entire response as headers */
        out->headers = buffer;
        out->body    = buffer + total_len; /* empty string */
    }

    return 0; /* success */
}

/*
 * display_response()
 *
 * Called by : main()
 * Calls     : printf()
 *
 * Prints the response based on the user's menu choice.
 *   choice 1 — headers only
 *   choice 2 — body only
 *   choice 3 — full raw response (headers + blank line + body)
 *
 * Wraps output in clear markers so the user can see exactly
 * where the server response begins and ends.
 */
void display_response(const Response *res, int choice)
{
    printf("\n========================================\n");
    printf("             SERVER RESPONSE            \n");
    printf("========================================\n\n");

    switch (choice) {

        case 1:
            printf("--- HEADERS ---\n\n");
            printf("%s\n", res->headers);
            printf("\n--- END HEADERS ---\n");
            break;

        case 2:
            printf("--- BODY ---\n\n");
            printf("%s\n", res->body);
            printf("\n--- END BODY ---\n");
            break;

        case 3:
        default:
            printf("--- HEADERS ---\n\n");
            printf("%s\n", res->headers);
            printf("\n--- BODY ---\n\n");
            printf("%s\n", res->body);
            printf("\n--- END ---\n");
            break;
    }

    printf("\n========================================\n");
}
