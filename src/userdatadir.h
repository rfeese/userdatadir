/*
 * Copyright 2025 Roger Feese
 */
#ifndef USERDATADIR_H
#define USERDATADIR_H

/**
 * Initialize the user data directory; Find location for user data.
 *
 * \param user_data_dirname The directory name to contain user data.
 * \return 1 if suitable user data directory was found.
 */
int userdatadir_init(char userdata_dirname[]);

/**
 * Get the current user data directory.
 *
 * \return String representing user data file path.
 */
const char *userdatadir_get_dir();

/**
 * Get the most recent error.
 *
 * \return Error string.
 */
const char *userdatadir_get_error();
#endif //USERDATADIR_H
