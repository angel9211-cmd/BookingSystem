#include <stdio.h>
#include <time.h>
#include <string.h>
#include "../utils/readUtils.h"
#include "../utils/timeChecker.h"

typedef struct tm Date; 
typedef struct hour {
		int hours;
		int minutes;
		} Time;


int dateCheck(char* date) {              
	time_t now = time(NULL);
	Date* today = localtime(&now);
	Date inputDate;
	//conversione valori della data in interi
	char day[3] = {date[0], date[1]};
	char month[3] = {date[3], date[4]};
	char year[5] = {date[6], date[7], date[8], date[9]};
	sscanf(day, "%d", &inputDate.tm_mday);
	sscanf(month, "%d", &inputDate.tm_mon);
	sscanf(year, "%d", &inputDate.tm_year);
	//controllo validità data
	today->tm_year += 1900;
	if (inputDate.tm_year<today->tm_year) return FALSE;
	today->tm_mon++;
	if (inputDate.tm_mon>today->tm_mon) return FALSE;
	switch(inputDate.tm_mon){
		case 2:
			if (inputDate.tm_mday>28) return FALSE;
			break;
		case 4:
			if (inputDate.tm_mday>30) return FALSE;
			break;
		case 6:
			if (inputDate.tm_mday>30) return FALSE;
			break;
		case 9:
			if (inputDate.tm_mday>30) return FALSE;
			break;
		case 11:
			if (inputDate.tm_mday>30) return FALSE;
			break;
		default:
			if (inputDate.tm_mday>31) return FALSE;
	}
	return TRUE;
}

int dateFormatCheck(char* date){ 
	if (date[2]!='/' || date[5]!='/') return FALSE;
	if (strlen(date)!=10) return FALSE;
	return TRUE;
}

int timeFormatCheck(char* startingTime,char* endingTime){
	if (startingTime[2]!=':' || endingTime[2]!=':') return FALSE;
	if (strlen(startingTime)!=5 || strlen(endingTime)!=5) return FALSE;
	return TRUE;
}
	
void timeCast(char* time, Time timeCasted){
	char timeHour[3] = {time[0],time[1]};
	char timeMinutes[3] = {time[3],time[4]};
	sscanf(timeHour, "%d", &timeCasted.hours);
	sscanf(timeMinutes, "%d", &timeCasted.minutes);
}
	
int timeCheck(char* startingTime,char* endingTime){
	//conversione valori dell'orario in interi
	Time start;
	Time end;
	timeCast(startingTime,start);
	timeCast(endingTime,end);
	printf("start: %d:%d, end: %d:%d",start.hours,start.minutes,end.hours,end.minutes);
	//controllo validità orario
	if (start.hours<0 || start.hours>23) return FALSE;
	if (start.minutes!=30 && start.minutes!=0) return FALSE;
	if (end.hours<0 || end.hours>23) return FALSE;
	if (end.minutes!=30 && end.minutes!=0) return FALSE;
	if (start.hours<end.hours) return FALSE;
	return TRUE;
}

int timeOverlaps(char* startingTime, char* endingTime){

}
