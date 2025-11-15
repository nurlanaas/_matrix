CC=gcc
CFLAGS = -Wall -Werror -Wextra -std=c11 
OS_NAME = $(shell uname -s)

ifeq ($(OS_NAME),Linux) 
	LIB_FLAGS = $(shell pkg-config --libs check)
endif
ifeq ($(OS_NAME),Darwin)
	LIB_FLAGS = $(shell pkg-config --libs check)
endif

all: s21_matrix.a test gcov_report

s21_matrix.a: 
	${CC} -c $(CFLAGS) s21_matrix.c
	ar rcs $@ s21_matrix.o
	-rm -rf *.o
	
test1: 
	$(CC) $(CFLAGS) s21_matrix.c test.c

test: s21_matrix.a
	${CC} $(CFLAGS) -o test tests.c s21_matrix.a $(LIB_FLAGS)
	./test

gcov_report:
	gcc --coverage s21_matrix.c tests.c -o test $(LIB_FLAGS) 
	./test
	lcov -t "s21_test" -o s21_test.info -c -d .
	genhtml -o report s21_test.info

clean:
	-rm -rf *.o *.gcda *.gcno *.gcov *result coverage.info s21_test.info s21_matrix.a test report a.out

clang:
	cp ../materials/linters/.clang-format .
	clang-format -i -style=Google *.c *.h
	clang-format -n -style=Google *.c *.h
	rm .clang-format

rebuild: clean all

