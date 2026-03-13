CXX = g++
CXXFLAGS = -Wall -Iinclude -std=c++17
TARGET = parking_app
SRCS = $(wildcard src/*.cpp)

all:
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET)

# NEW: Command to remove the executable and clear logs
reset:
	rm -f $(TARGET)
	rm -f logs/*.txt
	touch logs/.gitkeep