CXX = g++
CXXFLAGS = -std=c++17 -O3 -Wall -Wextra -Iinclude

TARGET = FlightNetwork
SRC_DIR = src
INC_DIR = include

# Obtener todos los archivos cpp de la carpeta src
SOURCES = $(wildcard $(SRC_DIR)/*.cpp)
OBJECTS = $(SOURCES:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $@ $^
	@echo "\nConstrucción completada. Ejecute ./$(TARGET) (o $(TARGET).exe en Windows)"

# Compilar objetos
$(SRC_DIR)/%.o: $(SRC_DIR)/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(SRC_DIR)/*.o $(TARGET) $(TARGET).exe

.PHONY: all clean
