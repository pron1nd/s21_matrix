CC = gcc 
CFLAGS = -Wall -Wextra -Werror -std=c11

CHECK = -lcheck -lm -lsubunit
ARFLAGS = rcs

LIB = s21_matrix.a

SRC = s21_create_matrix.c \
	  s21_remove_matrix.c \
	  s21_calc_complements.c \
	  s21_determinant.c \
	  s21_eq_matrix.c \
	  s21_inverse_matrix.c \
	  s21_mult_matrix.c \
	  s21_mult_number.c \
	  s21_sub_matrix.c \
	  s21_sum_matrix.c \
	  s21_transpose.c


OBJECTS = $(SRC:.c=.o)

TEST = s21_matrix_test.c

all: $(LIB)

$(LIB): $(OBJECTS)
	ar rcs $(LIB) $(OBJECTS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

test: $(LIB)
	$(CC) $(CFLAGS) s21_matrix_test.c $(LIB) -lcheck -lm -lsubunit -o test

GCOVFLAGS = -fprofile-arcs -ftest-coverage

gcov_report: clean
	$(CC) $(CFLAGS) $(GCOVFLAGS) $(SRC) $(TEST) $(CHECK) -o test_runner
	./test_runner
	lcov -t "s21_matrix" \
	-o coverage.info \
	-c -d . \
	--rc branch_coverage=1 \
	--ignore-errors mismatch,unused
	lcov --remove coverage.info '*/s21_matrix_test.c' -o test coverage.info --ignore-errors unused
	genhtml coverage.info -o report 
	@echo "Отчет успешно пересобран в папке report/index.html" 

clean:
	rm -rf *.o *.a test test_runner
	rm -rf *.gcda *.gcno *.info report


.PHONY: all clean test gcov_report 