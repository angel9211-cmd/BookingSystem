#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include "readUtils.h"

//TODO: quando legge da reservations non copia anche l'id
// creare versione generalizzata di 'Exists' per anche le risorse

char currentCharFile[1];

//legge da file e stampa a video in locale
void readAndPrint(int fd, char* buffer) {
	int end;
	do {
		end = read(fd,buffer,1);
		printf("%c",buffer[0]);
	} while (end>0 && (*buffer++)!='\0');
}


//legge da file e salva su buffer
void readIntoString(int fd, char* buffer) {
	int end;
	do {
		end = read(fd,buffer,1);;
	} while (end!=0 && *buffer++!='\0');
}

// mette il contenuto di un file in una stringa
// restituisce il puntatore alla sttringa
char* fileIntoString(int fd) {
	int fileSize;
	char counter[1];
	while(read(fd,counter,1)!=0){
		fileSize++;
	}
	char* fileBuffer = calloc(fileSize+1,sizeof(char));
	lseek(fd,0,SEEK_SET);
	read(fd,fileBuffer,fileSize);
	fileBuffer[fileSize+1] = '\n';
	lseek(fd,0,SEEK_SET);
	return fileBuffer;
	
}

//legge da input e salva su buffer
void readFromStdin(char* buffer) {
	int end;
	do {
		end = read(0,buffer,1);
	} while (end>0 && (*buffer++)!='\n');
	buffer[-1]='\0';
}

//sposta il puntatore di k righe in avanti
void changeLine(int fd, int k) {	
	for (int i=0;i<k;i++) {
		while(currentCharFile[0]!='\n') {
			read(fd,currentCharFile,1);
		}
	}
}

//sposta il puntatore di k campi in avanti
void skipToField(int fd, int k) {
	for (int i=0;i<k;i++) {
		while(currentCharFile[0]!='|') {
			read(fd,currentCharFile,1);
		}
		read(fd,currentCharFile,1);
	}
}

//sposta il puntatore all'inizio del record
void backToStartField(int fd) {
	int offset = 1;
	while(currentCharFile[0]!='\n' && offset!=0 ) {
		offset=lseek(fd,-2,SEEK_CUR);
		read(fd,currentCharFile,1);
	}
	lseek(fd,-1,SEEK_CUR);
}

//verifica l'esistenza di un certo elemento nel file in input
int elementExists(int fd, char* element){
	int i=0;
	do {
		if(read(fd,currentCharFile,1)==0) return FALSE;
		if (currentCharFile[0]!=element[i]) {
			if(currentCharFile[0]==' ')return FALSE;
			changeLine(fd,1);
			i=-1;
			}
		i++;
	} while (element[i]!='\0');
	if(read(fd,currentCharFile,1)!=0){
		if (currentCharFile[0]!=' ' && currentCharFile[0]!='\n') return FALSE;
	}
	return TRUE;
}

int elementExistsTest(int fd, char* element){
	int i=0;
	do {
		if(read(fd,currentCharFile,1)==0) return FALSE;
		printf ("ho letto %c, confronto con %c\n",currentCharFile[0],element[i]);
		if (currentCharFile[0]!=element[i]) {
			if(currentCharFile[0]==' ')return FALSE;
			changeLine(fd,1);
			i=-1;
			}
		i++;
	} while (element[i]!='\0');
	if(read(fd,currentCharFile,1)!=0){
		if (currentCharFile[0]!=' ' && currentCharFile[0]!='\n') return FALSE;
	}
	return TRUE;
}

//confronta ciò che legge dal file con una stringa passata
int confrontFromFile(int fd, char* inputString) {
	int i=0;
	while (inputString[i]!='\0'){
		read(fd,currentCharFile,1);
		if(currentCharFile[0]!=inputString[i]) return FALSE;
		i++;
	}
	if (i==0) return FALSE;
	return TRUE;
}

//controlla che all'interno della stringa in input ci siano spazi
int searchSpaces(char* string) {
	int i;
	for(i=0;i<strlen(string)+1;i++) {
		if(string[i]==' ') return FALSE;
	}
	return TRUE;		
}
