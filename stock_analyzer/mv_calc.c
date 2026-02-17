#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "login_authentication.h"

#define MAX_ROW 500

int readCsv(const char *filename, float highPrices[], float lowPrices[], float closePrices[],long volumes[]){
	FILE *file = fopen(filename,"r");
	if(!file){
		printf("! ERROR: Unable to open file %s\n",filename);
		return -1;
	}
	
	char line[256];
	int index = 0;
	
	
	fgets(line, sizeof(line),file);
	
	while(fgets(line, sizeof(line),file) && index < MAX_ROW){
		char date[20];
		float open, high, low, close;
		long volume;
		
		sscanf(line,"%[^,],%f,%f,%f,%f,%ld", date, &open,&high,&low,&close,&volume);
		
		highPrices[index] = high;
		lowPrices[index] = low;
		closePrices[index] = close;
		volumes[index] = volume;
		index++;
	}
	
	fclose(file);
	return index;
}


void calculateVolumeMetrics(long volumes[], int count){
	long totalVolume = 0;
	for(int i = 0; i < count; i++){
		totalVolume += volumes[i];
	}
	
	float avgVolume = (float)totalVolume/count;
	float rvol = (float)volumes[count-1]/avgVolume;
	
	printf("-----------Volume Metrics-----------\n");
	printf("Total Volume:%ld\n",totalVolume);
	printf("Average Volume:%.2f\n",avgVolume);
	printf("Relative Volume(RVOL):%.2f\n",rvol);

	
}


float calculateVWAP	(float high[],float low[], float close[], long volume[], int count){
	double sumPV = 0.0;
	double sumV = 0.0;
	
	for(int i = 0; i<count;i++){
		float typicalPrice = (high[i] + low[i] + close[i])/3.0f;
		sumPV += typicalPrice * volume[i];
		sumV += volume[i];
	}
	
	if(sumV == 0){
		return 0.0f;
	}
	
	return (float)(sumPV/sumV);
	
	
}



int mv_main(){
	char filename[100];
	float highPrices[MAX_ROW], lowPrices[MAX_ROW], closePrices[MAX_ROW];
	long volumes[MAX_ROW];
	int key;
	
	printf("Enter CSV filename(If not in the same folder then enter the File Path):");
	scanf("%99s",filename);
	
	int count = readCsv(filename,highPrices,lowPrices,closePrices,volumes);
	if(count <= 0){
		printf("No valid data found.\n");
		return 1;
	}
	
	calculateVolumeMetrics(volumes,count);
	
	float vwap =  calculateVWAP(highPrices, lowPrices, closePrices,volumes, count);
	printf("\nVolume Weighted Average Price (VWAP):%.2f\n",vwap);
	
	printf("\n------------------------------\n");
	
	printf("\nContinue? Enter 1:\n");
	scanf("%d",&key);
	
	if(key == 1){
		end();
	}
	
	return 0;
	
	
	
}
