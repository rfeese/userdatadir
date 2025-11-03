SHELL=/bin/sh
CC=$(CROSS)gcc
PKG_CONFIG=$(CROSS)pkg-config
CFLAGS=-g -Wall
UNITY=../../Unity/src/unity.c

.PHONY: all test clean

# default - run tests
all test:  test_userdatadir
	-./test_userdatadir

test_internal: test_userdatadir_internal
	-./test_userdatadir_internal

# build tests
test_userdatadir: $(UNITY) test_userdatadir.c ../src/userdatadir.h ../src/userdatadir.c
	$(CC) $(CFLAGS) $(UNITY) -fno-builtin-printf test_userdatadir.c ../src/userdatadir.c -o test_userdatadir

test_userdatadir_internal: $(UNITY) test_userdatadir_internal.c ../src/userdatadir.h ../src/userdatadir.c
	$(CC) $(CFLAGS) $(UNITY) -fno-builtin-printf test_userdatadir_internal.c -o test_userdatadir_internal

# delete compiled binaries
clean test_clean:
	- rm test_userdatadir
