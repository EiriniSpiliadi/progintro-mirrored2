/*File: jabbamaps.c*/
/*Author: Eirini Spiliadi*/
/*This program describes the Travelling Salesman Problem, in other words we are trying to find the best way to visit every single city with the minimum kilometric cost.*/ 
#include <stdio.h>	
#include <string.h>	//This library is used for the functions: strcmp and strcpy
int distance[64][64];	//Array, in which we store the data given from the file.
int path[64][64];   //Path table to store next city 
int visited_cities[64][64];	//Array, which stores how many times have we visited a city.


//The following function is called: TSP.
//This function is used to check if a city has been visited.
int TSP(int bitmask, int pos, int n) {      //The variable pos indicates the position that we are on.
//The variable bitmask indicates which cities have been visited. Each bit in bitmask reprsents a city. If bitmask==0, the city hasn't been visited.
//The variable n represents how many cities are there.
    if (bitmask == ((1 << n ) - 1)) {		//If bitmask is equaled to (1<<n)-1 [which means that we move to the city (1<<n)-1] {(1<<n)--> left shift}
	    					//The purpose of the operation(1<<i) is to mark city i as visited
        return distance[pos][0];  		// Complete the trip going to the starting city
    }
    if (visited_cities[pos][bitmask] != -1) {	// If this state has already been computed, 
        return visited_cities[pos][bitmask];	// return it as it is.
    }

    int d = 10000000;  				// We initialize our answer with a large number (in order to find the minimum).
    int i;					//Decleration of a counter.
    int next_d=0;				//Declaration of a variable for the next distance that we are going to concern, if this distance is smaller from our first(d)
    // Explore all possible next cities
    for (i = 0; i < n; i++) {
        if (i != pos && (bitmask & (1 << i)) == 0) {	 // If city i hasn't been visited and i is not the current city
							//(The purpose of the operation(1<<i) is to mark city i as visited)
            next_d = distance[pos][i] + TSP(bitmask | (1 << i), i, n);		 // we are calculating the minimum cost recursively.
										//The symbol | represents the operation OR Bitwise
	    //The bitwise OR operation ensures that the i-th city is added to the set of visited cities without altering other cities that have already been visited.
	    //bitmask | (1 << i) modifies the bitmask by setting the i-th bit to 1, which indicates that city i has been visited
	    //The expression TSP(i, bitmask | (1 << i)); is used to recursively solve the TSP problem by moving to city i and updating the bitmask to indicate that city i has been visited.
            if (next_d < d) {						// If the distance that we found is smaller from our first,
                d = next_d;  			// Update the minimum cost
                path[bitmask][pos] =i;   	// Then, we store the next city that we are going to visit
            }
        }
    }

    visited_cities[pos][bitmask] = d;		 // Then, we store the above result for the current city in the array visited cities.
    return d;					// and we return this distance.
}
//End of function: TSP

void printPath(int n, char cities[64][100]) {		//The variable n represents the number of cities(given from the main function)
							//The array cities[64][100] stores the names of the cities (max:64) (each one has no more characters than 100)
    int bitmask = 1;  					//Start with the bitmask where only the start city is visited
    int pos = 0;					//This variable represents the position we are on. 
    long long int total_cost=0;				//Declaration of a variable to calculate the total cost.
    int next_pos=0;					//This variable represents our next position.
    
    printf("We will visit the cities in the following order:\n");		//The message that we want is printed.
    printf("%s", cities[pos]);  						//The starting city is printed.
    while (bitmask != (1 << n) -1) {			// This while statement is used in order to visit the next cities in the optimal path
        next_pos = path[bitmask][pos]; 			// Get the next city in the path that we want to be printed.
        long long int travel_cost = distance[pos][next_pos];  			// Adding the current distance to the total cost
        printf(" -(%lld)-> %s", travel_cost, cities[next_pos]);  		// The distance and the next city are printed.
	total_cost+=travel_cost;						//The travel_cost will be added to the total_cost
        bitmask |= (1 << next_pos);  						//Updating the bitmask to include the new city
        pos = next_pos;  						        // Moving on to the next city
    }
    long long int cost2=distance[pos][0];					//Adding the cost to return to the first city
    printf("-(%lld)-> %s\n", cost2, cities[0]);					//The cost of this specific city from the starting point is printed.
    total_cost+=cost2;								//The cost of this specific city from the starting point is added to the total cost.
    printf("Total cost: %lld\n", total_cost);					//The total cost is printed.
return;
}
//End of (void) function: printPath


int main (int argc, char *argv[]){						//The commands argc and argv are used in order to check how many numbers are provided by the user and 
										//to list this arguments, respectively.
    char cities[64][100];							//This array is used in order to store the names of the cities (max:64) (each one has no more characters than 100)
    int n=0;    								//Number of cities
    if (argc != 2){								//The arguments that are provided from the user must be exactly 2: the file that we are going to compile and 
	    									//the filename that we are going to use as out input.
        printf("Usage: %s <filename>\n", argv[0]);				
        return 1;								//Otherwise, the program should be terminated with the exit code: 1
    }
    FILE *fileptr = fopen(argv[1], "r");
    if (fileptr == NULL) {							// If the file cannot be opened, 
        fprintf(stderr,"Failed to open this file\n");				//print the standard error message and 
        return 1;								//and the program is terminated with the exit code: 1
    } 
    int i, j;									//Declaration of two variables, whih represent two counters.
    for (i = 0; i < 64 ; i++) {
        for (j = 0; j < 64; j++) {
                visited_cities[i][j]=-1;					//We initialize the array with the visited cities with the value -1.
        }
    }
    char line[200];								//This array represents how many lines does our file have.
    while (fgets(line, sizeof(line), fileptr)!=NULL){				//The fgets function is used in order to read the given number of characters
	    									// of a line from input stream and stores it into the specified string
        char city1[100],city2[100];						//The format of the file is: city1-city2:distance. This means that the arrays are used to store city1 and city2, respectively. 
        long long int dist;							//Declaration of a variable representing the distance.
        if (fscanf(fileptr, "%[^-]-%[^:]: %lld", city1, city2, &dist)!=EOF){	//fscanf is used to read the formatted input from the given file.
        int position_1 = 0;							//Initializing the variable representing the position for the first city.
        int position_2 = 0;							//Initializing the variable representing the position for the second city.
        for (i=0; i<n; i++){							
            if(strcmp(city1, cities[i])==0){					//If the first city that we read from the file and the city that we are currently checking are the same, 
                position_1=i;							//then the position that we found this is i (we are going to check the next one)
                break;
            }
        }
        if (position_1 == 0 ) {							//If, on the other hand, the position has not changed, which means that this city has not been visited before,  
            if (n < 64) {  							//given the fact that the maximum size of our array is 64,
                strcpy(cities[n], city1);					//then we copy this city to our array. 
                position_1 = n++;} 						//This means that a city is added, which results to n++.
            else {
                printf("Maximum number of cities: 64\n");
                return 1;  							//Otherwise, the program should be terminated with the exit code: 1
            }
        }
            // Find or add city2
        for (i = 0; i < n; i++) {						
            if (strcmp(city2, cities[i]) == 0) {				//Respectively, if the second city that we read from the file and the city that we are currently checking are the same,
                position_2 = i;							//then the position that we found this is i (we are going to check the next one)
                break;
            }
        }
        
        if (position_2 == 0) {							//If, on the other hand, the position has not changed, which means that this city has not been visited before, 
            if (n < 64) {  							//given the fact that the maximum size of our array is 64,
                strcpy(cities[n], city2);					//then we copy this city to our array. 
                position_2 = n++;						//This means that a city is added, which results to n++.
            }
            else {
                printf("Maximum number of cities: 64\n");
                return 1;  							//Otherwise, the program should be terminated with the exit code: 1
            }
        }
        distance[position_1][position_2] = dist;				// Then, we should update distance between city1 and city2
        distance[position_2][position_1] = dist;  				// given the fact that the distance is symmetric.  
    }
    fclose(fileptr);								//The file closes.
    }
    int result;									//Declaration of a variable representing the expected result.		
    result= TSP(1, 0, n);   							// We are now running the TSP algorithm starting from city 0 with bitmask 1 (only city 0 visited)
    printf("Total cost: %d \n", result);					// The result is printed.		
    printPath(n, cities);  							// The path starting from city 0 is printed
return 0;									// and the program terminates with exit code: 0.
}
//End of program
