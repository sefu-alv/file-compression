#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>
#include <stdint.h>
#include "tarasaur.h"
#include <stdbool.h>
#include <time.h>
#include <zlib.h>
#include <pwd.h>
#include <grp.h>
#include <utime.h>

typedef struct node{
	tarasaur_directory_t data;
	struct node * next;
} entry_node;

tarasaur_directory_t * entry;

char * file = NULL;	
bool verbose = false;
int iarch = STDOUT_FILENO;
char * readin = "stdin";
short version = TARASAUR_VERSION;
int member;
struct stat buffer;
size_t size;
ssize_t n;
char * reading;	
ssize_t bytes; 
int fd;
uint32_t crc32_data;
uint32_t crc32_header; 
uint32_t temp_crc; 
char buf[sizeof(TARASAUR_MAGIC_NUMBER) * 2] = {'\0'};
char name_buff[TARASAUR_MAX_NAME_LEN * 2] = {'\0'};
//off_t metadata;
size_t data_size = 0;
char str[10];
struct passwd *pwd;
struct group *guid;
struct tm tm;
char time_buf[64];


