#include <stdio.h>
#include <string.h>
#include "login_authentication.h"

#define MAX_ROW 1000

int readCSV(const char *filename,float closePrices[]){
	FILE *file = fopen(filename,"r");
	if(!file){
		printf("! ERROR: Unable to open the file %s \n", filename);
		return -1;
	}
	
	char line[256];
	int index = 0;
	
	//To skip the first label of data, cause we dont want any labels in the calculations
	fgets(line,sizeof(line),file);
	
	while(fgets(line, sizeof(line),file) && index < MAX_ROW){
		char date[20];
		float open, high, low, close;
		long volume;
		
		sscanf(line,"%[^,],%f,%f,%f,%f,%ld",date,&open,&high,&low,&close,&volume);
		
		closePrices[index++] = close;
	}
	
	fclose(file);
	return index;
}


float calculateEMA(float prevEMA, float price, int period){
	float multiplier = 2.0f/(period + 1);
	return((price - prevEMA) * multiplier) + prevEMA;
}


int macd_main(){
	char filename[100];
	float closePrices[MAX_ROW];
	int key;
	
	printf("Enter the CSV filename(If not in the same folder then enter the File Path):");
	scanf("%99s",filename);
	
	int count = readCSV(filename,closePrices);
	if(count <= 0) return 1;
	
	int shortPeriod = 12;
	int longPeriod = 26;
	int signalPeriod = 9;
	
	float ema12 = closePrices[0];
	float ema26 = closePrices[0];
	float macd = 0.0f;
	float signal = 0.0f;
	float histogram = 0.0f;
	
	for(int i =1; i<count ; i++){
		ema12 = calculateEMA(ema12, closePrices[i],shortPeriod);
		ema26 = calculateEMA(ema26, closePrices[i],longPeriod);
		
		float prevMACD = macd;
		macd = ema12 - ema26;
		
		
		if(i == 1){
			signal = macd;
		}
		else{
			signal = calculateEMA(signal,macd,signalPeriod);
		}
		
		histogram = macd-signal;
	}
	
	//Printing thr final values
	printf("\nFinal MACD Results:\n");
	printf("MACD:%.4f\n",macd);
	printf("Signal:%.4f\n",signal);
	printf("Histogram:%.4f\n",histogram);
	
	
	printf("\n------------------------------\n");
	
	printf("\nContinue? Enter 1:\n");
	scanf("%d",&key);
	
	if(key == 1){
		end();
	}
	
	return 0;
}
