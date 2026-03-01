#include <stdio.h>

int main() {
    float pi_value;

    printf("Enter a floating-point number (e.g., 3.14): ");
    
    // Read the float value
    scanf("%f", &pi_value);

    // Print the value formatted to two decimal places
    printf("\nThe number rounded to two decimal places is: %.2f\n", pi_value);

    return 0;
}