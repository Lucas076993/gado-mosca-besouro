# Variáveis de configuração:
CXX = g++                        
CFLAGS = -Iheader
LDFLAGS  = 

# Diretórios e nomes dos arquivos:
SRC_DIR = ./src                        
OBJ_DIR = ./build                      
TARGET= main.x                           

# Coleta todos os arquivos .cpp dentro do diretório SRC_DIR.
SRC = $(wildcard $(SRC_DIR))/*.cpp

# Converte os nomes dos arquivos fonte para os nomes dos arquivos objeto correspondentes no OBJ_DIR.
OBJ = $(patsubst $(SRC_DIR)/%.cpp, $(OBJ_DIR)/%.o, $(SRC))

# Alvo padrão: compila o executável.
all: $(TARGET)

# Garante que o diretório de objetos exista e compila os objetos.
$(OBJ)/%.o: $(SRC)/%.cpp | $(OBJ_DIR)
	@echo "Compilando..."
	$(CXX) -c -o $@ $<

# Regra para criar o diretório de objetos, se necessário.
$(OBJ_DIR):
	@mkdir -p $(OBJ_DIR)

# Regra para gerar o executável a partir dos arquivos objeto.
$(TARGET): $(OBJ)
	@echo "Linkando arquivos objeto para criar o executável..."
	$(CXX) $(LDFLAGS) $(CFLAGS) -o $@ $^

# Regra para limpar os arquivos gerados (objetos e executável).
clean:
	@echo "Removendo arquivos objeto e executável..."
	@rm -rf $(OBJ_DIR) $(TARGET)
	@echo "Removendo csv's..."
	@rm *.csv

# Declara os alvos que não correspondem a arquivos reais.
.PHONY: all clean