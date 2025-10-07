CC = gcc
CFLAGS = -Wall -Wextra -Werror -pedantic -std=c11 -g 
COVFLAGS = --coverage


TARGET = main_test_unit
LIB = s21_matrix.a
SRC = s21_create_matrix.c s21_remove_matrix.c s21_helper_funcs.c s21_eq_matrix.c\
s21_sum_matrix.c s21_sub_matrix.c s21_mult_matrix.c s21_mult_number.c s21_transpose.c\
s21_calc_complements.c s21_determinant.c s21_inverse_matrix.c

TEST_SRC = $(wildcard tests/*.c)
OBJ = $(SRC:.c=.o)
TEST_OBJ = $(TEST_SRC:.c=.o)
DEPS = s21_matrix.h s21_helper_funcs.h
LDFLAGS = -lcheck -lm -lpthread -lrt -lsubunit

.PHONY: all clean re test gcov_report style mem help

all: $(LIB) $(TARGET)


$(LIB): $(OBJ)
	ar rcs $@ $^


$(TARGET): $(TEST_OBJ) $(LIB)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)


%.o: %.c $(DEPS)
	$(CC) $(CFLAGS) -c $< -o $@


test: all
	./$(TARGET)


gcov_report: clean
	$(MAKE) CFLAGS="$(CFLAGS) $(COVFLAGS)" all
	./$(TARGET)
	gcovr -r . --exclude="tests/" --html --html-details -o coverage.html
	open coverage.html 2>/dev/null


clean:
	rm -f $(TARGET) *.o *.gcno *.gcda *.gcov $(LIB) coverage*.html coverage*.css tests/*.o tests/*.gcda tests/*.gcno


re: clean all


style:
	clang-format -style=Google -n *.c *.h tests/*.c tests/*.h
	clang-format -style=Google -i *.c *.h tests/*.c tests/*.h

mem: re 
	valgrind --tool=memcheck --leak-check=yes  ./main_test_unit

help:
	@echo "Доступные цели:"
	@echo "  all         - Сборка проекта"
	@echo "  clean       - Очистка"
	@echo "  test        - Запуск тестов"
	@echo "  gcov_report - Отчёт покрытия"
	@echo "  mem         - Тест на утечки памяти"
	@echo "  style       - Проверка на clang-format и форматировние стиля в случае необходимости"
	@echo "  re          - Пересборка проекта"
	@echo "  help        - Данная справка"

.DEFAULT:
	@$(MAKE) help


