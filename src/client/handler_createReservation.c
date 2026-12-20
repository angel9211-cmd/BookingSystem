#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include "readUtils.h"
#include "handler_createReservation.h"



void handler_createReservation(int clientFd) {
	char message [100];
	int exists[1];
	char resource [20];
	
	readAndPrint(clientFd,message);
	readAndPrint(clientFd,message);
	do {
	//printf("client: aspetto inserimento\n");
	readFromStdin(resource);
	write(clientFd,resource,strlen(resource)+1);
	readAndPrint(clientFd,message);
	read(clientFd,&exists,sizeof(int));
	} while (exists[0]==FALSE);
}
