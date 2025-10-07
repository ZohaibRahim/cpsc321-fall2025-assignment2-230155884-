#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

void *do_work (){
    printf("Hello World from thread %ld\n", pthread_self());
    return NULL;
}

int rowCheck(int sudoku[9][9]) {
    int one, two, three, four, five, six, seven, eight, nine;
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            int num = sudoku[i][j];
            if (num < 1 || num > 9) {
                return 1; // Invalid Sudoku
            }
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
            return 1; // Invalid Sudoku
        }
    }
    return 0; // Valid Sudoku
}

int colCheck(int sudoku[9][9]) {
    int one, two, three, four, five, six, seven, eight, nine;
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            int num = sudoku[j][i];
            if (num < 1 || num > 9) {
                return 1; // Invalid Sudoku
            }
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
            return 1; // Invalid Sudoku
        }
    }
    return 0; // Valid Sudoku
}

int gridCheck(int sudoku[9][9]) {
    int one, two, three, four, five, six, seven, eight, nine;
    for (int row = 0; row < 9; row += 3) {
        for (int col = 0; col < 9; col += 3) {
            one = two = three = four = five = six = seven = eight = nine = 0;
            for (int i = 0; i < 3; i++) {
                for (int j = 0; j < 3; j++) {
                    int num = sudoku[row + i][col + j];
                    if (num < 1 || num > 9) {
                        return 1; // Invalid Sudoku
                    }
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
                return 1; // Invalid Sudoku
            }
        }
    }
    return 0; // Valid Sudoku
}

void main(int argc, char *argv[]){
pthread_t single_thread;
    if (pthread_create(&single_thread, NULL, do_work, NULL)) {
        printf("Error while creating thread\n");
    }
int sudoku1[9][9];
    sudoku1[0][0] = 5;
    sudoku1[0][1] = 3;
    sudoku1[0][2] = 7;
    sudoku1[0][3] = 4;
    sudoku1[0][4] = 7;
    sudoku1[0][5] = 7;
    sudoku1[0][6] = 7;
    sudoku1[0][7] = 7;
    sudoku1[0][8] = 7;
    sudoku1[1][0] = 7;
    sudoku1[1][1] = 7;
    sudoku1[1][2] = 7;
    sudoku1[1][3] = 7;
    sudoku1[1][4] = 7;
    sudoku1[1][5] = 7;
    sudoku1[1][6] = 7;
    sudoku1[1][7] = 7;
    sudoku1[1][8] = 7;
    sudoku1[2][0] = 7;
    sudoku1[2][1] = 7;
    sudoku1[2][2] = 7;
    sudoku1[2][3] = 7;
    sudoku1[2][4] = 7;
    sudoku1[2][5] = 7;
    sudoku1[2][6] = 7;
    sudoku1[2][7] = 7;
    sudoku1[2][8] = 7;
    sudoku1[3][0] = 7;
    sudoku1[3][1] = 7;
    sudoku1[3][2] = 7;
    sudoku1[3][3] = 7;
    sudoku1[3][4] = 7;
    sudoku1[3][5] = 7;
    sudoku1[3][6] = 7;
    sudoku1[3][7] = 7;
    sudoku1[3][8] = 7;
    sudoku1[4][0] = 7;
    sudoku1[4][1] = 7;
    sudoku1[4][2] = 7;
    sudoku1[4][3] = 7;
    sudoku1[4][4] = 7;
    sudoku1[4][5] = 7;
    sudoku1[4][6] = 7;
    sudoku1[4][7] = 7;
    sudoku1[4][8] = 7;
    sudoku1[5][0] = 7;
    sudoku1[5][1] = 7;
    sudoku1[5][2] = 7;
    sudoku1[5][3] = 7;
    sudoku1[5][4] = 7;
    sudoku1[5][5] = 7;
    sudoku1[5][6] = 7;
    sudoku1[5][7] = 7;
    sudoku1[5][8] = 7;
    sudoku1[6][0] = 7;
    sudoku1[6][1] = 7;
    sudoku1[6][2] = 7;
    sudoku1[6][3] = 7;
    sudoku1[6][4] = 7;
    sudoku1[6][5] = 7;
    sudoku1[6][6] = 7;
    sudoku1[6][7] = 7;
    sudoku1[6][8] = 7;
    sudoku1[7][0] = 7;
    sudoku1[7][1] = 7;
    sudoku1[7][2] = 7;
    sudoku1[7][3] = 7;
    sudoku1[7][4] = 7;
    sudoku1[7][5] = 7;
    sudoku1[7][6] = 7;
    sudoku1[7][7] = 7;
    sudoku1[7][8] = 7;
    sudoku1[8][0] = 7;
    sudoku1[8][1] = 7;
    sudoku1[8][2] = 7;
    sudoku1[8][3] = 7;
    sudoku1[8][4] = 7;
    sudoku1[8][5] = 7;
    sudoku1[8][6] = 7;
    sudoku1[8][7] = 7;
    sudoku1[8][8] = 7;

    time_t start, end;
    time(&start);
    if (rowCheck(sudoku1) == 0 || colCheck(sudoku1) == 0 || gridCheck(sudoku1) == 0) {
        time(&end);
        double time_taken = difftime(end, start);
        printf("Input 1: Valid\n");
        printf("Single Thread: VALID in %f seconds\n", time_taken);
    } else {
        time(&end);
        double time_taken = difftime(end, start);
        printf("Input 1: Invalid\n");
        printf("Single Thread: INVALID in %f seconds\n", time_taken);
    }
    pthread_exit(NULL);

    

}
