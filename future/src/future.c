/*File: future.c*/
#include <stdio.h>
#include <stdlib.h>
typedef struct listnode *Listptr;
struct listnode {
    int data;
    Listptr next;
};

void insert_at_start(Listptr *list, int data){
    Listptr newnode =malloc (sizeof(struct listnode)); 
    if (newnode==NULL){
        printf("Failed to allocate memory\n");
        return;
    }
    newnode->data = data;
    newnode->next = *list;
    *list=newnode;
    return;
}
double moving_average(Listptr list, long long int window_size){
    if (list == NULL ) {
        return 0; // If the list is empty, return 0 as average
    }
    double sum = 0;
    double count = 0;
    double average;
    Listptr current = list;
    while (current != NULL && count<window_size) {
        sum += current->data; 
        count++; 
        current = current->next; 
    }
    if (count < window_size) {
        printf("Window is too large!\n");
        return 1; // Return 0 to indicate an error
    }
    average= sum / count;
    return average; 
}

int main  (int argc, char *argv[]){
    if (argc != 2 && argc!=4) {
        printf("Usage: %s <filename> [--window N (default: 50)]\n", argv[0]);
        return 1;
    }
    FILE *fileptr = fopen("values.txt", "r");
    if (fileptr == NULL) {
        // If the file cannot be opened, print an error and exit
        fprintf(stderr,"Failed to open this file\n");
        return 1;
    }
    
    long long int window_size=50; //Default window size
    if (argc==4){
        window_size=atoll(argv[3]);
    }
    if (window_size>50){
	printf("Failed to allocate window memory\n");
	return 1;
    }
    if (window_size<1){
        printf("Window too small!\n");
        return 1;
    }

    double i;
    Listptr list=NULL;
    while (fscanf(fileptr, "%le", &i) == 1){
        insert_at_start(&list,i);
    }
    if (moving_average(list, window_size)!=1){
    printf("The moving average is: %f \n", moving_average(list, window_size));
    }
    fclose(fileptr);
    free(list);
return 0;   

} 
