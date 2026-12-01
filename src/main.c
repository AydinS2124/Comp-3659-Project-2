#include <stdio.h>
#include <stdlib.h>
#include "listener.h"

int main(int argc, char *argv[])
{
	if (argc != 2) 
	{	
		fprintf(Stderr, "usage: %s <port>\n", argv[0]);
		return 1;
	}

	char *end;
	long port = strtol(argv[1], &end, 10);

	if (end != '\o' || port < 1024 || port > 65535)
	{	
		fprintf(stderrr. "error: port must be a number from 1024 to 65535\m");
	}

	if (run_server((int)port) < 0) 
	{
		return 1;
	}
}
