cat > README.md << 'EOF'
# COMP 3659 Project 2: Static Web Server

## What this project is

For Project 2 we built a small web server in C that runs on Linux. You start it with the program name and a port number. It serves files from the `public/` folder to anyone who connects with a browser or with curl. Each visitor gets their own child process, so the server can handle several client requests at the same time and a slow visitor does not hold up anyone else.

The server understands simple GET requests. If the file exists and the path is safe, it sends the file back with `200 OK`. Otherwise it sends a short error message:

- `400` for a bad or unsafe request
- `404` for a missing file
- `405` for any method other than GET

## Team Members and Contributions

| Member | Part of the server | Contributions |
|--------|--------------------|---------------|
| Ali | Connections (`main.c`, `listener.c`) | Port checking, setting up the listening socket, accepting incoming visitors, creating a child process for each request, cleaning up finished processes, and running automated test scripts for connections |
| Daksh | Requests (`request.c`) | Reading and parsing incoming HTTP requests, validating HTTP methods and versions, extracting requested file paths, handling partial socket reads and writes, generating HTTP response headers and error messages, and writing the client request handler that connects request processing to file serving |
| Aydin | Files (`files.c`) | Path building, path checking, content type detection, file opening, file streaming, and sending the file response |

## How the server works

- **Connections (Ali):** On startup, the server checks that the port is a valid number between 1024 and 65535. It then opens a socket and waits for visitors. For each connection it creates a child process to serve the visitor and goes straight back to waiting, so many visitors can be served at once. When a child finishes, the OS notifies the server, and the server cleans the child up so no zombie processes are left behind. The server also makes sure these notifications do not stop it from accepting more visitors.

- **Requests (Daksh):** The server reads each incoming request and extracts the method, file path, and HTTP version. It checks that the request is valid and passes the file path to the file-handling function. If the request is invalid, the server builds and sends the right error message. It also handles partial reads and writes so requests and responses are processed completely.

- **Files (Aydin):** File handling starts by checking that the requested path is safe. A path is accepted only if it begins with `/`, contains no `..`, and has no further `/` after the leading one. This rejects malformed paths, paths that try to leave the public directory, and paths that try to reach a subfolder. The full path is then built by putting the document root in front of the requested path. The file is opened and checked with `fstat()` to confirm it is a regular file. The content type is set to either `text/html` or `text/plain`. The server responds with `200` on success, `400` for an unsafe path, or `404` if the file cannot be found. Finally, the file is read into a buffer 4096 bytes at a time, written to the client socket, and the file descriptor is closed.

## How we worked together

Before anyone started coding, we agreed in our project memo on how our parts would connect, so each person could build their part without waiting on the others. Everything was kept in a shared GitHub repository, and we aimed to commit at least every other day. This kept everyone's progress visible and avoided one huge merge at the end. Each of us committed only our own files, apart from fixing minor errors in other files when needed. We used a group chat and regular FaceTime calls to stay on top of our progress.

## Building and Running

Requirements: Linux or the course VM, `gcc`, and `make`.

    make            # builds the server
    ./server 8080   # runs it on port 8080
    make clean      # removes the built program

Then open http://localhost:8080/ in a browser, or run:

    curl -i http://localhost:8080/

Stop the server with `Ctrl+C`, or with `kill %<job number>` if it is running as a background job.

## Testing

We tested each part on its own while building it, then tested the full server together. Two automated test scripts check the port handling and the running server, including 20 visitors at once and making sure no zombie processes are left behind:

    make test-args
    make test-listener

We also checked every type of reply by hand with curl. Full details are in our testing document.

## Our own design feature

We planned a logger that would record every request in a `server.log` file: the time, the visitor's address, and whether the request succeeded. We were not able to finish it in time. Getting the core server working and tested across three people's code took longer than expected, and our schedules didn't leave enough time to add a new feature without risking the parts that already worked. It would be the first thing we add next.

## Limitations

- Only GET requests are supported.
- Files must sit directly inside `public/`. Subfolders cannot be accessed.
- Only `.html` and `.txt` files get a proper content type. Other files are sent as raw data.
- Each connection handles one request, then closes.
- HTTP request lines are limited to 4095 bytes.
- The server does not validate all HTTP headers or detect every possible malformed request.
- The server does not support HTTPS.

## AI use

We used AI tools such as Claude Code and Grammarly to understand the project topics better, to divide the workload, and to help make test files.
EOF
