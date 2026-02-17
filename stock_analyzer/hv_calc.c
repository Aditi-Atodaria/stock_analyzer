#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include "login_authentication.h"

#define MAX_ROW 500

int readerCSV(const char *filename, float closePrices[]){
	FILE *file = fopen(filename,"r");
	if(!file){
		printf("! ERROR: Unable to open file %s\n",filename);
		return -1;
	}
	
	char line[256];
	int index = 0;
	
	fgets(line,sizeof(line),file);
	
	while(fgets(line, sizeof(line), file) && index < MAX_ROW){
		char date[20];
		float open, high, low, close;
		long volume;
		
		sscanf(line,"%[^,],%f,%f,%f,%f,%ld",date,&open,&high,&low,&close,&volume);
		
		closePrices[index++] = close;
	}
	
	fclose(file);
	return index;
}

float calculateHV(float closePrices[], int count, int period){
	if(count <= period){
		printf("! ERROR: Not enough data(need at least %d rows, found %d)\n",period+1,count);
		return -1;
	}
	
	float returns[MAX_ROW];
	int retCount = 0;
	
	for(int i =1; i<count; i++){
		returns[retCount++] = logf(closePrices[i] / closePrices[i-1]);
	}
	
	float sum = 0.0f;
	for(int i = retCount - period; i<retCount;i++){
		sum += returns[i];
	}
	
	float mean = sum / period;
	
	float variance = 0.0f;
	for(int i = retCount - period; i<retCount; i++){
		float diff = returns[i] - mean;
		variance += diff* diff;
	}
	
	variance /= period;
	
	float stdDev = sqrtf(variance);
	float hv = stdDev * sqrt(252.0f); 
		
	return hv * 100.0f;
	}
	
int hv_main(){
	char filename[100];
	float closePrices[MAX_ROW];
	int period = 10;
	int key;
	
	key = getchar();
	
	printf("Enter CSV filename(If not in the same folder then enter the File Path):");
	scanf("%99s",filename);
	
	int count = readerCSV(filename,closePrices);
	if(count < 0){
		return 1;
	}
	
	float hv = calculateHV(closePrices,count,period);
	if(hv >= 0){
		printf("\n----------------------------\n\n");
		printf("10-Day Historical Volatility = %.2f%%\n",hv);
	}
	
	printf("\n------------------------------\n");
	
	printf("\nContinue? Enter 1:\n");
	scanf("%d",&key);
	
	if(key == 1){
		end();
	}

	
	return 0;
}
