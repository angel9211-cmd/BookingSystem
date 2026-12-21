#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include "readUtils.h"
#include "handler_createReservation.h"
#include "timeChecker.h"



void handler_createReservation(int clientFd) {
	char message [100];
	int exists[1];
	char input [20];
	
	//scelta risorsa
	readAndPrint(clientFd,message);
	readAndPrint(clientFd,message);
	do {
	//printf("client: aspetto inserimento\n");
	readFromStdin(input);
	write(clientFd,input,strlen(input)+1);
	readAndPrint(clientFd,message);
	read(clientFd,&exists,sizeof(int));
	} while (exists[0]==FALSE);
	
	//scelta data
	readAndPrint(clientFd,message);
	int valid;
	do {
		readFromStdin(input);
		valid = dateFormatCheck(input);
		if (valid == FALSE) printf("date format is not valid, try again:\n");
		valid = dateCheck(input);
		if (valid == FALSE) printf("date is not valid, try again:\n");
	} while (valid == FALSE);
	write(clientFd,input,strlen(input)+1);
}
