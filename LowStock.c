#include <stdio.h>

int main(void) {
    char names[4][20] = {"Pens", "Books", "Rulers", "Erasers"};
    int quantity[4] = {8, 2, 6, 3};

    for (int i = 0; i < 4; i++) {
       if (quantity[i] < 5) {
           printf("%s: %d\n", names[i], quantity[i]);
       }
    }
    return 0;
}