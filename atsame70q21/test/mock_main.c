#include <CUnit/CUnit.h>
#include <CUnit/Basic.h> 
#include <stdio.h>

int main(void) {

    if (CU_initialize_registry() != CUE_SUCCESS) {
        return CU_get_error();
    }
    // CU_pSuite pSuite = CU_add_suite("Suite Name", NULL, NULL);


    //TODO: Add your tests here for functions
    //We have to make one for kicker functions aswell
    CU_basic_run_tests();

    CU_cleanup_registry();
    return CU_get_error();
}
