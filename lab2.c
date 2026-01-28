/*
 ============================================================================
 Name        : Lab2.c
 Author      : Joseph Tjoa
 Version     :
 Copyright   : Copyright 2020
 Description : Signed number and unsigned numbers, Ansi-style
 ============================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#define SIZE 32   // maximum size of the binary number is 32 bit. 
#define number1 "11000001010010000000000000000000"
#define number2 "01000001010101000000000000000000"
void convert_binary_to_signed(const char *binary);
void convert_binary_to_float(const char *binary);
char *menu =    "\n" \
                "\n" \
                "===================================================================\n" \
                "************Please select the following options********************\n" \
                " *    1. Binary number to signed decimal number conversion.(Lab 2) *\n" \
                " *    2. Binary number to Floating number conversion (Lab 2)       *\n" \
                " *******************************************************************\n" \
                " *    e. To Exit, Type 'e'                                         *\n" \
                " *******************************************************************\n";


    static void clear_stdin_line(void)
    {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {}
    }        

    static int is_binary_string(const char *s)
    {
        for(size_t i= 0; s[i] != '\0'; i++){
            if (s[i] != '0' && s[i] !='1') return 0;
        }
        return 1;
    }

int main(void) {
	    char options;  // the option should only be a byte
        char inputs[33] = {0};  // 32-bit string plus a ending indicator.         
        while (1) {
            puts(menu); /* prints Memory Simulation */
            if (scanf(" %c", &options) != 1){
                puts("Error, Exit now");
                return EXIT_FAILURE;

            }

            clear_stdin_line();

            
            switch (options)
            {             
                case '1': /* lab 2. Convert binary number into a SIGNED decimal
                           number and display */
                    puts("Please input your BINARY number, "\
                            "I will convert it to signed decimal:");
                    if (scanf("%32s",inputs) !=1){
                        puts("Input Error.");
                        clear_stdin_line();
                        continue;
                    }
                    clear_stdin_line();
                    convert_binary_to_signed(inputs);
                    continue;



                case '2':/* lab 2. Convert 32-bit binary number into a floating 
                          *  point number number and display */
                    puts("Please input your 32-bit floating point number " \
                            "in binary, I will convert it to decimal");
                    if(scanf("%32s", inputs)!= 1){
                        puts("Input Error.");
                        clear_stdin_line();
                        continue;

                    }
                    clear_stdin_line();

                    convert_binary_to_float(inputs);

                    break;  
                case 'e':
                    puts("Code finished, exit now");
                    return EXIT_SUCCESS;
                default:
                    puts("Not a valid entry, exit now");
                    break;                  
            } 
        }
}

/* Option 1:
    * Input : Exactly 8 bits ( strings) to make a Signed Decimal */

    void convert_binary_to_signed(const char * binary)
    {
        if(strlen(binary) != 8){
            printf("Error: Please input exactly 8 bits\n");
            return;
        }
        if (!is_binary_string(binary)){
            printf("Error: input must contain 0 and 1 \n");
            return;
        }

        int value =0;
        for (int i =0; i<8; i++){
            value = (value << 1) | (binary[i] - '0');
        }

        

        if (binary[0]=='1'){
            value -=256;
        }
        printf("Signed Decimal: %d\n", value);

    }
    
/* Option 2: 
    Input 32 bits to make into floating point decimal*/

    void convert_binary_to_float(const char *binary)
    {
        if(strlen(binary) !=32){
            printf("Error: Please input exactly 32 bits \n");
            return;

        }
        if(!is_binary_string(binary)){
            printf("Error: input must contain only 0 and 1. \n");
            return;
        }

        int sign = (binary[0] == '1') ? -1 : 1;
        /*exponent*/

        int exponent =0;
        for (int i =1; i <=8; i++) {
            exponent = (exponent << 1) | (binary[i] - '0');
        }

        /* fraction */
        double frac =0.0;
        for (int i =9 ; i< 32; i++){
            if (binary[i] == '1'){
                int bit_index = i - 8;
                frac += pow(2.0, -bit_index);
            }
        }

        /* Handle 32 bits cases */
        if (exponent == 255){
            if (frac == 0.0){
                printf("Float Decimal: %sInfinity\n",(sign <0)? "-":"+");

            } else {
                printf("Float: NaN\n");
            }
            return;
        }
        double value = 0.0;
         if (exponent == 0) {
        /* Denormalized numbers (including +/-0) */
        /* value = sign * (0.frac) * 2^(1-127) */
        value = sign * (frac) * pow(2.0, -126);
    } else {
        /* Normalized numbers */
        /* value = sign * (1.frac) * 2^(exponent-127) */
        value = sign * (1.0 + frac) * pow(2.0, exponent - 127);
    }

    printf("Float Decimal: %.10g\n", value);
    }