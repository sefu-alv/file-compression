#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>
#include <stdint.h>
#include "tarasaur.h"

#define OPTIONS "xctTVf:hv"
/*Usage: tarasaur -[cxtTVf:vh] archive-file file...
	-c           create a new archive file
	-x           extract members from an existing archive file
	-t           short table of contents of archive file
	-T           long table of contents of archive file
	-V           validate the checksum/hash values
	-f filename  name of archive file to use
	-v           verbose output
	-h           show help text
*/
//-cccccccccccccccccccccccccc -f -x 
int main(int argc, char *argv[])
{
	tarasaur_action_t option;
	char * file = NULL;	

	{
		int opt = 0;
		while((opt = getopt(argc, argv, OPTIONS)) != 1)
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
				case 'v':
					break;
			}

		}

	}

	if(option)
		return 0;
	if(file)
		return 0;

	return EXIT_SUCCESS;
}

