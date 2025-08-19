GCC_FLAGS = -Wall -Werror -Wextra -std=c11
SANITAIZER = -g -fsanitize=address
TEST_FLAGS = $(shell pkg-config --cflags --libs check) #-lcheck -lm -lpthread
GCOV_FLAGS = -fprofile-arcs -ftest-coverage
EXE=test.out

# Папки поиска
SRC_DIR = .
TEST_DIR = ./test
OBJ_DIR = ./objs
TEST_OBJ_DIR = ./test/objs
BUILD_PATH=./


SRC_C_FILES := $(shell find $(SRC_DIR) -name "s21_*.c")
OBJS_C_FILES := $(addprefix $(OBJ_DIR)/, $(notdir $(SRC_C_FILES:.c=.o)))


TEST_C_FILES := $(shell find $(TEST_DIR) -name "test_*.c")
OBJS_TEST_FILES := $(addprefix $(TEST_OBJ_DIR)/, $(notdir $(TEST_C_FILES:.c=.o)))

# =============================================================================
# Platform-Specific Configuration
# =============================================================================
ifeq ($(shell uname),Darwin)
    OPENCMD ::= open
else ifneq ($(shell uname -r | grep -i microsoft),)
    ifneq ($(shell which wslview 2>/dev/null),)
        OPENCMD ::= wslview
    else
        OPENCMD ::= cmd.exe /c start
    endif
else
    OPENCMD ::= xdg-open
endif

all: s21_matrix.a test gcov_report

rebuild: clean all

test: $(OBJS_TEST_FILES) s21_matrix.a main.o
	gcc $(OBJS_TEST_FILES) $(OBJS_C_FILES) main.o $(TEST_FLAGS)
	valgrind --tool=memcheck --leak-check=full --track-origins=yes ./a.out

s21_matrix.a: $(OBJS_C_FILES)
	ar rcs s21_matrix.a $(OBJS_C_FILES)
	ranlib s21_matrix.a

main.o: $(TEST_DIR)/main.c
	gcc -c $(GCC_FLAGS) -o $@ $<


$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	gcc $(GCC_FLAGS) -c $< -o $@

$(TEST_OBJ_DIR)/%.o: $(TEST_DIR)/%.c | $(TEST_OBJ_DIR)
	gcc $(GCC_FLAGS) -c $< -o $@

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

$(TEST_OBJ_DIR):
	mkdir -p $(TEST_OBJ_DIR)

gcov_report: s21_matrix.a
	gcc $(GCC_FLAGS) --coverage $(TEST_DIR)/main.c $(TEST_C_FILES) $(SRC_C_FILES) s21_matrix.a -L. s21_matrix.a $(TEST_FLAGS) -o $(BUILD_PATH)$(EXE) 
	$(BUILD_PATH)$(EXE)
	lcov -t "Report" -c -d $(BUILD_PATH) --output-file $(BUILD_PATH)coverage.info
	genhtml $(BUILD_PATH)coverage.info --output-directory $(BUILD_PATH)report/
	open $(BUILD_PATH)report/index.html

clean: 
	rm -rf *.a *.out *.info
	rm -rf $(OBJ_DIR)/*.o
	rm -rf $(TEST_OBJ_DIR)/*.o
	rm -rf $(OBJ_DIR)
	rm -rf $(TEST_OBJ_DIR)
	rm -rf *.o
	rm -rf *.gcno *.gcov *.gcda
	rm -rf report/
