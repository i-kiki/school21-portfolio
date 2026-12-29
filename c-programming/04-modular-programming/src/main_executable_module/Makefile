CC = gcc
CFLAGS = -Wall -Werror -Wextra
BUILD_DIR = ../../build

SRC_1 = ../data_module/data_module_entry.c ../data_module/data_process.c ../data_libs/data_io.c ../data_libs/data_stat.c
SRC_2 = ../yet_another_decision_module/yet_another_decision_module_entry.c ../yet_another_decision_module/decision.c ../data_libs/data_io.c ../data_libs/data_stat.c
SRC_3 = main_executable_module.c ../data_libs/data_io.c ../data_libs/data_stat.c ../data_module/data_process.c ../yet_another_decision_module/decision.c
SRC_4 = main_executable_module.c ../data_libs/data_io.c ../data_module/data_process.c ../yet_another_decision_module/decision.c
SRC_5 = main_executable_module.c ../data_libs/data_io.c ../yet_another_decision_module/decision.c

all: Quest_1 Quest_2 build build_with_static build_with_dynamic

Quest_1:
	mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) $(SRC_1) -lm -o $(BUILD_DIR)/Quest_1

Quest_2:
	mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) $(SRC_2) -lm -o $(BUILD_DIR)/Quest_2

build:
	mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) $(SRC_3) -lm -o $(BUILD_DIR)/Quest_3

data_stat.a:
	$(CC) $(CFLAGS) -c ../data_libs/data_stat.c -o data_stat.o
	ar rcs data_stat.a data_stat.o
	rm -f data_stat.o

build_with_static: data_stat.a
	mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) $(SRC_4) data_stat.a -lm -o $(BUILD_DIR)/Quest_4

data_process.so:
	mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -shared -fPIC ../data_module/data_process.c ../data_libs/data_stat.c -lm -o $(BUILD_DIR)/data_process.so

build_with_dynamic: data_process.so
	mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) $(SRC_5) $(BUILD_DIR)/data_process.so -Wl,-rpath,'$$ORIGIN' -lm -o $(BUILD_DIR)/Quest_5

clean:
	rm -f *.o *.a *.so
	rm -f $(BUILD_DIR)/Quest_1 $(BUILD_DIR)/Quest_2 $(BUILD_DIR)/Quest_3 $(BUILD_DIR)/Quest_4 $(BUILD_DIR)/Quest_5 $(BUILD_DIR)/data_process.so

rebuild: clean all