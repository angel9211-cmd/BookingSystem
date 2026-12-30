#include <stdio.h>
#include <fcntl.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include "../utils/readUtils.h"
#include "../utils/timeChecker.h"


int lock = 1;

//TODO:
// verificare se ha senso chiedere le info lato client o fare richiesta
// qui e controllo là, si può allora fare anche controllo credenziali
	

void createReservation(int clientFd, char* username) {
	int id;
	char resource [20];
	char date[11];
	char startingTime[6];
	char endTime[6];
	char reservationState;
	int result[1];
	
	// 1. chiedere tutte le info necessarie
	// a. controllo degli input
	// b. creare view sulla risorsa e controllare orari
	// 2. verificare nessun altro stia scrivendo
	// 3. scrittura effettiva
	
	// 1
	//scelta della risorsa da prenotare
	char* message = "Choose a resource to reserve from the list below:\n";
	write(clientFd,message,strlen(message)+1);
	int resourcesFd=open("../resources.txt",O_RDONLY);
	char* file=fileIntoString(resourcesFd);
	write(clientFd,file,strlen(file)+1);
	do {
		readIntoString(clientFd,resource);
		result[0] = elementExists(resourcesFd,resource);
		if (result[0]==FALSE) {
			message = "resource not found, try again:\n";
			write(clientFd,message,strlen(message)+1);
			lseek(resourcesFd,0,SEEK_SET);
		} else {
			message = "resource choosen correctly\n";
			write(clientFd,message,strlen(message)+1);
		}
		write(clientFd,result,sizeof(int));
	} while (result[0]==FALSE);
	close(resourcesFd);
	//scelta della data
	message = "choose a date for your reservation in this format:\n"
			  "dd/mm/yyyy\n";
	write(clientFd,message,strlen(message)+1);
	readIntoString(clientFd,date);
	printf("server: data selezionata -> %s\n",date);
	//scelta orario
	message = "choose a starting hour for your reservation in one of these formats:\n"
			  "1) hh:00\n"
			  "2) hh:30\n";
	do {
		write(clientFd,message,strlen(message)+1);
		message = "staring time:\n";
		write(clientFd,message,strlen(message)+1);
		readIntoString(clientFd,startingTime);
		message = "ending time:\n";
		write(clientFd,message,strlen(message)+1);
		readIntoString(clientFd,endTime);
		result[0] = timeFormatCheck(startingTime,endTime);
		if (result[0] == FALSE) {
			message = "time format is not correct,try again\n";
		} else {
			result[0] = timeCheck(startingTime,endTime);
			if (result[0] == FALSE){
				message = "inserted hour is not valid,try again\n";
			} else {
				result[0] = timeOverlaps(startingTime,endTime);
				if (result[0] == FALSE){
				message = "chosen hour overlaps with an other existing reservation\n"
						  "please choose a different one:\n";
				}
			}
		}
		write(clientFd,result,sizeof(int));
	} while(result[0]==FALSE);
	message = "hour chosen correctly\n";
	write(clientFd,message,strlen(message)+1);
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
