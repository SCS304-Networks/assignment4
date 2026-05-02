#ifndef NETWORK_H
#define NETWORK_H

/*
 * Cross-platform socket setup.
 *
 * On Windows : include Winsock2 headers and use SOCKET type
 * On Linux   : include POSIX socket headers and use int type
 *
 * Every file that includes network.h automatically gets the
 * correct headers for the platform being compiled on.
 */

#ifdef _WIN32
    #define WIN32_LEAN_AND_MEAN
    #ifndef _WIN32_WINNT
        #define _WIN32_WINNT 0x0600
    #endif
    #include <winsock2.h>
    #include <ws2tcpip.h>
    typedef SOCKET sock_t;
    #define SOCK_INVALID  INVALID_SOCKET
#else
    #include <sys/socket.h>
    #include <netdb.h>
    #include <arpa/inet.h>
    #include <unistd.h>
    typedef int sock_t;
    #define SOCK_INVALID  (-1)
#endif
/*
 * tcp_connect()
 * Resolves the hostname via DNS and opens a TCP socket to host:port.
 * Returns a valid socket descriptor on success.
 * Returns SOCK_INVALID on failure.
 */
sock_t tcp_connect(const char *host, int port);

/*
 * close_connection()
 * Closes the socket cleanly on whichever platform is running.
 * On Windows also calls WSACleanup().
 */
void close_connection(sock_t sockfd);

#endif /* NETWORK_H */
