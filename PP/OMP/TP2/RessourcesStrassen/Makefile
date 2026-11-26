CXX      = g++
CXXFLAGS = -O3 -march=native -mavx2 -mfma -fopenmp -DNDEBUG -flto
SRC_DIR  = .
SRCS     = $(SRC_DIR)/main.cpp $(SRC_DIR)/ProduitMatrices.cpp
OBJS     = $(SRCS:.cpp=.o)
TARGET   = strassen
ARGS    ?=

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

$(SRC_DIR)/%.o: $(SRC_DIR)/%.cpp $(SRC_DIR)/ProduitMatrices.hpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET) $(ARGS)

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all run clean