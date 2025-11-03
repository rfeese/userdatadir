#include <string.h>
#include <stdlib.h>
#include "../../Unity/src/unity.h"
#include "../src/userdatadir.h"

char *xdg_data_home_orig = NULL;
char *home_orig = NULL;

// runs before each test
void setUp(void){
	// save original env
	xdg_data_home_orig = getenv("XDG_DATA_HOME");
	home_orig = getenv("HOME");
	// set test env
	setenv("XDG_DATA_HOME", "./fixtures", 1);
}

//runs after each test
void tearDown(void){
}

void test_userdatadir_init(){
	TEST_ASSERT_EQUAL_INT_MESSAGE(0, userdatadir_init(""), "Userdatadir init for empty dirname should fail.");
	TEST_ASSERT_NOT_EQUAL_INT_MESSAGE(0, strnlen(userdatadir_get_error(), 32), "There should be an error message.");

	// test usage of XDG_DATA_HOME
	setenv("XDG_DATA_HOME", "./fixtures", 1);
	TEST_ASSERT_EQUAL_INT_MESSAGE(1, userdatadir_init("userdatadirtest"), "Userdatadir init with XDG_DATA_HOME should succeed.");
	TEST_ASSERT_EQUAL_STRING_MESSAGE("./fixtures/userdatadirtest", userdatadir_get_dir(), "XDG_DATA_HOME specified dir should be returned.");

	// test usage of HOME
	//userdatadir_reset();
	unsetenv("XDG_DATA_HOME");
	setenv("HOME", "./fixtures", 1);
	TEST_ASSERT_EQUAL_INT_MESSAGE(1, userdatadir_init("userdatadirtest"), "Userdatadir init with HOME should succeed.");
	TEST_ASSERT_EQUAL_STRING_MESSAGE("./fixtures/userdatadirtest", userdatadir_get_dir(), "HOME specified userdatadir should be returned.");
}

int main(){
	UNITY_BEGIN();
	RUN_TEST(test_userdatadir_init);
	return UNITY_END();
}
