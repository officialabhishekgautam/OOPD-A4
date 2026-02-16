# Compiler and Flags
CXX = g++
CXXFLAGS = -std=c++17 -Wall

# Flags for Debugging and Optimization
DEBUGFLAGS = -g
OPTFLAGS = -O2

# Source and Object Files
SRC_Q1 = main.cpp Author.cpp Publication.cpp
OBJ_Q1 = $(SRC_Q1:.cpp=.o)

SRC_Q2 = main2.cpp
OBJ_Q2 = $(SRC_Q2:.cpp=.o)

SRC_Q3 = main3.cpp
OBJ_Q3 = $(SRC_Q3:.cpp=.o)

# Targets
all: debug_q1 optimized_q1 debug_q2 optimized_q2 debug_q3 optimized_q3

# Debug and Optimized for Question 1
debug_q1: $(OBJ_Q1)
	$(CXX) $(DEBUGFLAGS) -o debug_q1 $(OBJ_Q1)

optimized_q1: $(OBJ_Q1)
	$(CXX) $(OPTFLAGS) -o optimized_q1 $(OBJ_Q1)

# Debug and Optimized for Question 2
debug_q2: $(SRC_Q2)
	$(CXX) $(DEBUGFLAGS) -o debug_q2 $(SRC_Q2)

optimized_q2: $(SRC_Q2)
	$(CXX) $(OPTFLAGS) -o optimized_q2 $(SRC_Q2)

# Debug and Optimized for Question 3
debug_q3: $(SRC_Q3)
	$(CXX) $(DEBUGFLAGS) -o debug_q3 $(SRC_Q3)

optimized_q3: $(SRC_Q3)
	$(CXX) $(OPTFLAGS) -o optimized_q3 $(SRC_Q3)

# Clean Target
clean:
	rm -f *.o debug_q1 optimized_q1 debug_q2 optimized_q2 debug_q3 optimized_q3
