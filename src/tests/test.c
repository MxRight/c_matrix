#include "test.h"

int main(void) {
  int num_failures = 0;

  Suite *test_suite[] = {

      test_mult_matrix(),
      test_mult_number(),
      test_sub_matrix(),
      test_sum_matrix(),
      test_create_matrix(),
      test_eq_matrix(),
      test_transpose(),
      test_calc_complements(),
      test_determinant(),
      test_inverse_matrix(),
      test_remove_matrix(),
      test_is_matrix_correct(),
      NULL};

  for (int i = 0; test_suite[i] != NULL; ++i) {
    SRunner *runner = srunner_create(test_suite[i]);
    srunner_set_fork_status(runner, CK_NOFORK);
    srunner_run_all(runner, CK_NORMAL);
    num_failures += srunner_ntests_failed(runner);
    srunner_free(runner);
  }

  printf("========== NUMBER OF FAILURES: %d ==========\n", num_failures);
  return 0;
}
