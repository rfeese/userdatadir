/*
 * Copyright 2023 Roger Feese
 */
#include <stdio.h>
#include <stdlib.h>
#include "src/userdatadir.h"

int main(int argc, char* argv[]){

	// create a userdatadir directory in an appropriate place
	if(!userdatadir_init("userdatadir_example")){
		printf("Error while initializing userdatadir: %s\n", userdatadir_get_error());
	}

	return EXIT_SUCCESS;
}
