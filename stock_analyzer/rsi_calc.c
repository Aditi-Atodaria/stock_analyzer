#include <stdio.h>
#include <string.h>
#include "login_authentication.h"

#define MAX_ROW 500

int csvReader(const char *filename, float closePrices[]){
	FILE *file = fopen(filename,"r");
	if(!file){
		printf("! ERROR: Unable to open file %s\n",filename);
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
	//number of data row points 
	
}


float calculateRSI(float closePrices[], int count, int period){
	if(count <= period){
		printf("? Not enought Data to carry out the Calculations");
		return -1;
	}
	
	float gain = 0.0, loss = 0.0;
	
	
	//Step1: We are calculating the average gain and loss from the data
	for(int i = 1; i<= period; i++){
		float change = closePrices[i] - closePrices[i-1];
		if(change>0){
			gain += change;
		}
		else{
			loss -= change;
		}
	}
	
	float avgGain = gain/period;
	float avgLoss = loss/period;
	
	
	//Step2: Calculate the smoothed Relative Srength Index for the rest of the data
	
	for(int i=period +1; i<count;i++){
		float change = closePrices[i] - closePrices[i-1];
		float currentGain = (change > 0) ? change : 0;
		float currentLoss = (change < 0) ? -change : 0;
		
		avgGain = ((avgGain * (period - 1)) + currentGain) / period;
        avgLoss = ((avgLoss * (period - 1)) + currentLoss) / period;
		
		
	}
	
	float RS = 0.0f;
		if (avgLoss == 0) {
		    return 100.0f;  // Prevent division by zero ? RSI becomes 100
		} else {
		    RS = avgGain / avgLoss;
		}
	float RSI = 100.0f - (100.0f / (1 + RS));


    return RSI;
}


int rsi_main(){
	char filename[100];
	float closePrices[MAX_ROW];
	int key;
	
	printf("Enter CSV filename[If its not in the same folder then enter the File Path]: ");
    scanf("%99s", filename);
    
    int count = csvReader(filename,closePrices);
    if (count < 0) return 1;

    int period = 14;
    float rsi = calculateRSI(closePrices, count, period);

    if (rsi >= 0)
        {
        	printf("\n----------------------------\n\n");
        	printf("RSI (%d-day) = %.2f\n", period, rsi);
		}
	
	printf("\n------------------------------\n");
	
	printf("\nContinue? Enter 1:\n");
	scanf("%d",&key);
	
	if(key == 1){
		end();
	}

    return 0;
}
