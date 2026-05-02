# ============================================================
#  Makefile for HTTP Client
#  Usage:
#    make linux    -> builds ./http_client
#    make windows  -> builds ./http_client.exe  (requires MinGW)
#    make clean    -> removes compiled binaries
# ============================================================

CC      = gcc
CFLAGS  = -Wall -Wextra -g
SRCS    = main.c url_parser.c network.c http.c

linux:
	$(CC) $(CFLAGS) $(SRCS) -o http_client

windows:
	$(CC) $(CFLAGS) $(SRCS) -o http_client.exe -lws2_32

clean:
	rm -f http_client http_client.exe