#ifndef INIT_H
#define INIT_H

#include<malloc.h>
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<time.h>

#define BLOCKSIZE 1024
#define SIZE 1024000
#define END 65535
#define FREE 0
#define ROOTBLOCKNM 2
#define MAXOPENFILE 10
#define MAX_TEXT_SIZE 10000

typedef struct FCB
{
    char filename[8];
    char exname[3];
    unsigned char attribute;
    unsigned short time;
    unsigned short date;
    unsigned short first;
    unsigned short length;
    char free;
    
}fcb;

typedef struct FAT{
    unsigned short id;
}fat;

typedef struct USEROPENN{
    char filename[8];
    char exname[3];
    unsigned char attribute;
    unsigned short time;
    unsigned short  date;
    unsigned short first;
    unsigned short length;
    char free;

    int dirno;
    int diroff;
    char dir[80];
    int count;
    char fcbstate;
    char topenfile;
    
}useropen;

typedef struct BLOCK{
    char magic_number[8];
    char information[200];
    unsigned short root;
    unsigned char * startblock;
}block0;

extern unsigned char* myvhard;
extern useropen openfilelist[MAXOPENFILE]; 
extern int currfd;
extern unsigned char* startp;
extern unsigned char buffer[SIZE];

/* sysfile func */
void startsys();
void my_format();
void my_cd(char* dirname);
int do_read(int fd, int len, char* text);
int do_write(int fd, char* text, int len, char wstyle);
int my_read(int fd);
int my_write(int fd);

void exitsys();
void my_cd(char* dirname);
int my_open(char* filename);
int my_close(int fd);
void my_mkdir(char* dirname);
void my_rmdir(char* dirname);
int my_create(char* filename);
void my_rm(char* filename);
void my_ls();

int get_free_openfilelist();
unsigned short int get_free_block();
#endif