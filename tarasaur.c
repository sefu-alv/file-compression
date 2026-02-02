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

#define OPTIONS "xctTVf:hv"

typedef struct node{
	tarasaur_directory_t data;
	struct node * next;
} entry_node;

void mode_conversion(mode_t mode, char * str);
int main(int argc, char *argv[])
{
	tarasaur_action_t option = ACTION_NONE;
	//tarasaur_directory_t dir;
	char * file = NULL;	
	bool verbose = false;
	int iarch = STDIN_FILENO;
	char * readin = "stdin";
	short version = TARASAUR_VERSION;
	int member;
	struct stat * buffer;
	off_t size;
	tarasaur_directory_t * entry;
	char * reading;	
	ssize_t bytes; 
	int fd;
	uint32_t crc32_data;
	uint32_t crc32_header; 
	char buf[sizeof(TARASAUR_MAGIC_NUMBER) * 2] = {'\0'};
	char name_buff[TARASAUR_MAX_NAME_LEN * 2] = {'\0'};
	//off_t metadata;
	size_t data_size = 0;
	char str[10];
	struct passwd *pwd;
	struct group *guid;
	struct tm tm;
    char time_buf[64];
	{
		int opt = 0;
		while((opt = getopt(argc, argv, OPTIONS)) != -1)
		{
			switch(opt){
				case 'x':
					option = ACTION_EXTRACT;	
					break;
				case 'c':
					option = ACTION_CREATE;
					break;
				case 't':
					option = ACTION_TOC_SHORT;
					break;
				case 'T':
					option = ACTION_TOC_LONG;
					break;
				case 'V':
					option = ACTION_VALIDATE ;
					break;
				case 'v':
					verbose = true;
					break;
				case 'f':
					file = optarg;	
					break;
				case 'h':
					printf("Usage: tarasaur -[cxtTVf:vh] archive-file file...\n"
							"\t-c\t\tcreate a new archive file\n"
							"\t-x\t\textract members from an existing archive file\n"
							"\t-t\t\tshort table of contents of archive file\n"
							"\t-T\t\tlong table of contents of archive file\n"
							"\t-V\t\tvalidate the checksum/hash values\n"
							"\t-f filename\tname of arhive file to use\n"
							"\t-v\t\tverbose output\n"
							"\t-h\t\tshow help text\n");
					return 0;
					break;
			}

		}

	}

	if(option == ACTION_TOC_SHORT)
	{
		if(file != NULL)
		{
			iarch = open(file, O_RDONLY);
			if(iarch< 0)
			{
				fprintf(stderr, "Failed to read anything\n");
				exit(EXIT_FAILURE);
			}
			readin = file;
		}
		read(iarch, buf, strlen(TARASAUR_MAGIC_NUMBER));
		if(strncmp(buf, TARASAUR_MAGIC_NUMBER, strlen(TARASAUR_MAGIC_NUMBER)) != 0)
		{
			fprintf(stderr, "not vaild tarasaur file\n");
			exit(EXIT_FAILURE);
		}

		read(iarch, &version, sizeof(version));
		if(version != TARASAUR_VERSION) {
			fprintf(stderr, "not a valid tarasaur file\n");
			exit(EXIT_FAILURE);
		}
		read(iarch, &member, sizeof(member));

		for (int i = 0; i < member; ++i) {
			read(iarch, &data_size, sizeof(data_size));
			if (verbose) {
				fprintf(stderr, "\tskip over member data %d of %zd bytes\n", i, data_size);
			}
			lseek(iarch, data_size, SEEK_CUR);
		}
		
		if (file) {
			printf("Table of contents of tarannosaurus file:"
					"\"%s\" with %d members\n", file, member);
		}

		else {
			printf("Table of contents of tarannosaurus from"
					" stdin with %d members\n", member);
		}
		
		for (int i = 0; i < member; ++i) {
			tarasaur_directory_t header;
			memset(name_buff, 0, sizeof(name_buff));
			read(iarch, &header, sizeof(tarasaur_directory_t));
			strncpy(name_buff, header.tarasaur_name, TARASAUR_MAX_NAME_LEN);
			printf("\tfile name: %s\n", name_buff);
		}
		if (file) {
			close(iarch);
		}
		return 0;

	}
	if(option == ACTION_TOC_LONG){
		if(file != NULL)
		{
			iarch = open(file, O_RDONLY);
			if(iarch< 0)
			{
				fprintf(stderr, "Failed to read anything\n");
				exit(EXIT_FAILURE);
			}
			readin = file;
		}
		read(iarch, buf, strlen(TARASAUR_MAGIC_NUMBER));
		if(strncmp(buf, TARASAUR_MAGIC_NUMBER, strlen(TARASAUR_MAGIC_NUMBER)) != 0)
		{
			fprintf(stderr, "not vaild tarasaur file\n");
			exit(EXIT_FAILURE);
		}

		read(iarch, &version, sizeof(version));
		if(version != TARASAUR_VERSION) {
			fprintf(stderr, "not a valid tarasaur file\n");
			exit(EXIT_FAILURE);
		}
		read(iarch, &member, sizeof(member));
		if(file){
			printf("Reading archive file: \"%s\"\n", readin);
			printf("Table of contents of tarannosaurus file: \"%s\" with %d members\n", readin, member);
		}
		else
			printf("Reading archive from %s\n", readin);

		for (int i = 0; i < member; ++i) {
			read(iarch, &data_size, sizeof(data_size));
			if (verbose) {
				fprintf(stderr, "\tskip over member data %d of %zd bytes\n", i, data_size);
			}
			lseek(iarch, data_size, SEEK_CUR);
		}

		for (int i = 0; i < member; ++i) {
			tarasaur_directory_t header;
			memset(name_buff, 0, sizeof(name_buff));
			read(iarch, &header, sizeof(tarasaur_directory_t));
			strncpy(name_buff, header.tarasaur_name, TARASAUR_MAX_NAME_LEN);

			printf("\tfile name: %s\n", name_buff);
			mode_conversion(header.tarasaur_mode, str);
			printf("\t\tmode:\t%s\n", str);
			pwd = getpwuid(header.tarasaur_uid);
			printf("\t\tuser:\t%s\n", pwd->pw_name);
			guid = getgrgid(header.tarasaur_gid);
			printf("\t\tgroup:\t%s\n", guid->gr_name);
			printf("\t\tsize:\t%ld\n", header.tarasaur_size);

			localtime_r(&header.tarasaur_mtim.tv_sec, &tm);
			strftime(time_buf, sizeof(time_buf),
					"%Y-%m-%d %H:%M:%S %Z",
					&tm);

			printf("\t\tmtime\t%s\n", time_buf);

			localtime_r(&header.tarasaur_atim.tv_sec, &tm);
			strftime(time_buf, sizeof(time_buf),
					"%Y-%m-%d %H:%M:%S %Z",
					&tm);

			printf("\t\tatime\t%s\n", time_buf);
			printf("\t\tcrc32 header:\t0x%08x\n", header.crc32_header);
			printf("\t\tcrc32 data:\t0x%08x\n", header.crc32_data);
			


		}
		
	}
		



	if(option == ACTION_CREATE)
	{
		if(file != NULL){
			//still need to check if file exist....
			iarch = open(file, O_WRONLY | O_CREAT | O_TRUNC, 0664);
			chmod(file, 0664);
		}
		//writing header bs	
		write(iarch, TARASAUR_MAGIC_NUMBER, strlen(TARASAUR_MAGIC_NUMBER));
		write(iarch, &version, sizeof(version));
		member = argc - optind;
		write(iarch, &member, sizeof(member));
		entry = malloc(sizeof(tarasaur_directory_t) * member);
		//Linked list init
		entry_node * head = NULL;
		entry_node * tail  = NULL;


		for(int i = optind; i<argc; ++i){
			//struct to store info
			buffer = malloc(sizeof(struct stat));
			stat(argv[i], buffer);
			size = buffer->st_size;
			if(verbose)
			{
				printf("file name: %s\tsize:%ld\n", argv[i], size);
			}
			write(iarch, &size, sizeof(size));
			entry_node * newNode = malloc(sizeof(entry_node));
			newNode->next = NULL;


			//metadata? 
			strncpy(newNode->data.tarasaur_name, argv[i], TARASAUR_MAX_NAME_LEN - 1);
			newNode->data.tarasaur_size = size;
			newNode->data.tarasaur_mode = buffer->st_mode;
			newNode->data.tarasaur_uid = buffer->st_uid;
			newNode->data.tarasaur_gid = buffer->st_gid;
			newNode->data.tarasaur_atim = buffer->st_atim;
			newNode->data.tarasaur_mtim = buffer->st_mtim;
			newNode->data.tarasaur_data_offset = lseek(iarch, 0, SEEK_CUR);
	
		
			//allocate buffer dynamically
			reading = malloc(size);
			if(!reading){
				perror("failed");
				exit(EXIT_FAILURE);
			}
				
			fd = open(argv[i], O_RDONLY);
			if(fd <  0)
			{
				perror("failed to open");
				free(reading);
				exit(EXIT_FAILURE);
			}

			bytes = read(fd, reading, size);
			if(bytes < 0)
			{
				perror("failed to read");
				close(fd);
				free(reading);
				exit(EXIT_FAILURE);
			}

			//check sum data
        	crc32_data = crc32(0x0, Z_NULL, 0);
			crc32_data = crc32(crc32_data, (const unsigned char *)reading, bytes);
			newNode->data.crc32_data = crc32_data;

			newNode->data.crc32_header = 0;
        	crc32_header = crc32(0x0, Z_NULL, 0);
			crc32_header = crc32(crc32_header, (const unsigned char *)&(newNode->data), sizeof(tarasaur_directory_t));
			newNode->data.crc32_header = crc32_header;
			
			if(!head){
				head = newNode;
				tail = newNode;
			} else {
				tail->next = newNode;
				tail=newNode;
			}

			 //write actual data
			 write(iarch, reading, bytes);
			 

		

		}

		//write metadata
		entry_node * curr = head;
		while(curr)
		{
			write(iarch, &curr->data, sizeof(tarasaur_directory_t));
			curr = curr ->next;
		}


		//memory be gone!
		free(entry);
		free(buffer);
		free(reading);
		curr = head;
		while(curr)
		{
			entry_node * temp = curr;
			curr = curr->next;
			free(temp);
		}


		close(fd);
		close(iarch);

		return EXIT_SUCCESS;

	}
	if(file)
		return 0;
	if(verbose)
		return 0;

	return EXIT_SUCCESS;
}

void mode_conversion(mode_t mode , char * str)
{
	str[0] = (mode & S_IRUSR) ? 'r' : '-';
	str[1] = (mode & S_IWUSR) ? 'w' : '-';
	str[2] = (mode & S_IXUSR) ? 'x' : '-';
	str[3] = (mode & S_IRGRP) ? 'r' : '-';
	str[4] = (mode & S_IWGRP) ? 'w' : '-';
	str[5] = (mode & S_IXGRP) ? 'x' : '-';
	str[6] = (mode & S_IROTH) ? 'r' : '-';
	str[7] = (mode & S_IWOTH) ? 'w' : '-';
	str[8] = (mode & S_IXOTH) ? 'x' : '-';
	str[9] = '\0';
}










