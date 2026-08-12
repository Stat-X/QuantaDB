CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -I.

OBJECTS = build/obj_files/disk_manager.o \
		  build/obj_files/page.o \
		  build/obj_files/storage_manager.o \
		  build/obj_files/test.o

TARGET = build/qdb.exe

.PHONY: all run

all: $(TARGET)

run: all
	./$(TARGET)

build/obj_files/disk_manager.o: DiscManager/disk_manager.cpp DiscManager/headers/disk_manager.hpp
	$(CXX) $(CXXFLAGS) $< -c -o $@

build/obj_files/page.o: PageManager/page.cpp PageManager/headers/page.hpp
	$(CXX) $(CXXFLAGS) $< -c -o $@

build/obj_files/test.o: test.cpp
	$(CXX) $(CXXFLAGS) $< -c -o $@

build/obj_files/storage_manager.o: StorageManager\headers\storage_manager.cpp StorageManager\headers\storage_manager.hpp
	$(CXX) $(CXXFLAGS) $< -c -o $@

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) $^ -o $@




