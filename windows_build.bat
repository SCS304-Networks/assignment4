@echo off
echo ========================================
echo          HTTP Client Builder
echo ========================================
echo.

echo Compiling...
gcc -Wall -Wextra -g main.c url_parser.c network.c http.c -o http_client.exe -lws2_32

if %errorlevel% == 0 (
    echo.
    echo Build successful!
    echo Run the program with: http_client.exe
) else (
    echo.
    echo Build FAILED. Check the errors above.
)

echo.
pause