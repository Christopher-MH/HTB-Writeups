#include <stdio.h>
#include <string.h>
#include <iostream>
using namespace std;

void caesar_cipher(char *text){
    int length = strlen(text);
    for (int i = 0; i < 26; i++){
        printf("ROT-%d: ", i);
        for (int j = 0; j < length; j++){
            char c = text[j];
            
            if (c >= 'a' && c <= 'z'){
                c = ((c - 'a' + i) % 26) + 'a';
            } else if (c >= 'A' && c <= 'Z'){
                c = ((c - 'A' + i) % 26) + 'A';
            }
            printf("%c", c);
        }
        printf("\n");
    }
}

int main(){
    char text[1000];
    printf("Enter text: ");
    scanf(" %[^\n]", text);
    // printf("%s", text);
    caesar_cipher(text);

    scanf(" %[^\n]", text);
    return 0;
}