#include "helpers.h"
#include "endian.h"
#define OPTIONS "xctTVf:hv"

void mode_conversion(mode_t mode, char * str);
int main(int argc, char *argv[])
{
	tarasaur_action_t option = ACTION_NONE;
	//tarasaur_directory_t dir;
	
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
					printf("Usage: tarasaur -[cxtTVf:vh] archive-file file...\n");
					printf("\t-c\t\t\tcreate a new archive file\n");
					printf("\t-x\t\t\textract members from an existing archive file\n");
					printf("\t-t\t\t\tshort table of contents of archive file\n");
					printf("\t-T\t\t\tlong table of contents of archive file\n");
					printf("\t-V\t\t\tvalidate the checksum/hash values\n");
					printf("\t-f filename name of archive file to use\n");
					printf("\t-v\t\t\tverbose output\n");
					printf("\t-h\t\t\tshow help text\n");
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
			//printf("Reading archive file: \"%s\"\n", readin);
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
			printf("\t\tmode:\t\t\t%s\n", str);
			pwd = getpwuid(header.tarasaur_uid);
			printf("\t\tuser:\t\t\t%s\n", pwd->pw_name);
			guid = getgrgid(header.tarasaur_gid);
			printf("\t\tgroup:\t\t\t%s\n", guid->gr_name);
			printf("\t\tsize:\t\t\t%ld\n", header.tarasaur_size);

			localtime_r(&header.tarasaur_mtim.tv_sec, &tm);
			strftime(time_buf, sizeof(time_buf),
					"%Y-%m-%d %H:%M:%S %Z",
					&tm);

			printf("\t\tmtime:\t\t\t%s\n", time_buf);

			localtime_r(&header.tarasaur_atim.tv_sec, &tm);
			strftime(time_buf, sizeof(time_buf),
					"%Y-%m-%d %H:%M:%S %Z",
					&tm);

			printf("\t\tatime:\t\t\t%s\n", time_buf);
			printf("\t\tcrc32 header:\t0x%08x\n", header.crc32_header);
			printf("\t\tcrc32 data:\t\t0x%08x\n", header.crc32_data);
			


		}
		
	}
	{
		off_t *position;
		size_t *data_sizes;
		off_t current_position;
		if(option == ACTION_VALIDATE)
		{
			if(file != NULL){
				iarch = open(file, O_RDONLY);
				if(iarch<0){
					fprintf(stderr, "failed to read\n");
					exit(EXIT_FAILURE);
				}
				readin = file;
			}
			if (file != NULL) {
				printf("Validating archive file:"
						"\"%s\"\n", file);
			}
			else {
				printf("Validating archive from stdin\n");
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

			position = malloc(member * sizeof(off_t));
			data_sizes = malloc(member * sizeof(size_t));

			for (int i = 0; i < member; ++i) {
				read(iarch, &data_size, sizeof(data_size));
				data_sizes[i] = data_size;
				position[i] = lseek(iarch, 0 , SEEK_CUR);
				if (verbose) {
					fprintf(stderr, "\tskip over member data %d of %zd bytes\n", i, data_size);
				}
				lseek(iarch, data_size, SEEK_CUR);
			}		
			for (int i = 0; i < member; ++i){
				tarasaur_directory_t val;
				memset(name_buff, 0, sizeof(name_buff));
				memset(&val, 0, sizeof(val));
				read(iarch, &val, sizeof(tarasaur_directory_t));
				strncpy(name_buff, val.tarasaur_name, TARASAUR_MAX_NAME_LEN);

				printf("Archive memeber: %s\n", name_buff);
				
				temp_crc = val.crc32_header;
				val.crc32_header = 0;
				crc32_header = crc32(0x0, Z_NULL, 0);
				crc32_header = crc32(crc32_header, (const unsigned char *)&val, sizeof(tarasaur_directory_t));

				val.crc32_header = temp_crc;
				if(val.crc32_header == crc32_header)
					printf("\theader file:\t0x%08x\tcalculated 0x%8x *** valid ***\n", val.crc32_header, crc32_header);
				else 
					printf("\theader file:\t0x%08x\tcalculated 0x%8x *** invalid ***\n", val.crc32_header, crc32_header);

				//allocate buffer dynamically
				size = val.tarasaur_size;
				reading = malloc(size);
				if(!reading){
					perror("failed");
					free(position);
					free(data_sizes);
					exit(EXIT_FAILURE);
				}
				current_position = lseek(iarch, 0, SEEK_CUR);	

				lseek(iarch, position[i], SEEK_SET);

				bytes = read(iarch, reading, val.tarasaur_size);
				if(bytes < 0)
				{
					perror("failed to read");
					free(reading);
					exit(EXIT_FAILURE);
				}

				crc32_data = crc32(0x0, Z_NULL, 0);
				crc32_data = crc32(crc32_data, (const unsigned char *)reading, bytes);
				if(crc32_data == val.crc32_data)
					printf("\tdata file:\t0x%08x\tcalculated 0x%8x *** valid ***\n", val.crc32_data, crc32_data);
				else
					printf("\tdata file:\t0x%08x\tcalculated 0x%8x *** invalid ***\n", val.crc32_data, crc32_data);

				free(reading);
				lseek(iarch, current_position, SEEK_SET);

			}
		free(position);
		free(data_sizes); 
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
			size_t size;
			stat(argv[i], &buffer);
			size = buffer.st_size;
			if(verbose)
			{
				printf("file name: %s\tsize:%ld\n", argv[i], size);
			}
			write(iarch, &size, sizeof(size));
			entry_node * newNode = malloc(sizeof(entry_node));
			newNode->next = NULL;
			memset(&newNode->data, 0, sizeof(tarasaur_directory_t));


			//metadata? 
			strncpy(newNode->data.tarasaur_name, argv[i], TARASAUR_MAX_NAME_LEN);
			newNode->data.tarasaur_size = size;
			newNode->data.tarasaur_mode = buffer.st_mode;
			newNode->data.tarasaur_uid = buffer.st_uid;
			newNode->data.tarasaur_gid = buffer.st_gid;
			newNode->data.tarasaur_atim = buffer.st_atim;
			newNode->data.tarasaur_mtim = buffer.st_mtim;
			//at start of data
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

			newNode->data.crc32_header = 0;
        	crc32_header = crc32(0x0, Z_NULL, 0);
			crc32_header = crc32(crc32_header, (const unsigned char *)&(newNode->data), sizeof(tarasaur_directory_t));
			newNode->data.crc32_header = crc32_header;

			//check sum data
        	crc32_data = crc32(0x0, Z_NULL, 0);
			crc32_data = crc32(crc32_data, (const unsigned char *)reading, bytes);
			newNode->data.crc32_data = crc32_data;


		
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

	{
		char buffer[10000];
		size_t bytes_read;
		size_t bytes_remaining;
		int from;
		int to;
		off_t current_pos;
		//struct utimbuf time_buf;
		if(option == ACTION_EXTRACT)
		{

			if(file != NULL){
				from = open(file, O_RDONLY);
				if(from<0){
					fprintf(stderr, "failed to read\n");
					exit(EXIT_FAILURE);
				}
				readin = file;
			
			}
			read(from, buf, strlen(TARASAUR_MAGIC_NUMBER));
			read(from, &version, sizeof(version));
			read(from, &member, sizeof(member));
 
			for (int i = 0; i < member; ++i) {
			read(from, &data_size, sizeof(data_size));
			if (verbose) {
				fprintf(stderr, "\tskip over member data %d of %zd bytes\n", i, data_size);
			}
			lseek(from, data_size, SEEK_CUR);
			}
			current_pos = lseek(from, 0, SEEK_CUR);
			for (int i = 0; i < member; ++i) {
				tarasaur_directory_t header;
				memset(name_buff, 0, sizeof(name_buff));
				read(from, &header, sizeof(tarasaur_directory_t));
				strncpy(name_buff, header.tarasaur_name, TARASAUR_MAX_NAME_LEN);
				current_pos += sizeof(tarasaur_directory_t);
				
				to = open(name_buff, O_WRONLY | O_CREAT | O_TRUNC, 0666);
				chmod(name_buff, header.tarasaur_mode);

				lseek(from, header.tarasaur_data_offset, SEEK_SET);
				bytes_remaining = header.tarasaur_size;	
				while(bytes_remaining > 0){
					size_t to_read = MIN(bytes_remaining ,sizeof(buffer) );
					bytes_read = read(from, buffer, to_read);
					write(to, buffer, bytes_read);
					bytes_remaining -= bytes_read;
				}
				//time_buf.modtime = header.tarasaur_mtim;
				//utime(name_buff,&time_buf);
				close(to);

				lseek(from, current_pos, SEEK_SET);
			}

			//chmod(file, 0664);
			close(from);
			//writing header bs	
			return EXIT_SUCCESS;
		}
		

	}


	return EXIT_SUCCESS;
}

void mode_conversion(mode_t mode , char * str)
{
	str[0] = '-';
	str[1] = (mode & S_IRUSR) ? 'r' : '-';
	str[2] = (mode & S_IWUSR) ? 'w' : '-';
	str[3] = (mode & S_IXUSR) ? 'x' : '-';
	str[4] = (mode & S_IRGRP) ? 'r' : '-';
	str[5] = (mode & S_IWGRP) ? 'w' : '-';
	str[6] = (mode & S_IXGRP) ? 'x' : '-';
	str[7] = (mode & S_IROTH) ? 'r' : '-';
	str[8] = (mode & S_IWOTH) ? 'w' : '-';
	str[9] = (mode & S_IXOTH) ? 'x' : '-';
	str[10] = '\0';
}










