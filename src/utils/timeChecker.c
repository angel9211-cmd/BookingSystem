#include <stdio.h>
#include <time.h>
#include <string.h>
#include "readUtils.h"
#include "timeChecker.h"



int dateCheck(char* date) {
	typedef struct tm Date;
	time_t now = time(NULL);
	Date* today = localtime(&now);
	//if (dateFormatCheck(date)==FALSE) return FALSE;
	Date inputDate;
	//conversione valori della data in interi
	char day[2] = {date[0], date[1]};
	char month[2] = {date[3], date[4]};
	char year[4] = {date[6], date[7], date[8], date[9]};
	sscanf(day, "%d", &inputDate.tm_mday);
	sscanf(month, "%d", &inputDate.tm_mon);
	sscanf(year, "%d", &inputDate.tm_year);
	printf("date check d:%d,m:%d,y:%d\n",inputDate.tm_mday,inputDate.tm_mon,inputDate.tm_year);
	//controllo validità data
	today->tm_year += 1900;
	if (inputDate.tm_year<today->tm_year) return FALSE;
	today->tm_mon++;
	if (inputDate.tm_mon<today->tm_mon) return FALSE;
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
}
