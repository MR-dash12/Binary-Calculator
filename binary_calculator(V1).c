#include <stdio.h>
#include <windows.h>
#include <math.h>
#include <stdlib.h>

#define YELLOW  "\x1b[33m"
#define BLUE    "\x1b[34m"
#define MAGENTA "\x1b[35m"
#define RED     "\x1b[31m"
#define GREEN   "\x1b[32m"
#define RESET  "\x1b[0m"

typedef char String[64];
typedef char Long_String[64];

void the_start(void);
int choose_method(void);
void convert_Binary_to_Decimal(int binary);
void read_file();

int main(){

    the_start(); 
    printf("Welcome to the binary calculator\n");
    printf("choose an option : \n");

    printf("1. Convert Binary to Decimal\n");
    printf("2. Disabled\n :");
    
    int choice = 0;
    scanf(" %d" , &choice);
    
    if(choice == 1){
        int binary = choose_method();
        convert_Binary_to_Decimal(binary);
        printf("\nFINISHED");
        Sleep(100000);

    }
    else if(choice == 2){
        // wait for it
        return 1;
    }
    else{
        printf("invalid choice");
        return 1;
    }
    // add reading from file + reading from terminal
    return 0;
}


void the_start(){
        char shape[7][50] = {
        " __               __     ",
        "|__) | |\\ |  /\\  |__) \\ /",
        "|__) | | \\| /~~\\ |  \\  |",
        "",
        " __             __                 ___  __   __ ",
        "/  `  /\\  |    /  ` |  | |     /\\   |  /  \\ |__)",
        "\\__, /~~\\ |___ \\__, \\__/ |___ /~~\\  |  \\__/ |  \\ ",
    };
    
    int size = sizeof(shape) / sizeof(shape[0]);

    for(int i = 0; i < size; i++){
        printf("%s  %s  %s\n", RED, shape[i], RESET);
        Sleep(500);
    }
    printf("%s  \nMade By MR_DASH  %s\n", GREEN, RESET);
    Sleep(3000);
    printf("%s  \nThis is the first version so there are limitations\n  %s", MAGENTA, RESET);
    printf("\nLimits:\n");
    printf("\n1. 8 bits is the max number of bits that can be entered");
    printf("\n2. don't support any involving of characters {can't be converted to or from}");
    printf("\n%sNote: more things will be added later%s", MAGENTA, RESET);
    Sleep(10000);
    printf("\n\n\n\n");
}

int choose_method(){
    printf("choose a method to read the binary / integer\n");
    printf("\nWarning : this version only support maximum 8-Bits\n\n");
    printf("1. Read from input\n");
    printf("2. Read from file (binary.txt)\n : ");
    int choice;
    scanf(" %d",&choice);

    int input = 0;
    if(choice == 1){
        // ask for input and save it
        scanf(" %d", &input);
    }
    else if(choice == 2){
        // read from file and save to variable 
        FILE *pFile = fopen("binary.txt","r");
        if(pFile == NULL){
            printf("Coudn't open file");
            return 1;
        }
        Long_String buffer = {0};
        while(fgets(buffer,sizeof(buffer),pFile) != NULL){
            input = atoi(buffer); // convert text in this to integer then added to input variable
        }
        fclose(pFile);
    }
    else{
        printf("Unknown option");
        return 1;
    }
    return input;
}

void convert_Binary_to_Decimal(int binary){
    int  binary_array[64];
    Long_String storage;
    sprintf(storage, "%d", binary); // produce string

    int size = 0;
    for(int i = 0; storage[i] != '\0'; i++){
        binary_array[i] = storage[i] - '0';
        size++;
    } // turn string to array + assign the size of binary


    int N = size;
    int result_array_correct[64];
    for(int i = 0; i < size; i++){
        N--;
        result_array_correct[i] = binary_array[N];
    } // reverse the old array to be able to calculate binary correctly

    int result = 0;
    for(int i = 0; i < size; i++){
        int bit = result_array_correct[i];
        int position_Power_2 = pow(2,i);
        int mid = position_Power_2 * bit;
        result = mid + result;
    } // calculate the decimal

    printf("the decimal number is %d", result);
    
}

