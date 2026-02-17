#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include "login_authentication.h"

int homeScreen(){
	
	printf("Home Screen");
	
	int choice = 0;
	int key,i;
	
	printf("Choose a Specific Graph for the calculations:");
	
	const char *options[5] = {
    "Volume Bars",
    "Relative Strength Index (RSI)",
    "MACD (Moving Average Convergence Divergence)",
    "VIX (Volatility Index) Chart",
    "Exit"
    };
	
	int numOptions = 5;

	while(1){
		system("cls");
		
		printf("\n-----------------------Home Screen-----------------------\n\n");
		
		printf("Choose an option for calculations(Enter up or down arrow key):\n\n");
		
		for(i=0;i<numOptions;i++){
			if(i == choice){
				printf("> %s <\n", options[i]);
			}
			else{
				printf("   %s\n",options[i]);
			}
			
			}
			key = getch();
			
			if(key == 72){
				choice = (choice -1 + numOptions) % numOptions;
			}
			else if(key == 80){
				choice = (choice + 1)% numOptions;
			}
			else if(key == 13){
				break;
			}
				
			
		}
		
		system("cls");
	    printf("You selected: %s\n", options[choice]);
	    
	
		switch(choice){
			case 0:
				mv_main();
				break;
			case 1:
				rsi_main();
				break;
			case 2:
				macd_main();
				break;
			case 3:
				hv_main();
				break;
			case 4:
				printf("Exiting...\n");
		        exit(0);
		        break;
       		 default:
	            printf("Invalid choice.\n");
	            break;
		}
	
	
	return 0;
}
