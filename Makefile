# Compiler
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra

# Source files
SRCS = main.cc lexer.cc dfa_parser.cc

# Object files
OBJS = $(SRCS:.cc=.o)

# Output files
TARGET = dfa_parser

all: $(TARGET)

# Link object files
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^
	
# Compile .cc files to .o
%.o: %.cc
	$(CXX) $(CXXFLAGS) -c $< -o $@
	
clean:
	rm -f $(OBJS) $(TARGET)
