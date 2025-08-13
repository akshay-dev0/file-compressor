# Makefile for Huffman Coding Project

# Compiler
CXX = g++

# --- TO MODIFY ---
# Executable
EXE = exe
ENCODE = encode
DECODE = decode

# Directories
SRC_DIR = ../src
OBJ_DIR = ../Obj
OUTPUT_DIR = ../Output

# Module directories
FREQUENCY_TABLE_DIR = $(SRC_DIR)/Freq_Table
HEAP_SORT_DIR = $(SRC_DIR)/Heap_Sort
HUFFMAN_CODING_DIR = $(SRC_DIR)/Huffman_Coding
READ_WRITE_BIN_DIR = $(SRC_DIR)/ReadWrite_ToBin
MAIN_DIR = $(SRC_DIR)

# Include directories
FREQUENCY_TABLE_INCLUED_DIR = $(FREQUENCY_TABLE_DIR)
HEAP_SORT_INCLUED_DIR = $(HEAP_SORT_DIR)
HUFFMAN_CODING_INCLUED_DIR = $(HUFFMAN_CODING_DIR)
READ_WRITE_BIN_INCLUED_DIR = $(READ_WRITE_BIN_DIR)
COMMON_INCLUDE_DIR = ../Includes

# Compiler flags
CXXFLAGS =	-Wall -Wextra -std=c++11 \
			-I$(FREQUENCY_TABLE_INCLUED_DIR) \
			-I$(HEAP_SORT_INCLUED_DIR) \
			-I$(HUFFMAN_CODING_INCLUED_DIR) \
			-I$(HUFFMAN_CODING_INCLUED_DIR) \
			-I$(READ_WRITE_BIN_INCLUED_DIR) \
			-I$(COMMON_INCLUDE_DIR)

# Source files
SRCS = $(FREQUENCY_TABLE_DIR)/freqtable.cpp \
       $(HEAP_SORT_DIR)/heapsort.cpp \
       $(HUFFMAN_CODING_DIR)/huffmancoding.cpp \
       $(READ_WRITE_BIN_DIR)/readwritebin.cpp

# Main source file
ENCODE_SRC = $(MAIN_DIR)/huffEncode.cpp
DECODE_SRC = $(MAIN_DIR)/huffDecode.cpp

# Object files
OBJS = $(OBJ_DIR)/freqtable.o \
       $(OBJ_DIR)/heapsort.o \
       $(OBJ_DIR)/huffmancoding.o \
       $(OBJ_DIR)/readwritebin.o

# --- TO MODIFY ---
# Make two targets
# Executable name
TARGET = $(OUTPUT_DIR)/$(EXE)
TARGET_ENCODE = $(OUTPUT_DIR)/$(ENCODE)
TARGET_DECODE = $(OUTPUT_DIR)/$(DECODE)

# Compile whole project
all: create_dirs freqtable heapsort huffmancoding readwritebin huffencode huffdecode

create_dirs:
	mkdir -p $(OBJ_DIR) $(OUTPUT_DIR)

# Compile freqtable
freqtable: $(FREQUENCY_TABLE_DIR)/freqtable.cpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c $(FREQUENCY_TABLE_DIR)/freqtable.cpp -o $(OBJ_DIR)/freqtable.o

# Compile heapsort
heapsort: $(HEAP_SORT_DIR)/heapsort.cpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c $(HEAP_SORT_DIR)/heapsort.cpp -o $(OBJ_DIR)/heapsort.o

# Compile huffmancoding
huffmancoding: $(HUFFMAN_CODING_DIR)/huffmancoding.cpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c $(HUFFMAN_CODING_DIR)/huffmancoding.cpp -o $(OBJ_DIR)/huffmancoding.o

# Compile readwritebin
readwritebin: $(READ_WRITE_BIN_DIR)/readwritebin.cpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c $(READ_WRITE_BIN_DIR)/readwritebin.cpp -o $(OBJ_DIR)/readwritebin.o

# Compile main_huffencode
huffencode: $(MAIN_DIR)/huffEncode.cpp | $(OUTPUT_DIR)
	$(CXX) $(CXXFLAGS) $(ENCODE_SRC) $(OBJ_DIR)/freqtable.o $(OBJ_DIR)/heapsort.o $(OBJ_DIR)/huffmancoding.o $(OBJ_DIR)/readwritebin.o -o $(TARGET_ENCODE)

# Compile main_huffdecode
huffdecode: $(MAIN_DIR)/huffDecode.cpp | $(OUTPUT_DIR)
	$(CXX) $(CXXFLAGS) $(DECODE_SRC) $(OBJ_DIR)/huffmancoding.o $(OBJ_DIR)/readwritebin.o -o $(TARGET_DECODE)

# Clean up build files
clean:
	rm -f $(OBJS) $(TARGET_ENCODE) $(TARGET_DECODE)
	rm -rf $(OBJ_DIR)

# Phony targets
.PHONY: all clean create_dirs freqtable heapsort huffmancoding readwritebin huffencode