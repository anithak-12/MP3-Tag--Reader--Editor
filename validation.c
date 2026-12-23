#include<stdio.h>
#include<string.h>
#include "MP3.h"
extern int count;
void Endianess_conv(char *ptr){
    for(int i=0;i<2;i++){
        char temp=ptr[i];
        ptr[i]=ptr[4-1-i];
        ptr[4-i-1]=temp;
    }
}
int check_tag(char arr[]){
    if(strcmp(arr,"TIT2")==0){
        printf("Title of the song is ");
        count++;
         return 1;
    }
    else if(strcmp(arr,"TYER")==0){
        printf("Year of the song is ");
        count++;
         return 1;
    }
    else if(strcmp(arr,"TPE1")==0){
        printf("Artist of the song is ");
        count++;
         return 1;
    }
    else if(strcmp(arr,"TALB")==0){
        printf("Album of the song is ");
        count++;
         return 1;
    }
    else if(strcmp(arr,"TCON")==0){
        printf("Content of the song is ");
        count++;
         return 1;
    }
    else if(strcmp(arr,"COMM")==0){
        printf("Comment of the song is ");
        count++;
        return 1;
    }
    else{
        printf("Invalid tag");
        return 0;
    }
}