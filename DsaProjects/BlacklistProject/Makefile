CC = gcc
CXX = g++

CFLAGS = -Wall -Werror -std=c99 -g

CXXFLAGS = -Wall -std=c++11

TARGET_C = blacklist
TARGET_CXX = compare
SRC_C = blacklist.c
SRC_CXX = compare_output.cpp

all: $(TARGET_C) $(TARGET_CXX)

$(TARGET_C): $(TARGET_C).o
	$(CC) $(CFLAGS) $(TARGET_C).o -o $(TARGET_C)

$(TARGET_C).o: $(SRC_C)
	$(CC) $(CFLAGS) -c $(SRC_C) -o $(TARGET_C).o

$(TARGET_CXX): $(SRC_CXX)
	$(CXX) $(CXXFLAGS) $(SRC_CXX) -o $(TARGET_CXX)

check: $(TARGET_C) $(TARGET_CXX)
	@echo ""
	@echo "--- RUNNING CORRECTNESS CHECK (TOP 10 PASSWORDS) ---"
	sort leakedPasswordList.txt | uniq -c | sort -k1rn | head -n 10 > reference.txt
	./blacklist 10 < leakedPasswordList.txt > my_output.txt
	./compare my_output.txt reference.txt
	rm -f reference.txt my_output.txt

clean:
	rm -f *.o $(TARGET_C) $(TARGET_CXX)

submit: clean
	@echo "Creating submission file 20240987.tar.gz..."
	tar -czf 20240987.tar.gz $(SRC_C) Makefile readme.txt $(SRC_CXX)

.PHONY: all clean submit check