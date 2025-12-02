CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic -g

TARGET = lab13
SRCS = lab13.cpp

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRCS)

clean:
	rm -f $(TARGET)
