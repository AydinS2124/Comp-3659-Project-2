#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "files.h"
#include "request.h"

int parse_request_line(int client_fd, char *path, size_t path_size)
{
    //client_fd is the connection to the browser
    //path is where we store the requested file
    
    char buffer[4096];
    char temp_path[4096];
    ssize_t bytes_read;
    char method[16];
    char version[16];
    int http_req_no = 0;
    char *line_end = 0;
    size_t total_read = 0;


    while (line_end == 0)
    { 
        if ((4095 - total_read) <= 0)
            return 400;
        
        bytes_read = read(client_fd, buffer + total_read, 4095 - total_read);
        //where to read from, where to store data, max bytes to read

        if (bytes_read <= 0) 
        {
            perror("read");
            return -1;
        }

        total_read += bytes_read;
        buffer[total_read] = '\0'; // Null-terminate the buffer
        line_end = strstr(buffer, "\r\n");
    }

    *line_end = '\0';


    http_req_no = sscanf (buffer, "%15s %4095s %15s", method, temp_path, version);
    
    if (http_req_no < 3)
        return 400;
    
    if (strcmp("GET", method) != 0)    
        return 405; 

    if (strcmp("HTTP/1.0", version) != 0 && strcmp("HTTP/1.1", version) != 0)
        return 400;

    if ('/' != temp_path[0])
        return 400;

    //ayden to check whether the file exists or not

    if (strlen(temp_path) >= path_size)
        return 400;

    strcpy (path ,temp_path);

    return 0;
}

int write_all (int client_fd, const char *data, size_t length)
{
    size_t  total_written = 0;
    ssize_t bytes_written = 0;

    while (total_written < length)
    {
       bytes_written = write (client_fd, data + total_written, length - total_written); 

       if (bytes_written == 0 || bytes_written == -1)
            return -1;

        total_written += bytes_written;
    }

    return 0;
}


int send_error_response(int client_fd, int status)
{
    char error_txt[50];
    char response[1024];
    int  response_length = 0;
    char allow_header[30] = "";
    

    if (status == 400)
    {
        strcpy(error_txt, "Bad Request");
    }

    else if (status == 404)
    {
       strcpy(error_txt, "Not Found");
    }

    else if (status == 405)
    {
        strcpy(error_txt, "Method Not Allowed");
        strcpy(allow_header, "Allow: GET \r\n");
    }
    
    else
    {
        status = 500;
        strcpy(error_txt, "Internal Server Error"); 
    }
    
    
    response_length = snprintf(response, 1024,
        "HTTP/1.0 %d %s \r\n"
        "Content-Type: text/plain \r\n"
        "Content-Length: %zu \r\n"
        "Connection: close \r\n"
        "%s"
        "\r\n"
        "%s",
        status, error_txt, strlen(error_txt), allow_header, error_txt);

    if (response_length < 0 || response_length > 1023) 
        return -1;


    int write_check = write_all(client_fd, response, response_length);
    
    if (write_check != 0)
        return -1;


    return 0;

}

int handle_client (int client_fd, const char *document_root)
{
    char path [4096];
    int result;

    result = parse_request_line(client_fd, path, 4096);

    if (result == -1)
        return -1;
    else if (result > 0)
        return send_error_response(client_fd, result);
    else
        return send_file_response(client_fd, document_root, path);
}