#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/wait.h>
#include <netinet/in.h>

#include "listener.h"
#include "request.h"

#define DOCUMENT_ROOT "public"
#define BACKLOG 16

static void reap_children(int sig)
{
	(void)sig;
    	int saved_errno = errno;

    	while (waitpid(-1, NULL, WNOHANG) > 0) {
        /* keep reaping until no finished children are left */
    }

    	errno = saved_errno;
}

static int install_reaper(void)
{
    	struct sigaction sa;
    	memset(&sa, 0, sizeof sa);
    	sa.sa_handler = reap_children;
    	sigemptyset(&sa.sa_mask);
    	sa.sa_flags = SA_NOCLDSTOP;

    	if (sigaction(SIGCHLD, &sa, NULL) < 0) 
	{
        	perror("sigaction");
        	return -1;
    	}
    	return 0;
}

static int open_listener(int port)
{
    	int fd = socket(AF_INET, SOCK_STREAM, 0);
    	if (fd < 0) 
	{
        	perror("socket");
        	return -1;
    	}

    	int yes = 1;
    	if (setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof yes) < 0) 
	{
        	perror("setsockopt");
        	close(fd);
        	return -1;
    	}

    	struct sockaddr_in addr;
    	memset(&addr, 0, sizeof addr);
    	addr.sin_family = AF_INET;
    	addr.sin_addr.s_addr = htonl(INADDR_ANY);
    	addr.sin_port = htons(port);

    	if (bind(fd, (struct sockaddr *)&addr, sizeof addr) < 0) 
	{
        	perror("bind");
        	close(fd);
        	return -1;
    	}

    	if (listen(fd, BACKLOG) < 0) 
	{
        	perror("listen");
        	close(fd);
        	return -1;
    	}

    	return fd;
}

int run_server(int port)
{
    	if (install_reaper() < 0) 
	{
        	return -1;
    	}

    	int listen_fd = open_listener(port);
    	if (listen_fd < 0) 
	{
        	return -1;
    	}

    	printf("Serving files from %s on port %d\n", DOCUMENT_ROOT, port);
    	fflush(stdout);

    	for (;;) 
	{
        	int client_fd = accept(listen_fd, NULL, NULL);
        	if (client_fd < 0) 
		{
            		if (errno == EINTR) 
			{
                		continue;    /* a signal woke us up; just wait again */
            		}
            		perror("accept");
            		continue;
        	}

        	pid_t pid = fork();
        	if (pid < 0) 
		{
            		perror("fork");
            		close(client_fd);
            		continue;
        	}

        	if (pid == 0) 
		{
            	/* child: serve this one client, then exit */
            		close(listen_fd);
           		handle_client(client_fd, DOCUMENT_ROOT);
            		close(client_fd);
            		exit(0);
        	}

        	/* parent: the child has the client now */
       	 	close(client_fd);
    	}
}
