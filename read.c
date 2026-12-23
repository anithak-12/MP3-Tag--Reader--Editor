#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include "MP3.h"
int count=0;
void read_tag(char *argv){
    const char *tags[]={"TIT2","TPE1","TALB","TYER","TCON","COMM"};
    FILE *fp=fopen(argv,"rb");
    if(fp==NULL){
        printf("File open failed!!\n");
        return;
    }
    unsigned char head[10];
    if(fread(head,1,10,fp)!=10 || memcmp(head,"ID3",3)!=0 || head[3]!=3){
        printf("No ID3v2.3 tag found!\n");
        fclose(fp);
        return;
    }
    long tag_size=((long)head[6]<<21) | ((long)head[7]<<14) | ((long)head[8]<<7) | head[9];

    count=0;
    while(count<6 && ftell(fp)+10<=tag_size+10){
        unsigned char frame[10];
        if(fread(frame,1,10,fp)!=10 || frame[0]==0) break;
        char tag[5];
        memcpy(tag,frame,4);
        tag[4]='\0';
        unsigned long size=((unsigned long)frame[4]<<24) | ((unsigned long)frame[5]<<16) | ((unsigned long)frame[6]<<8) | frame[7];
        if(size==0 || size>(unsigned long)tag_size) break;

        char *data=malloc(size+1);
        if(data==NULL || fread(data,1,size,fp)!=size){
            printf("Error reading frame data\n");
            free(data);
            break;
        }
        data[size]='\0';

        for(int i=0;i<6;i++){
            if(strcmp(tag,tags[i])!=0) continue;
            check_tag(tag);
            if(data[0]!=0 && data[0]!=3)
                printf("(UTF-16 text, not supported)\n");
            else if(strcmp(tag,"COMM")==0 && size>4){
                unsigned long pos=4+strlen(data+4)+1;
                printf("%s\n",pos<size ? data+pos : "");
            }
            else
                printf("%s\n",data+1);
        }
        free(data);
    }
    fclose(fp);
}