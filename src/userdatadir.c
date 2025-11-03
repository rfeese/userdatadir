/*
 * Copyright 2025 Roger Feese
 */
#include <stdio.h>
#include <sys/stat.h>
#include <stdlib.h>
#include <string.h>
#include "userdatadir.h"

#define USERDATADIR_ERROR_MSG_LEN 128

typedef struct s_userdatadir {
	char dirname[32]; // application-specific data dir name
	char userdatadir[256]; // full user_data dir path
	int ok;
	char error_msg[USERDATADIR_ERROR_MSG_LEN];
} t_userdatadir;

t_userdatadir userdatadir = { .dirname = "", .userdatadir = "userdata" }; // default dir is userdata in current directory.

int _userdatadir_init(){

	if(userdatadir.ok){
		return 1;
	}

	/* find user data directory */
#ifndef WIN32
	/* for UNIX systems */
	char user_data_base[200] = { '\0' };

	/* try XDG standard */
	char *xdg_user_data = getenv("XDG_DATA_HOME");
	if(xdg_user_data != NULL){
		if(strlen(xdg_user_data) > sizeof(user_data_base)){
			snprintf(userdatadir.error_msg, USERDATADIR_ERROR_MSG_LEN, "Your XDG user data path is too long for me to use.");
		}
		else{
			snprintf(user_data_base, sizeof(user_data_base), "%s", xdg_user_data);
		}
	}

	if(strlen(user_data_base) == 0){
		/* find HOME directory */
		char *homedir = getenv("HOME");
		if(homedir == NULL){
			snprintf(userdatadir.error_msg, USERDATADIR_ERROR_MSG_LEN, "Unable to find HOME directory for user data.");
			//exit?
			userdatadir.ok = 0;
		}
		else{
			if(strlen(homedir) + strlen("/.local/share")  > sizeof(user_data_base)){
				snprintf(userdatadir.error_msg, USERDATADIR_ERROR_MSG_LEN, "Your XDG user data path is too long for me to use.");
			}
			else{
				snprintf(user_data_base, sizeof(user_data_base), "%s/.local/share", homedir);
			}
		}
	}

	if(strlen(user_data_base) > 0){
		if(strlen(user_data_base) + strlen("/") + strlen(userdatadir.dirname) > sizeof(userdatadir.userdatadir)){
			snprintf(userdatadir.error_msg, USERDATADIR_ERROR_MSG_LEN, "Your user_data directory path is too long for me to use.");
		}
		snprintf(userdatadir.userdatadir, sizeof(userdatadir.userdatadir), "%s/%s", user_data_base, userdatadir.dirname);
	}
#endif

	//create dir if it doesn't exist
	struct stat st;
	if(stat(userdatadir.userdatadir, &st) == 0){
		userdatadir.ok = 1; //found
	}
	else{ //create
		
#ifdef WIN32
		if(_mkdir(userdatadir.userdatadir) == 0){
#else
		if(mkdir(userdatadir.userdatadir, 0755) == 0){
#endif
			userdatadir.ok = 1;
		}
		else{
			snprintf(userdatadir.error_msg, USERDATADIR_ERROR_MSG_LEN, "Unable to create user data directory.");
			userdatadir.ok = 0;
			return 0;
		}
	}
	return 1;
}

int userdatadir_init(char userdata_dirname[]){

	if(!strlen(userdata_dirname)){
		snprintf(userdatadir.error_msg, USERDATADIR_ERROR_MSG_LEN, "Specified user data dirname was empty.");
		return 0;
	}

	snprintf(userdatadir.dirname, 32, "%s", userdata_dirname);
	userdatadir.error_msg[0] = '\0';

	return _userdatadir_init();	
}

const char *userdatadir_get_dir(){
	if(!userdatadir.ok){
		return "";
	}
	return userdatadir.userdatadir;
}

const char *userdatadir_get_error(){
	return userdatadir.error_msg;
}
