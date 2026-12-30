#include <CUnit/Basic.h>
#include "gc.h"
#include "gc_internal.h"

int init_suite(void) {
  // Change this function if you want to do something *before* you
  // run a test suite
  return 0;
}

int clean_suite(void) {
  // Change this function if you want to do something *after* you
  // run a test suite
  return 0;
}

void heap_create_destroy()
{
    heap_t *h = h_init(2048, true, 0.8);
    CU_ASSERT_PTR_NOT_NULL(h->pages);
    CU_ASSERT_EQUAL(h->num_pages, 1);
    h_delete(h);
}

void heap_allocate() {
    heap_t *h = h_init(2048 * 10, true, 0.8);
    CU_ASSERT_FALSE(h->pages[0].is_active);
    char *address = h_alloc_raw(h, 2040);
    CU_ASSERT_TRUE(is_allocated_bit(h, address));
    CU_ASSERT_TRUE(h->pages[0].is_active);
    CU_ASSERT_EQUAL(h_alloc_raw(h, 4000), NULL);
    CU_ASSERT_EQUAL(h_alloc_raw(h, 0), NULL);
    char *address_2 = h_alloc_raw(h, 1);
    CU_ASSERT_TRUE(h->pages[1].is_active);
    h_delete(h);
}

int main() {
  if (CU_initialize_registry() != CUE_SUCCESS)
    return CU_get_error();

  CU_pSuite my_test_suite = CU_add_suite("My awesome test suite", init_suite, clean_suite);
  if (my_test_suite == NULL) {
      CU_cleanup_registry();
      return CU_get_error();
  }

  if (
    (CU_add_test(my_test_suite, "Check if creating and destroying a heap works.", heap_create_destroy) == NULL) ||
    (CU_add_test(my_test_suite, "Check if allocating memory on our heap works", heap_allocate) == NULL) ||
    0
  )
  {
      CU_cleanup_registry();
      return CU_get_error();
  }

  CU_basic_set_mode(CU_BRM_NORMAL);
  CU_basic_run_tests();
  CU_cleanup_registry();
  return CU_get_error();
}