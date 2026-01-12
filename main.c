#include <stdio.h>
#include <stdlib.h>

#include <c_utils/tst.h>
#include <c_utils.h>

int main(int argc, char** argv)
{
	printf("Hello\n");
	printf("%i\n", test1(4,2));
	printf("%i\n", test2(4,2));
	char** tstptr;
	stprintf(tstptr, "TST %i", test1(6,3));
	printf("%s\n", *tstptr);
	free(*tstptr);
	return EXIT_SUCCESS;
}
