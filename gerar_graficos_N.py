import matplotlib.pyplot as plt
import numpy as np

# Lendo os dados do arquivo
dimensoes = []
tempo = []
with open('N.txt', 'r') as file:
    for line in file:
        parts = line.strip().split(',')
        # Extrai as dimensões e calcula o tamanho total
        dim_str = parts[0].split('x')
        n = int(dim_str[0]) * int(dim_str[1])
        dimensoes.append(n)
        tempo.append(float(parts[1]))

# Convertendo para arrays do numpy
dimensoes = np.array(dimensoes)
tempo = np.array(tempo)

# Criando pontos para as funções de referência
x = np.logspace(2, 5, 100)  # De 10^2 até 10^5
x_vals = dimensoes  # Valores para eixo x

# Configurações do gráfico
plt.figure(figsize=(10, 6))
plt.grid(True, which="both", linestyle='--', alpha=0.6)

# Plotando os dados experimentais
plt.plot(dimensoes, tempo, 's-', label='Dados Experimentais', markersize=8, linewidth=2, color='green')

# Plotando a função identidade (y = x)
plt.plot(x, x, 'r--', label='Identidade (y = x)', linewidth=2)

# Configurações de escala e rótulos
plt.xscale('log')
plt.yscale('log')
plt.xlabel('Tamanho da Matriz log(elementos)', fontsize=12)
plt.ylabel('Tempo log(s)', fontsize=12)
plt.title('Tempo de Execução vs Tamanho da Matriz', fontsize=14)
plt.legend(fontsize=12)

# Adicionando rótulos com as dimensões originais
for i, (dim, t) in enumerate(zip(dimensoes, tempo)):
    plt.annotate(f'({int(np.sqrt(dim))}x{int(np.sqrt(dim))})', 
                (dim, t), 
                textcoords="offset points", 
                xytext=(0,10), 
                ha='center')

# Mostrando o gráfico
plt.tight_layout()
plt.savefig("plots/malha.png")