#!/usr/bin/env bash
# Tests for the listener: socket, bind, listen, accept, fork and reaping.
# Run with: make test-listener

SERVER="$1"
PORT="${2:-8765}"
LOG=$(mktemp)
SERVER_PID=""
pass=0
fail=0

check() {
    local description="$1"
    shift
    if "$@"; then
        echo "PASS: $description"
        pass=$((pass + 1))
    else
        echo "FAIL: $description"
        fail=$((fail + 1))
    fi
}

start_server() {
    "$SERVER" "$PORT" > "$LOG" 2>&1 &
    SERVER_PID=$!
    sleep 0.5
}

stop_server() {
    if [ -n "$SERVER_PID" ]; then
        kill "$SERVER_PID" 2> /dev/null
        wait "$SERVER_PID" 2> /dev/null
        SERVER_PID=""
    fi
}

finish() {
    stop_server
    rm -f "$LOG"
    echo
    echo "$pass passed, $fail failed"
    if [ "$fail" -eq 0 ]; then exit 0; else exit 1; fi
}

trap stop_server EXIT

# open the port and accept connections

server_is_running() { kill -0 "$SERVER_PID" 2> /dev/null; }
banner_printed() { grep -q "on port $PORT" "$LOG"; }
client_can_connect() {
    curl -s --max-time 2 "http://localhost:$PORT/" > /dev/null
    [ $? -ne 7 ]
}
second_server_refused() {
    timeout 2 "$SERVER" "$PORT" 2>&1 | grep -q "Address already in use"
}

start_server
check "server starts and keeps running" server_is_running
check "server prints the port it is using" banner_printed
check "a client can connect" client_can_connect
check "a second server on the same port is refused" second_server_refused
stop_server
start_server
check "server can be stopped and started again on the same port" server_is_running

# each client gets their own child process
gets_reply() {
    [ "$(curl -s --max-time 2 "http://localhost:$PORT/")" = "hello" ]
}

many_clients_answered() {
    local dir
    dir=$(mktemp -d)
    local pids=()
    for i in $(seq 1 20); do
        curl -s --max-time 5 "http://localhost:$PORT/" > "$dir/$i" &
        pids+=($!)
    done
    wait "${pids[@]}"
    local answered
    answered=$(grep -l '^hello$' "$dir"/* | wc -l)
    rm -rf "$dir"
    [ "$answered" -eq 20 ]
}

check "a client gets the reply from handle_client" gets_reply
check "20 clients at the same time all get a reply" many_clients_answered

# finished children are reaped, accept survives signals 

no_zombies() {
    many_clients_answered
    sleep 0.5
    ! ps -o stat= --ppid "$SERVER_PID" | grep -q '^Z'
}

no_interrupted_accept() {
    ! grep -q "Interrupted system call" "$LOG"
}

check "no zombie children are left after 20 clients" no_zombies
check "accept is retried after a signal (no EINTR errors)" no_interrupted_accept
check "server is still running after all those clients" server_is_running

finish
