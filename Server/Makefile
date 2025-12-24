# Nome do executável final
TARGET = mercado
 
# Compilador
CXX = g++
 
# Diretórios
SRC_DIR = src
INC_DIR = include
BUILD_DIR = build
 
CXXFLAGS = -Wall -Wextra -std=c++17 -I$(INC_DIR)
 
LDFLAGS = -lsqlite3
 
# Busca todos os arquivos .cpp dentro de src/
SRCS = $(wildcard $(SRC_DIR)/*.cpp)
 
# Gera os nomes dos .o correspondentes em build/
OBJS = $(SRCS:$(SRC_DIR)/%.cpp=$(BUILD_DIR)/%.o)
 
# Regra padrão
all: directories $(TARGET)
 
directories:
    @mkdir -p $(BUILD_DIR)
 
# Regra para criar o executável
$(TARGET): $(OBJS)
    @echo "Linkando..."
    $(CXX) $(OBJS) -o $(TARGET) $(LDFLAGS)
    @echo "Build completo: $(TARGET)"
 
# Regra para compilar cada .cpp em .o
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp
    @echo "Compilando $<..."
    $(CXX) $(CXXFLAGS) -c $< -o $@
 
# Limpar
clean:
    @echo "Limpando build..."
    rm -rf $(BUILD_DIR)
 
# Rodar
run: all
    @echo "Executando..."
    ./$(TARGET)