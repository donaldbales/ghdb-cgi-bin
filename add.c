#include <stdio.h>

#include <ctype.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

#include "mysql.h"
#include "ghdb-cgi-bin.h"

/*
gcc add.c    -o add.cgi    -Wall -Wextra -I /usr/include/mysql -l mysqlclient && chmod 755 add.cgi    && sudo cp add.cgi    /usr/lib/cgi-bin

clear && cppcheck --enable=all --force --suppress=variableScope --suppress=missingIncludeSystem --suppress=*:*\/usr/include/stdlib.h --suppress=*:*\/usr/include/aarch64-linux-gnu/bits/stdlib-ldbl.h --suppress=*:*\/usr/include/aarch64-linux-gnu/bits/stdio-ldbl.h --suppress=*:*\/usr/include/aarch64-linux-gnu/bits/stdio.h --suppress=*:*\/usr/include/aarch64-linux-gnu/bits/byteswap.h --suppress=*:*\/usr/include/aarch64-linux-gnu/bits/uintn-identity.h -I /usr/include -I /usr/include/linux -I /usr/include/mysql -I /usr/lib/gcc/aarch64-linux-gnu/13/include -I /usr/include/aarch64-linux-gnu/ --checkers-report=checker_report.txt add.c
*/

int main()
{
	int i = 0;

	const char *file_buffer = NULL;
	const char *file_name = "/var/www/html/ghdbform.html";
	char *pointer = NULL;
	char *temp_buffer = NULL;

	/*
		Get the HTML template
	*/
	file_buffer = get_asset(file_name);

	temp_buffer = malloc(strlen(file_buffer) + 1);
	if (temp_buffer == NULL) 
	{
		printf("Failed to allocate %zu bytes of memory for temp_buffer.\n", strlen(file_buffer) + 1);
		exit(EXIT_FAILURE);
	}
	strcpy(temp_buffer, file_buffer);

	for (i=0; i<NUM_FIELDS; i++)
	{
		pointer = strrep(temp_buffer, fields[i].cb, "");
		free(temp_buffer);
		temp_buffer = pointer;
	}
	pointer = strrep(temp_buffer, "{submit}", "Insert");
	free(temp_buffer);
	temp_buffer = pointer;
	pointer = strrep(temp_buffer, "action.cgi", "insert.cgi");
	free(temp_buffer);
	temp_buffer = pointer;

	printf("Content-Type:text/html;charset=iso-8859-1\n\n");
	puts(temp_buffer);
	free(temp_buffer);

	return 0;
}