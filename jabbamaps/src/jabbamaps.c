/*File: jabbamaps.c*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int distance[64][64];
int path[64][64];   //Path table to store next city 
int visited_cities[64][64];

int TSP(int bitmask, int pos, int n) {                 
                                                     //POSITION
//BITMASK=indicates which cities have been visited. Each bit in bitmask reprsents a city. If bitmask==0, the city hasn't been visited
    // Base case: all cities visited, return to the starting city (city 0)
    if (bitmask == ((1 << n ) - 1)) {
        return distance[pos][0];  // Complete the round trip to the starting city
    }

    // If this state has already been computed, return the stored result
    if (visited_cities[pos][bitmask] != -1) {
        return visited_cities[pos][bitmask];
    }

    int d = 10000000;  // Initialize answer with a large number
    int i;
    int next_d=0;
    // Explore all possible next cities
    for (i = 0; i < n; i++) {
        // If city i hasn't been visited and i is not the current city
        if (i != pos && (bitmask & (1 << i)) == 0) {
            // Recursively calculate the minimum cost
            next_d = distance[pos][i] + TSP(bitmask | (1 << i), i, n);
            if (next_d < d) {
                d = next_d;  // Update the minimum cost
                path[bitmask][pos] =i;   // Store the best next city to visit
            }
        }
    }

    // Memoize the result for this state (current city and visited cities)
    visited_cities[pos][bitmask] = d;
    return d;
}

//The purpose of the operation(1<<i) is to mark city i as visited.
//The symbol | represents the operation OR Bitwise
//bitmask | (1 << i) modifies the bitmask by setting the i-th bit to 1, which indicates that city i has been visited
//The TSP Function is basically used to check if a city has been visited
//The expression TSP(i, bitmask | (1 << i)); is used to recursively solve the TSP problem by moving to city i and updating the bitmask to indicate that city i has been visited.
//The bitwise OR operation ensures that the i-th city is added to the set of visited cities without altering other cities that have already been visited.


void printPath(int n, char cities[64][100]) {
    int bitmask = 1;  // Start with the bitmask where only the start city is visited
    int pos = 0;
    long long int total_cost=0;
    int next_pos=0;
    
    printf("We will visit the cities in the following order:\n");
    printf("%s", cities[pos]);  // Print the starting city
    // Loop to visit the next cities in the optimal path
    while (bitmask != (1 << n)-1) {
        next_pos = path[bitmask][pos];  // Get the next city in the optimal path
        long long int travel_cost = distance[pos][next_pos];  // Add the distance to the total cost
        printf("%s", cities[next_pos]);  // Print the distance and the next city
        if (bitmask != (1 << n) - 2) { // Only print the arrow between cities (not after the last one)
            printf(" -(%lld)-> ", travel_cost);
        }
	total_cost+=travel_cost;
        bitmask |= (1 << next_pos);  // Update the bitmask to include the new city
        pos = next_pos;  // Move to the next city
    }
    //Adding the cost to return to the start city
    long long int cost2=distance[pos][0];
    total_cost+=cost2;
    printf("Total cost: %lld\n", total_cost);
return;
}

int main (int argc, char *argv[]){
    char cities[64][100];
    int n=0;    //Number of cities
    if (argc != 2){
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }
    FILE *fileptr = fopen(argv[1], "r");
    if (fileptr == NULL) {
        // If the file cannot be opened, print an error and exit
        fprintf(stderr,"Failed to open this file\n");
        return 1;
    } 
    int i, j;
    for (i = 0; i < 64 ; i++) {
        for (j = 0; j < 64; j++) {
                visited_cities[i][j]=-1;
        }
    }
    char line[200];
    while (fgets(line, sizeof(line), fileptr)!=NULL){
        char city1[100],city2[100];
        long long int dist;
        if (fscanf(fileptr, "%[^-]-%[^:]: %lld", city1, city2, &dist)!=EOF){
        int position_1 = 0;
        int position_2 = 0;
        for (i=0; i<n; i++){
            if(strcmp(city1, cities[i])==0){
                position_1=i;
                break;
            }
        }
        if (position_1 == 0 ) {
            if (n < 64) {  // Ensure we don't exceed the array size
                strcpy(cities[n], city1);
                position_1 = n++;} 
            else {
                printf("Error: Maximum number of cities exceeded.\n");
                return 1;  // Exit program if the number of cities exceeds the limit
            }
        }
            // Find or add city2
        for (i = 0; i < n; i++) {
            if (strcmp(city2, cities[i]) == 0) {
                position_2 = i;
                break;
            }
        }
        
        if (position_2 == -1) {
            if (n < 64) {  // Ensure we don't exceed the array size
                strcpy(cities[n], city2);
                position_2 = n++;
            }
            else {
                printf("Error: Maximum number of cities exceeded.\n");
                return 1;  // Exit program if the number of cities exceeds the limit
            }
        }
        // Update distance between city1 and city2
        distance[position_1][position_2] = dist;
        distance[position_2][position_1] = dist;  // Assuming the distance is symmetric  
    }
    fclose(fileptr);
    }
         // Run the TSP algorithm starting from city 0
    int result;
    result= TSP(1, 0, n);  // Start from city 0 with bitmask 1 (only city 0 visited)
    printf("Total cost: %d \n", result);
    // Print the result
    printPath(n, cities);  // Print the path starting from city 0
return 0;
}
  
