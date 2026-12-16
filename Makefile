CXX = g++
CXXFLAGS = -std=c++17 -O2 -Wall -I.

SRCS = main.cpp lexer.cpp parser.cpp semantic.cpp ir.cpp optimizer.cpp codegen.cpp
OBJS = $(SRCS:.cpp=.o)
TARGET = zeid

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET) examples/test.zeid

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all run clean
