#include <stdio.h>
#include <fcntl.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include "readUtils.h"

//ha senso verificare che non si scontrino in scrittura?
int lock = 1;

//TODO: controllare la struct già fatta di C per le date
// verificare se ha senso chiedere le info lato client o fare richiesta
// qui e controllo là, si può allora fare anche controllo credenziali


typedef struct date {
		int day;
		int month;
		int year;
	} Date;
	
typedef struct time {
		int hours;
		int minutes;
	} Time;

void createReservation(int clientFd, char* username) {
	char id [5];
	char resource [20];
	Date reservationDate;
	Time startingTime;
	Time endTime;
	char reservationState;
	int exists[1];
	
	// 1. chiedere tutte le info necessarie
	// a. controllo degli input
	// b. creare view sulla risorsa e controllare orari
	// 2. verificare nessun altro stia scrivendo
	// 3. scrittura effettiva
	
	// 1
	char* message = "Choose a resource to reserve from the list below:\n";
	write(clientFd,message,strlen(message)+1);
	int resourcesFd=open("../resources.txt",O_RDONLY);
	char* file=fileIntoString(resourcesFd);
	write(clientFd,file,strlen(file)+1);
	do {
		readIntoString(clientFd,resource);
		exists[0] = elementExists(resourcesFd,resource);
		if (exists[0]==FALSE) {
			message = "resource not found, try again:\n";
			write(clientFd,message,strlen(message)+1);
			lseek(resourcesFd,0,SEEK_SET);
		} else {
			message = "resource choosen correctly\n";
			write(clientFd,message,strlen(message)+1);
		}
		write(clientFd,exists,sizeof(int));
	} while (exists[0]==FALSE);
	close(resourcesFd);
	printf("hai scelto %s\n",resource);
	/*
	//2
	while(lock<1) {
	char* message;
	sleep(1);
	}
	//3
	lock--;
	int reservationsFd = open("../reservations.txt",O_WRONLY);
	// scrittura
	close(reservationsFd);
	lock++;
	*/
}
