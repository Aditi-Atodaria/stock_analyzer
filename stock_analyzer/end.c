#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include "login_authentication.h"

int end(){
	
	
	int choice = 0;
	int key,i;
	
	printf("Choose a Specific Graph for the calculations:");
	
	const char *options[3] = {
    "HomeScreen",
    "Logout",
    "Exit"
    };
	
	int numOptions = 3;

	while(1){
		system("cls");
		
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
				homeScreen();
				break;
			case 1:
				main();
				break;
			case 2:
				printf("Exiting...\n");
		        exit(0);
		        break;
       		 default:
	            printf("Invalid choice.\n");
	            break;
		}
	
	
	return 0;
}
