#include <stdio.h>
#include <string.h>
#include <ctype.h>

void check_anagram(const char a[], const char b[]){
    int count[26] = {0};
    int str1 = strlen(a);
    int str2 = strlen(b);

    printf("Строка 1: %s\n", a);
    printf("Строка 2: %s\n", b);

    for (int i = 0; i < str1; i++){
        if (isalpha(a[i])){
            count[tolower(a[i]) - 'a']++;
        }
    }
    for (int i = 0; i < str2; i++){
        if (isalpha(b[i])){
            count[tolower(b[i]) - 'a']--;
        }
    }
    
    int is_anagram = 1;
    for (int i = 0; i < 26; i++){
        if (count[i] != 0){
            is_anagram = 0;
            break;
        }
    }
    
    if (is_anagram){
        printf("Является анаграммой\n");
    }
    else{
        printf("Не является анаграммой\n");
        
        printf("Чего не хватает во второй строке (есть в первой): ");
        int miss1 = 0;
        for (int i = 0; i < 26; i++){
            if (count[i] > 0){ 
                printf("%c ", i + 'a');
                miss1 = 1;
            }
        }
        if (!miss1) printf("нет");
        printf("\n");

        printf("Лишние во второй строке (нет в первой): ");
        int miss2 = 0;
        for (int i = 0; i < 26; i++){
            if (count[i] < 0){ 
                printf("%c ", i + 'a');
                miss2 = 1;
            }
        }
        if (!miss2) printf("нет");
        printf("\n");
    }
}

int main(){
    char a[] = "listen";
    char b[] = "silent";
    check_anagram(a, b);
    
    return 0;
}