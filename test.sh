#!/bin/bash

PORT=8083

echo "Compiling..."
make
if [ $? -ne 0 ]; then
    echo "Compilation failed"
    exit 1
fi

echo "Starting server on port $PORT..."
./kiroginx $PORT > /dev/null 2>&1 &
SERVER_PID=$!

sleep 1

echo "Testing endpoint..."
RESPONSE=$(curl -s -o /dev/null -w "%{http_code}" http://localhost:$PORT/index.html)

if [ "$RESPONSE" == "200" ]; then
    echo "Test Passed: Got 200 OK"
else
    echo "Test Failed: Got $RESPONSE"
    kill $SERVER_PID
    exit 1
fi

echo "Cleaning up..."
kill $SERVER_PID
wait $SERVER_PID 2>/dev/null

echo "Done."
