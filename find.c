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
gcc find.c   -o find.cgi   -Wall -Wextra -I /usr/include/mysql -l mysqlclient && chmod 755 find.cgi   && sudo cp find.cgi   /usr/lib/cgi-bin

clear && cppcheck --enable=all --force --suppress=variableScope --suppress=missingIncludeSystem -I /usr/include -I /usr/include/mysql -I /usr/lib/gcc/aarch64-linux-gnu/13/include -I /usr/include/aarch64-linux-gnu/ --checkers-report=checker_report.txt find.c

clear && cppcheck --enable=all --force --suppress=variableScope --suppress=missingIncludeSystem --suppress=*:*\/usr/include/stdlib.h --suppress=*:*\/usr/include/aarch64-linux-gnu/bits/stdlib-ldbl.h --suppress=*:*\/usr/include/aarch64-linux-gnu/bits/stdio-ldbl.h --suppress=*:*\/usr/include/aarch64-linux-gnu/bits/stdio.h --suppress=*:*\/usr/include/aarch64-linux-gnu/bits/byteswap.h --suppress=*:*\/usr/include/aarch64-linux-gnu/bits/uintn-identity.h -I /usr/include -I /usr/include/linux -I /usr/include/mysql -I /usr/lib/gcc/aarch64-linux-gnu/13/include -I /usr/include/aarch64-linux-gnu/ --checkers-report=checker_report.txt find.c
*/

int main()
{
	int i = 0;

	const char *file_buffer = NULL;
	const char *file_name = "/var/www/html/ghdbform.html";
	char *pointer = NULL;
	char *temp_buffer = NULL;

	debug = getenv("GHDB_DEBUG") == NULL ? 0 : atoi(getenv("GHDB_DEBUG"));

	/*
		Get the HTML template
	*/
	file_buffer = get_asset(file_name);


	temp_buffer = malloc(strlen(file_buffer) + 1);
	if (temp_buffer == NULL) 
	{
		fprintf(stderr, "Failed to allocate %zu bytes of memory for temp_buffer.\n", strlen(file_buffer) + 1);
		exit(EXIT_FAILURE);
	}
	strcpy(temp_buffer, file_buffer);

	for (i=0; i<NUM_FIELDS; i++)
	{
		pointer = strrep(temp_buffer, fields[i].cb, "");
		free(temp_buffer);
		temp_buffer = pointer;
	}
	pointer = strrep(temp_buffer, "{submit}", "Find");
	free(temp_buffer);
	temp_buffer = pointer;
	pointer = strrep(temp_buffer, "action.cgi", "select.cgi");
	free(temp_buffer);
	temp_buffer = pointer;

	printf("Content-Type:text/html;charset=iso-8859-1\n\n");
	puts(temp_buffer);
	free(temp_buffer);


	return 0;
}