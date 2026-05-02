#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "url_parser.h"

/*
 * parse_url()
 *
 * Called by : main()
 * Calls     : strstr(), strncpy(), strchr(), atoi(), strcpy()
 *
 * Takes the raw URL string the user typed and fills the URL struct
 * with host, port, and path.
 *
 * Steps:
 *   1. Check the URL starts with "http://" — if not, return -1
 *   2. Skip past "http://" to get to the host part
 *   3. Extract the host — read characters until we hit '/', ':', or end of string
 *   4. If we hit ':' extract the port number that follows
 *      otherwise default port to 80
 *   5. If we hit '/' everything from there is the path
 *      otherwise default path to "/"
 *   6. Return 0 on success, -1 on any failure
 */
int parse_url(const char *raw_url, URL *out)
{
    const char *prefix = "http://";
    const char *ptr;
    const char *host_start;
    const char *colon;
    const char *slash;
    int host_len;

    /* --- Step 1: must start with http:// --- */
    if (strncmp(raw_url, prefix, strlen(prefix)) != 0) {
        fprintf(stderr, "Error: URL must start with http://\n");
        return -1;
    }

    /* --- Step 2: skip past "http://" --- */
    ptr = raw_url + strlen(prefix);
    host_start = ptr;

    if (*host_start == '\0') {
        fprintf(stderr, "Error: No host found in URL.\n");
        return -1;
    }

    /* --- Step 3 & 4: find host end — either ':', '/' or end of string --- */
    colon = strchr(ptr, ':');
    slash = strchr(ptr, '/');

    /*
     * Determine where the host ends.
     * Case A: colon comes before slash (or there is no slash)
     *         -> host ends at colon, port follows colon, path follows slash
     * Case B: slash comes first (or there is no colon)
     *         -> host ends at slash, port defaults to 80
     * Case C: neither colon nor slash
     *         -> entire remainder is host, port=80, path="/"
     */
    if (colon != NULL && (slash == NULL || colon < slash)) {
        /* Case A: port is explicitly specified */
        host_len = (int)(colon - host_start);
        if (host_len <= 0 || host_len >= MAX_HOST_LEN) {
            fprintf(stderr, "Error: Host is invalid or too long.\n");
            return -1;
        }
        strncpy(out->host, host_start, host_len);
        out->host[host_len] = '\0';

        /* read port number after ':' */
        out->port = atoi(colon + 1);
        if (out->port <= 0 || out->port > 65535) {
            fprintf(stderr, "Error: Invalid port number.\n");
            return -1;
        }

        /* path starts at slash, or default to "/" */
        if (slash != NULL) {
            strncpy(out->path, slash, MAX_PATH_LEN - 1);
            out->path[MAX_PATH_LEN - 1] = '\0';
        } else {
            strcpy(out->path, "/");
        }

    } else if (slash != NULL) {
        /* Case B: no explicit port, slash found */
        host_len = (int)(slash - host_start);
        if (host_len <= 0 || host_len >= MAX_HOST_LEN) {
            fprintf(stderr, "Error: Host is invalid or too long.\n");
            return -1;
        }
        strncpy(out->host, host_start, host_len);
        out->host[host_len] = '\0';
        out->port = 80;

        strncpy(out->path, slash, MAX_PATH_LEN - 1);
        out->path[MAX_PATH_LEN - 1] = '\0';

    } else {
        /* Case C: no colon, no slash — whole remainder is host */
        host_len = (int)strlen(host_start);
        if (host_len <= 0 || host_len >= MAX_HOST_LEN) {
            fprintf(stderr, "Error: Host is invalid or too long.\n");
            return -1;
        }
        strncpy(out->host, host_start, host_len);
        out->host[host_len] = '\0';
        out->port = 80;
        strcpy(out->path, "/");
    }

    return 0; /* success */
}
