#!/bin/bash
echo "========================================"
echo "         HTTP Client Builder"
echo "========================================"
echo ""

echo "Compiling..."
gcc -Wall -Wextra -g main.c url_parser.c network.c http.c -o http_client

if [ $? -eq 0 ]; then
    echo ""
    echo "Build successful!"
    echo "Run the program with: ./http_client"
else
    echo ""
    echo "Build FAILED. Check the errors above."
fi

echo ""