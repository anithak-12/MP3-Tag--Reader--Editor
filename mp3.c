#include<stdio.h>
#include <stdio_ext.h>
#include "MP3.h"
int main(int argc,char *argv[]){
    //Not necessarily in my input
    if(argc < 2){
        printf("Usage: %s file.mp3\n", argv[0]);
        return 1;
    }

    int n;
    do{
    printf("Select the option\n 1.read\n2.edit\n3.exit ");
    scanf("%d",&n);
    __fpurge(stdin);
    switch(n){
        case 1:read_tag(argv[1]);
               break;
        case 2:edit_tag(argv[1]);
               break;
        case 3:printf("Thank you!!");
              return 0;
        default: printf("Invalid input");
    }
}while(n!=3);
}