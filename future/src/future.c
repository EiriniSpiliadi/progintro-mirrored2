/*File: future.c*/
/*Author: Eirini Spiliadi*/
/*This program describes the Simple Moving Average algorithm, which is used in order to predict future results.*/

#include <stdio.h>
#include <stdlib.h>			//This library is used for the functions: malloc and atoll
typedef struct listnode *Listptr;	//The command typedef is used to define our own struct.
//In this case, our struct ("listnode"), is used in order to create a list.
struct listnode {
    double data;
    Listptr next;
};

//This (void) function is called:insert_at_start
//With this function, every new data given from the user are inserted at the beginning of the list. 
void insert_at_start(Listptr *list, double data){
    Listptr newnode =malloc (sizeof(struct listnode)); 	//The size of the new node is: sizeof(struct listnode). 
    if (newnode==NULL){
        printf("Failed to allocate memory\n");		//This message indicates that malloc (memory allocation) failed to allocate the required memory.
        return;
    }
    newnode->data = data;				//The data are inserted to the new node.
    newnode->next = *list;				//The pointer for the list is showing to the next position. 
    *list=newnode;					//The list is now showing to the next node.
   
     return;
}
//End of the function: insert_at_start

//This following function is called: moving_average
//With this function, we are calculating the Simple Moving Average of certain numbers, given a specific window size (=a number that indicates the average that we are counting, starting 
//from the end of tyhe series of numbers that are given).
double moving_average(Listptr list, long long int window_size){
    if (list == NULL ) {				// If the list is empty, 
        return 0;     					// return 0 as average.
    }
    double sum = 0;					//Declaration of a variable for the total
    double average;					//Declaration of a variable for the average that we are going to calculate.
    Listptr current = list;				//This command represents the current node that we are on.
    long long int count=0;				//Declaration of a variable to save the number of nodes that exist.
    double* window = malloc(window_size * sizeof(double));
    if (window == NULL) {
        printf("Failed to allocate window memory\n");
        return 1;  // Returning an error value to indicate failure
    }
    while (count<window_size) {				//While the number of the nodes does not overtake the window size (given from the user)
        sum += current->data;				//the total will be increased by data.
        current = current->next;			//The current node will be now equaled to the next node
	count++; 					//and number of nodes will be increased (+1).
    }
    average= sum / window_size;				//Calculation of the average.
    free(window); 
    return average; 					//The average is returned to the main function.
}
//End of function: moving_average


int main  (int argc, char *argv[]){			//The commands argc and argv are used in order to check how many numbers are provided by the user and 
							//to list this arguments, respectively.
    if (argc != 2 && argc!=4) {				//The arguments can be either 2 (the name of the program and the filename)
							//or 4 (the name of the program, the filename, the word "window" and the size of the window).
        printf("Usage: %s <filename> [--window N (default: 50)]\n", argv[0]);
        return 1;					//Otherwise, the program should be terminated with the exit code: 1
    }
    FILE *fileptr = fopen(argv[1], "r");		//A file, which will be our second argument, is opened in read mode. 
    if (fileptr == NULL) {				// If the file cannot be opened, 
        fprintf(stderr,"Failed to open this file\n");	//print the standard error message 
        return 1;					//and the program is terminated with the exit code: 1
    }
    int j;						//Declaration of a counter.
    if (fscanf(fileptr, "%d", &j)==-1){			//fscanf is used to read the formatted input from the given file.
	    						//If the file is empty,
	fprintf(stderr, "This file is empty!\n");	//print the standard error message  
	fclose(fileptr);				//close the file and 
	return 1;
    }
    fseek(fileptr, 0, SEEK_SET);			//We start the procedure of reading a file all over again.
    long long int window_size=50; //Default window size
    if (argc==4){					//If the arguments are exactly 4,
        window_size=atoll(argv[3]);			//then the fourth one, which will be the window size,   
							//will be converted from string to long long integer, using the function: atoll.
    }
    if (window_size<1){					//If the window size is smaller than 1, 
        fprintf(stderr,"Window too small!\n");		//print the standard error message 
	fclose(fileptr);				//then the file closes
        return 1;					//and the program is terminated with the exit code: 1
    }

    double i;						//Declaration of a variable that represents the data that are going to be inserted.
    long long int count=0;				//Declaration of a variable that counts how many times the insertion has been accomplished.
    Listptr list=NULL, temp;				//At the beginning, the list must be empty.
							//The variable temp represents the node we are currently on (and it is temporary).
    while (feof(fileptr)==0){
     if	(fscanf(fileptr, "%lf", &i)==1){		//If fscan is successful,
        insert_at_start(&list,i);			//then the data i are inserted to the list, using the function: insert_at_start
	count++;					//and the variable count is increased (+1).
     }
    }
    if (count < window_size) {				//If the window size is larger than the window given,
        fprintf(stderr,"Window is too large!\n");
        fclose(fileptr);				//then the file closes
        return 1; 					//and the program is terminated with the exit code: 1
    }
    if (moving_average(list, window_size)!=1){
    	printf("%.2f \n", moving_average(list, window_size));            //the moving average is printed.
    }
    else{
    	printf("Failed to allocate window memory\n");			//otherwise, the program could not allocate the size of the window
    }
    temp=list; 						//This command indicates that the pointer concerning the list, is temporarily saved with the help of the variable:temp.
    while (temp!=NULL){					//While the list is not empty,
	Listptr temp_node = temp;
        temp=temp->next;				//the variable temp is showing to the next node.
	free(temp_node);
    }
    fclose(fileptr);					//the file closes 
return 0;   						//The program is terminated with the exit code: 0

} 
//End of the program
