#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include "MP3.h"

static unsigned long get_size(const unsigned char *s){
    return ((unsigned long)s[0]<<24) | ((unsigned long)s[1]<<16) | ((unsigned long)s[2]<<8) | s[3];
}

void edit_tag(char *argv){
    const char *tags[]={"TIT2","TPE1","TALB","TYER","TCON","COMM"};
    char user_tag[5], text[200];
    int i, found=0, known=0;

    printf("Enter the tag to edit (TIT2, TPE1, TALB, TYER, TCON, COMM): ");
    if(scanf(" %4s",user_tag)!=1) return;
    for(i=0;i<6;i++)
        if(strcmp(user_tag,tags[i])==0) known=1;
    if(!known){
        printf("Unknown tag!\n");
        return;
    }
    printf("Enter the new data: ");
    if(scanf(" %199[^\n]",text)!=1) return;

    FILE *fp=fopen(argv,"rb");
    if(fp==NULL){
        printf("File open failed!!\n");
        return;
    }
    unsigned char head[10];
    if(fread(head,1,10,fp)!=10 || memcmp(head,"ID3",3)!=0 || head[3]!=3 || head[5]!=0){
        printf("Only plain ID3v2.3 tags are supported\n");
        fclose(fp);
        return;
    }
    long tag_size=((long)head[6]<<21) | ((long)head[7]<<14) | ((long)head[8]<<7) | head[9];

    FILE *fpe=fopen("temp.mp3","wb");
    if(fpe==NULL){
        printf("File open failed!!\n");
        fclose(fp);
        return;
    }
    fwrite(head,1,10,fpe);

    int ok=1;
    long used=0;
    while(used+10<=tag_size){
        unsigned char frame[10];      /* ID, size, flags */
        if(fread(frame,1,10,fp)!=10){ ok=0; break; }
        if(frame[0]==0){              /* padding starts */
            fseek(fp,-10,SEEK_CUR);
            break;
        }
        unsigned long size=get_size(frame+4);
        if(size>(unsigned long)(tag_size-used-10)){ ok=0; break; }
        unsigned char *data=malloc(size+1);
        if(data==NULL || fread(data,1,size,fp)!=size){ free(data); ok=0; break; }
        used+=10+size;

        if(!found && memcmp(frame,user_tag,4)==0){
            /* comment frames also hold a language and an empty description */
            int extra=strcmp(user_tag,"COMM")==0 ? 5 : 1;
            unsigned long new_size=extra+strlen(text);
            unsigned char s[4]={new_size>>24, new_size>>16, new_size>>8, new_size};
            fwrite(frame,1,4,fpe);
            fwrite(s,1,4,fpe);
            fwrite(frame+8,1,2,fpe);
            if(extra==5) fwrite("\0eng\0",1,5,fpe);
            else fputc(0,fpe);
            fwrite(text,1,strlen(text),fpe);
            found=1;
        }
        else{
            fwrite(frame,1,10,fpe);
            fwrite(data,1,size,fpe);
        }
        free(data);
    }

    if(ok && found){
        for(long n=used;n<tag_size;n++){
            int c=fgetc(fp);
            if(c==EOF) break;
            fputc(c,fpe);
        }
        long total=ftell(fpe)-10;
        long rest=ftell(fp);
        fseek(fpe,6,SEEK_SET);
        for(int shift=21;shift>=0;shift-=7)
            fputc((total>>shift)&0x7F,fpe);
        fseek(fpe,0,SEEK_END);
        fseek(fp,rest,SEEK_SET);
        char buf[4096];
        size_t n;
        while((n=fread(buf,1,sizeof buf,fp))>0)
            if(fwrite(buf,1,n,fpe)!=n) ok=0;
    }

    fclose(fp);
    if(fclose(fpe)!=0) ok=0;

    if(!ok || !found){
        remove("temp.mp3");
        printf(ok ? "Tag not found in this file\n" : "Edit failed, file not changed\n");
        return;
    }
    if(rename("temp.mp3",argv)!=0){
        printf("Could not replace the file. Edited copy is temp.mp3\n");
        return;
    }
    printf("Tag updated successfully!\n");
}