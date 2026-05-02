#include "network.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>


/*
 * tcp_connect()
 *
 * Called by : main()
 * Calls     : WSAStartup()      [Windows only]
 *             getaddrinfo()     [DNS resolution + address list]
 *             socket()          [create socket]
 *             connect()         [attempt connection]
 *             freeaddrinfo()    [free DNS result memory]
 *
 * Steps:
 *   1. On Windows, initialise Winsock with WSAStartup()
 *   2. Build a hints struct telling getaddrinfo() we want TCP
 *   3. Call getaddrinfo() — this does DNS lookup and returns a
 *      linked list of addresses to try
 *   4. Loop through the list:
 *        - create a socket()
 *        - attempt connect()
 *        - if connect() succeeds, break out of loop
 *        - if connect() fails, close socket and try next address
 *   5. Free the address list with freeaddrinfo()
 *   6. Return the open socket, or SOCK_INVALID on total failure
 */
sock_t tcp_connect(const char *host, int port)
{
    struct addrinfo hints, *res, *p;
    sock_t sockfd = SOCK_INVALID;
    char port_str[16];
    int status;

    /* --- Step 1: Windows Winsock initialisation --- */
#ifdef _WIN32
    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        fprintf(stderr, "Error: Failed to initialise Winsock.\n");
        return SOCK_INVALID;
    }
#endif

    /* --- Step 2: configure hints for TCP connection --- */
    memset(&hints, 0, sizeof(hints));
    hints.ai_family   = AF_UNSPEC;     /* allow IPv4 or IPv6 */
    hints.ai_socktype = SOCK_STREAM;   /* TCP */

    /* convert port int to string for getaddrinfo */
    snprintf(port_str, sizeof(port_str), "%d", port);

    /* --- Step 3: DNS resolution --- */
    status = getaddrinfo(host, port_str, &hints, &res);
    if (status != 0) {
        fprintf(stderr, "Error: Could not find host '%s'.\n", host);
        fprintf(stderr, "       Check the hostname and try again.\n");
#ifdef _WIN32
        WSACleanup();
#endif
        return SOCK_INVALID;
    }

    /* --- Step 4: try each address until one connects --- */
    for (p = res; p != NULL; p = p->ai_next) {

        sockfd = socket(p->ai_family, p->ai_socktype, p->ai_protocol);
        if (sockfd == SOCK_INVALID) {
            continue; /* try next address */
        }

        if (connect(sockfd, p->ai_addr, (int)p->ai_addrlen) == 0) {
            break; /* connected successfully */
        }

        /* connect failed — close this socket and try next */
#ifdef _WIN32
        closesocket(sockfd);
#else
        close(sockfd);
#endif
        sockfd = SOCK_INVALID;
    }

    /* --- Step 5: free the address list --- */
    freeaddrinfo(res);

    /* --- Step 6: report result --- */
    if (sockfd == SOCK_INVALID) {
        fprintf(stderr, "Error: Connection refused by '%s' on port %d.\n", host, port);
        fprintf(stderr, "       The server may be down or not accepting HTTP connections.\n");
#ifdef _WIN32
        WSACleanup();
#endif
    }

    return sockfd;
}

/*
 * close_connection()
 *
 * Called by : main()
 * Calls     : close()        [Linux]
 *             closesocket()  [Windows]
 *             WSACleanup()   [Windows]
 *
 * Closes the socket descriptor cleanly for whichever platform is
 * running. On Windows also shuts down the Winsock library.
 * Should always be called once we are done with a connection.
 */
void close_connection(sock_t sockfd)
{
    if (sockfd == SOCK_INVALID) {
        return; /* nothing to close */
    }

#ifdef _WIN32
    closesocket(sockfd);
    WSACleanup();
#else
    close(sockfd);
#endif
}
