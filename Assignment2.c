#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

//Single-thread functions
int singleT_rowCheck(int sudoku[9][9], int sudoku_input_number) {
    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);

    for (int i = 0; i < 9; i++) {
        int one=0, two=0, three=0, four=0, five=0, six=0, seven=0, eight=0, nine=0;
        for (int j = 0; j < 9; j++) {
            int num = sudoku[i][j];
            
            //Error Checking
            if (num < 1 || num > 9) {
                return 1; // Invalid Sudoku
            }

            //Count occurrences each row
            if (num == 1) one++;
            else if (num == 2) two++;
            else if (num == 3) three++;
            else if (num == 4) four++;
            else if (num == 5) five++;
            else if (num == 6) six++;
            else if (num == 7) seven++;
            else if (num == 8) eight++;
            else if (num == 9) nine++;
        }
        if (one != 1 || two != 1 || three != 1 || four != 1 || five != 1 || six != 1 || seven != 1 || eight != 1 || nine != 1) {
            clock_gettime(CLOCK_MONOTONIC, &end);
            double time_taken = (end.tv_sec - start.tv_sec)*1000.0 + (end.tv_nsec - start.tv_nsec)/1e6;
            printf("Input %d: Invalid (Row)\n", sudoku_input_number);
            printf("Single Thread: INVALID in %.2f ms\n", time_taken);
            return 1; // Invalid Sudoku
        }
    }
    return 0; // Valid Sudoku   
}

int singleT_colCheck(int sudoku[9][9], int sudoku_input_number) {
    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);
    for (int i = 0; i < 9; i++) {
        int one=0, two=0, three=0, four=0, five=0, six=0, seven=0, eight=0, nine=0;
        for (int j = 0; j < 9; j++) {
            int num = sudoku[j][i];
            
            //Error Checking
            if (num < 1 || num > 9) {
                return 1; // Invalid Sudoku
            }

            //Count occurrences each column
            if (num == 1) one++;
            else if (num == 2) two++;
            else if (num == 3) three++;
            else if (num == 4) four++;
            else if (num == 5) five++;
            else if (num == 6) six++;
            else if (num == 7) seven++;
            else if (num == 8) eight++;
            else if (num == 9) nine++;
        }
        if (one != 1 || two != 1 || three != 1 || four != 1 || five != 1 || six != 1 || seven != 1 || eight != 1 || nine != 1) {
            clock_gettime(CLOCK_MONOTONIC, &end);
            double time_taken = (end.tv_sec - start.tv_sec)*1000.0 + (end.tv_nsec - start.tv_nsec)/1e6;
            printf("Input %d: Invalid (Column)\n", sudoku_input_number);
            printf("Single Thread: INVALID in %.2f ms\n", time_taken);
            return 1; // Invalid Sudoku
        }
    }
    return 0; // Valid Sudoku
}

int singleT_gridCheck(int sudoku[9][9], int sudoku_input_number) {
    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);
    int one, two, three, four, five, six, seven, eight, nine;
    for (int row = 0; row < 9; row += 3) {
        for (int col = 0; col < 9; col += 3) {
            one = two = three = four = five = six = seven = eight = nine = 0;
            for (int i = 0; i < 3; i++) {
                for (int j = 0; j < 3; j++) {
                    int num = sudoku[row + i][col + j];
                    
                    //Error Checking
                    if (num < 1 || num > 9) {
                        return 1; // Invalid Sudoku
                    }

                    //Count occurrences each subgrid
                    if (num == 1) one++;
                    else if (num == 2) two++;
                    else if (num == 3) three++;
                    else if (num == 4) four++;
                    else if (num == 5) five++;
                    else if (num == 6) six++;
                    else if (num == 7) seven++;
                    else if (num == 8) eight++;
                    else if (num == 9) nine++;
                }
            }
            if (one != 1 || two != 1 || three != 1 || four != 1 || five != 1 || six != 1 || seven != 1 || eight != 1 || nine != 1) {
                clock_gettime(CLOCK_MONOTONIC, &end);
                double time_taken = (end.tv_sec - start.tv_sec)*1000.0 + (end.tv_nsec - start.tv_nsec)/1e6;
                printf("Input %d: Invalid (Subgrid)\n", sudoku_input_number);
                printf("Single Thread: INVALID in %f ms\n", time_taken);
                return 1; // Invalid Sudoku
            }
        }
    }
    return 0; // Valid Sudoku
}

//Multi-thread functions
//Globals visible to threads
int (*sudoku_grid)[9] = NULL;  // read-only 9x9 grid
int *sudoku_results = NULL;// results[27], each slot written once

int multiT_rowCheck(int sudoku[9][9], int r){
    int counted[10]={0};
    for(int c=0;c<9;c++){ 
        int x=sudoku[r][c]; 
        if(x<1||x>9||counted[x]) 
            return 0; 
        counted[x]=1; 
    }
    return 1;
}

int multiT_colCheck(int sudoku[9][9], int c){
    int counted[10]={0};
    for(int r=0; r<9; r++){ 
        int x=sudoku[r][c]; 
        if(x<1||x>9||counted[x]) 
            return 0; 
        counted[x]=1; 
    }
    return 1;
}

int multiT_gridCheck(int sudoku[9][9], int sg){
    int counted[10]={0}, r0=(sg/3)*3, c0=(sg%3)*3;
    for(int dr=0; dr<3; dr++){
        for(int dc=0; dc<3; dc++){
            int x = sudoku[r0+dr][c0+dc]; 
            if(x<1 || x>9 || counted[x]){ 
                return 0; 
            }
            counted[x]=1;
        }
    }
    return 1;
}
//Thread function: takes index 0..26
void* do_work(void *arg){
    int index = *(int*)arg;
    int unique = 0;

    if (index < 9)           
        unique = multiT_rowCheck(sudoku_grid, index);          // row index
    else if (index < 18)     
        unique = multiT_colCheck(sudoku_grid, index - 9);      // col index-9
    else                   
        unique = multiT_gridCheck(sudoku_grid, index - 18);     // box index-18

    sudoku_results[index] = unique;   // single writer per slot → no lock needed
    return NULL;
}

//Multithread harness: spawns 27, joins, reports results
void run_multi(int sudoku[9][9]){

    struct timespec start, end;
    // start timer
    clock_gettime(CLOCK_MONOTONIC,&start);

    pthread_t threads[27];
    int thread_index[27];
    int results[27]={0};

    // set globals before spawning threads
    sudoku_grid = sudoku;
    sudoku_results = results;

    for(int i=0;i<27;i++){
        thread_index[i]=i; // keep array in-scope
        pthread_create(&threads[i], NULL, do_work, &thread_index[i]);
    }
    for(int i=0;i<27;i++) 
        pthread_join(threads[i], NULL);
    
    int valid=1, kind=-1, id=-1;
    for(int i=0;i<27;i++) 
        if(!results[i]) 
            valid=0;

        if(!valid){
            for(int i=0; i<9; i++)   
                if(!results[i])
                {
                    kind=0; 
                    id=i; 
                    break;
                }

            for(int i=9; i<18; i++)  
                if(!results[i])      
                    {
                        kind=1; 
                        id=i-9; 
                        break;
                    }

            for(int i=18; i<27; i++) 
                if(!results[i])      
                {
                    kind=2; 
                    id=i-18; 
                    break;
                }
    }
    
    // stop timer
    clock_gettime(CLOCK_MONOTONIC,&end);
    double ms = (end.tv_sec - start.tv_sec)*1000.0 + (end.tv_nsec - start.tv_nsec)/1e6;

    if(valid) 
        printf("Multi thread: VALID in %.2f ms\n", ms);
    else {
        const char* name = kind==0?"Row": kind==1?"Column":"Subgrid";
        printf("Multi thread: INVALID (%s %d) in %.2f ms\n", name, id, ms);
    }
}

int main(int argc, char *argv[]){
    //SUDOKU INPUT 1: VALID
    int sudoku1[9][9] = {
      {6,2,4,5,3,9,1,8,7},{5,1,9,7,2,8,6,3,4},{8,3,7,6,1,4,2,9,5},
      {1,4,3,8,6,5,7,2,9},{9,5,8,2,4,7,3,6,1},{7,6,2,3,9,1,4,5,8},
      {3,7,1,9,5,6,8,4,2},{4,9,6,1,8,2,5,7,3},{2,8,5,4,7,3,9,1,6}
    };
    //single thread testing
    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC,&start);
    if (singleT_rowCheck(sudoku1, 1) == 0 && singleT_colCheck(sudoku1, 1) == 0 && singleT_gridCheck(sudoku1, 1) == 0) {
        clock_gettime(CLOCK_MONOTONIC,&end);
        double time_taken = (end.tv_sec - start.tv_sec)*1000.0 + (end.tv_nsec - start.tv_nsec)/1e6;
        printf("Input 1: Valid\n");
        printf("Single Thread: VALID in %.2f ms\n", time_taken);
    }
    //multi thread testing
    run_multi(sudoku1);

    //SUDOKU INPUT 2: INVALID (Row)
    int sudoku2[9][9] = {
      {6,2,9,5,3,9,1,8,7},{5,1,9,7,2,8,6,3,4},{8,3,7,6,1,4,2,9,5},
      {1,4,3,8,6,5,7,2,9},{9,5,8,2,4,7,3,6,1},{7,6,2,3,9,1,4,5,8},
      {3,7,1,9,5,6,8,4,2},{4,9,6,1,8,2,5,7,3},{2,8,5,4,7,3,9,1,6}
    };
    //single thread testing
    clock_gettime(CLOCK_MONOTONIC,&start);
    if (singleT_rowCheck(sudoku2, 2) == 0 && singleT_colCheck(sudoku2, 2) == 0 && singleT_gridCheck(sudoku2, 2) == 0) {
        clock_gettime(CLOCK_MONOTONIC,&end);
        double time_taken = (end.tv_sec - start.tv_sec)*1000.0 + (end.tv_nsec - start.tv_nsec)/1e6;
        printf("Input 2: Valid\n");
        printf("Single Thread: VALID in %.2f ms\n", time_taken);
    }
    //multi thread testing
    run_multi(sudoku2);

    //SUDOKU INPUT 3: INVALID (Column)
    int sudoku3[9][9] = {
      {6,2,4,5,3,9,1,8,7},{5,1,9,7,2,8,6,3,4},{8,3,7,6,1,4,2,9,5},
      {1,4,3,8,6,5,7,2,9},{9,5,8,2,4,7,3,6,1},{7,6,2,3,9,1,4,5,8},
      {3,7,1,9,5,6,8,4,2},{4,9,6,1,8,2,5,7,3},{7,8,5,4,2,3,9,1,6}
    };
    //single thread testing
    clock_gettime(CLOCK_MONOTONIC,&start);
    if (singleT_rowCheck(sudoku3, 3) == 0 && singleT_colCheck(sudoku3, 3) == 0 && singleT_gridCheck(sudoku3, 3) == 0) {
        clock_gettime(CLOCK_MONOTONIC,&end);
        double time_taken = (end.tv_sec - start.tv_sec)*1000.0 + (end.tv_nsec - start.tv_nsec)/1e6;
        printf("Input 3: Valid\n");
        printf("Single Thread: VALID in %.2f ms\n", time_taken);
    }
    //multi thread testing
    run_multi(sudoku3);

    //SUDOKU INPUT 4: INVALID (Subgrid)
    int sudoku4[9][9] = {
      {6,2,4,5,3,9,1,8,7},{5,1,9,7,2,8,6,3,4},{8,3,9,6,1,4,2,7,5},
      {1,4,3,8,6,5,7,2,9},{9,5,8,2,4,7,3,6,1},{7,6,2,3,9,1,4,5,8},
      {3,7,1,9,5,6,8,4,2},{4,9,6,1,8,2,5,7,3},{2,8,5,4,7,3,9,1,6}
    };
    //single thread testing
    clock_gettime(CLOCK_MONOTONIC,&start);
    if (singleT_rowCheck(sudoku4, 4) == 0 && singleT_colCheck(sudoku4, 4) == 0 && singleT_gridCheck(sudoku4, 4) == 0) {
        clock_gettime(CLOCK_MONOTONIC,&end);
        double time_taken = (end.tv_sec - start.tv_sec)*1000.0 + (end.tv_nsec - start.tv_nsec)/1e6;
        printf("Input 4: Valid\n");
        printf("Single Thread: VALID in %.2f ms\n", time_taken);
    }
    //multi thread testing
    run_multi(sudoku4);

    return 0;
}
