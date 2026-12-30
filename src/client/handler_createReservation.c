#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include "../utils/readUtils.h"
#include "handler_createReservation.h"
#include "../utils/timeChecker.h"



void handler_createReservation(int clientFd) {
	char message [100];
	int result[1];
	char input [20];
	
	//scelta risorsa
	readAndPrint(clientFd,message);
	readAndPrint(clientFd,message);
	do {
	//printf("client: aspetto inserimento\n");
	readFromStdin(input);
	write(clientFd,input,strlen(input)+1);
	readAndPrint(clientFd,message);
	read(clientFd,&result,sizeof(int));
	} while (result[0]==FALSE);
	
	//scelta data
	readAndPrint(clientFd,message);
	do {
		readFromStdin(input);
		result[0] = dateFormatCheck(input);
		if (result[0] == FALSE) {
		printf("date format is not correct, try again:\n");
		} else {
			result[0] = dateCheck(input);
			if (result[0] == FALSE) printf("date is not valid, try again:\n");
		}
	} while (result[0] == FALSE);
	write(clientFd,input,strlen(input)+1);
	//scelta orario
	do {
		readAndPrint(clientFd,message);
		readAndPrint(clientFd,message);
		readFromStdin(input);
		write(clientFd,input,strlen(input)+1);
		readAndPrint(clientFd,message);
		readFromStdin(input);
		write(clientFd,input,strlen(input)+1);
		read(clientFd,&result,sizeof(int));
	} while (result[0]==FALSE);
	readAndPrint(clientFd,message);
}
