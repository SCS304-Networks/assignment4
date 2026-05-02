========================================
         HTTP CLIENT v1.0
         README
========================================

WHAT IT DOES
------------
A command-line HTTP client written in C.
The user enters any HTTP URL and the program
connects to that web server, sends a GET
request, and displays the raw response —
headers, body, or both — without rendering it.


FILES
-----
main.c                Entry point and program loop
url_parser.h          URL struct and parse_url() declaration
url_parser.c          URL parsing logic
network.h             Cross-platform socket declarations
network.c             DNS resolution and TCP connection
http.h                Response struct and HTTP function declarations
http.c                Request building and response handling
linux_build.sh        Build script for Linux
windows_build.bat     Build script for Windows


HOW TO COMPILE
--------------
On Linux:
  First time only — give the script execute permission:
    chmod +x linux_build.sh

  Then to compile:
    ./linux_build.sh

On Windows:
  Double-click windows_build.bat
  OR run in PowerShell:
    .\windows_build.bat

  NOTE: gcc must be installed (MinGW).
  To verify: gcc --version


HOW TO RUN
----------
On Linux:
  ./http_client

On Windows:
  .\http_client.exe


EXAMPLE USAGE
-------------
  Enter URL (e.g. http://example.com/index.html)
  > http://example.com/

  Connecting to example.com on port 80...
  Connected successfully.
  Sending HTTP request...
  Request sent. Waiting for response...
  Page fetched successfully!

  What would you like to display?
    1. Headers only
    2. Body only
    3. Both

  Choice: 3

  [screen clears]

  ========================================
               SERVER RESPONSE
  ========================================

  --- HEADERS ---

  HTTP/1.1 200 OK
  Content-Type: text/html; charset=UTF-8
  ...

  --- BODY ---

  <!DOCTYPE html>
  <html>
  ...

  --- END ---


KNOWN LIMITATIONS
-----------------
- HTTP only (port 80). HTTPS is not supported.
- Redirects (301/302) are not followed automatically.
- Very large responses may take time to fully receive.
- URL must begin with http://


PLATFORM SUPPORT
----------------
- Linux         : use linux_build.sh
- Windows       : use windows_build.bat (requires MinGW gcc)
- Windows/WSL   : use linux_build.sh inside WSL terminal


