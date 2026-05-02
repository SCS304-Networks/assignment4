#include "network.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "url_parser.h"

#include "http.h"

/* ------------------------------------------------------------------ */
/*  Helper: clear the terminal screen cross-platform                   */
/* ------------------------------------------------------------------ */
static void clear_screen(void)
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

/* ------------------------------------------------------------------ */
/*  Helper: pause and wait for the user to press Enter                 */
/* ------------------------------------------------------------------ */
static void press_enter(const char *message)
{
    printf("%s", message);
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

/* ------------------------------------------------------------------ */
/*  Helper: print the program banner                                   */
/* ------------------------------------------------------------------ */
static void print_banner(void)
{
    printf("========================================\n");
    printf("         HTTP CLIENT  v1.0              \n");
    printf("========================================\n\n");
}

/* ------------------------------------------------------------------ */
/*  main()                                                             */
/* ------------------------------------------------------------------ */
int main(void)
{
    char     raw_url[MAX_URL_LEN];
    char     request_buf[REQUEST_BUF_SIZE];
    URL      url;
    sock_t   sockfd;
    Response response;
    int      display_choice;
    int      next_choice;

    clear_screen();
    print_banner();

    while (1) {

        /* -------------------------------------------------- */
        /*  Step 1: Get URL from user                          */
        /* -------------------------------------------------- */
        printf("Enter URL (e.g. http://example.com/index.html)\n");
        printf("> ");
        fflush(stdout);

        if (fgets(raw_url, sizeof(raw_url), stdin) == NULL) {
            printf("\nExiting...\n");
            break;
        }

        /* strip trailing newline */
        raw_url[strcspn(raw_url, "\n")] = '\0';

        /* skip empty input */
        if (strlen(raw_url) == 0) {
            printf("Please enter a URL.\n\n");
            continue;
        }

        /* -------------------------------------------------- */
        /*  Step 2: Parse URL                                  */
        /* -------------------------------------------------- */
        if (parse_url(raw_url, &url) != 0) {
            press_enter("\nPress Enter to try again...");
            printf("\n");
            continue;
        }

        printf("\nConnecting to %s on port %d...\n", url.host, url.port);

        /* -------------------------------------------------- */
        /*  Step 3: Open TCP connection                        */
        /* -------------------------------------------------- */
        sockfd = tcp_connect(url.host, url.port);
        if (sockfd == SOCK_INVALID) {
            press_enter("\nPress Enter to try again...");
            printf("\n");
            continue;
        }

        printf("Connected successfully.\n");
        printf("Sending HTTP request...\n");

        /* -------------------------------------------------- */
        /*  Step 4: Build and send GET request                 */
        /* -------------------------------------------------- */
        build_request(&url, request_buf, REQUEST_BUF_SIZE);

        if (send_request(sockfd, request_buf) != 0) {
            close_connection(sockfd);
            press_enter("\nPress Enter to try again...");
            printf("\n");
            continue;
        }

        printf("Request sent. Waiting for response...\n");

        /* -------------------------------------------------- */
        /*  Step 5: Receive response                           */
        /* -------------------------------------------------- */
        if (receive_response(sockfd, &response) != 0) {
            close_connection(sockfd);
            press_enter("\nPress Enter to try again...");
            printf("\n");
            continue;
        }

        close_connection(sockfd);

        /* -------------------------------------------------- */
        /*  Step 6: Show display menu (only on success)        */
        /* -------------------------------------------------- */
        printf("\nPage fetched successfully!\n");
        printf("\nWhat would you like to display?\n");
        printf("  1. Headers only\n");
        printf("  2. Body only\n");
        printf("  3. Both\n");
        printf("\nChoice: ");
        fflush(stdout);

        if (scanf("%d", &display_choice) != 1 ||
            display_choice < 1 || display_choice > 3) {
            display_choice = 3; /* default to both */
        }
        /* consume leftover newline after scanf */
        while (getchar() != '\n');

        /* -------------------------------------------------- */
        /*  Step 7: Clear screen and display response          */
        /* -------------------------------------------------- */
        clear_screen();
        display_response(&response, display_choice);

        /* -------------------------------------------------- */
        /*  Step 8: Press Enter to continue                    */
        /* -------------------------------------------------- */
        press_enter("\nPress Enter to continue...");

        /* -------------------------------------------------- */
        /*  Step 9: What next?                                 */
        /* -------------------------------------------------- */
        clear_screen();
        print_banner();
        printf("----------------------------------------\n");
        printf("What would you like to do next?\n");
        printf("  1. Fetch another URL\n");
        printf("  2. Exit\n");
        printf("----------------------------------------\n");
        printf("Choice: ");
        fflush(stdout);

        if (scanf("%d", &next_choice) != 1) {
            next_choice = 2; /* default to exit on bad input */
        }
        while (getchar() != '\n');

        if (next_choice == 2) {
            clear_screen();
            printf("========================================\n");
            printf("  Thank you for using HTTP Client v1.0  \n");
            printf("  Goodbye!                              \n");
            printf("========================================\n\n");
            break;
        }

        /* loop back — fetch another URL */
        clear_screen();
        print_banner();
    }

    return 0;
}