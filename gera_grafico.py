import matplotlib.pyplot as plt
import numpy as np

# Lendo os dados do arquivo
n = []
tempo = []
with open('T.txt', 'r') as file:
    for line in file:
        parts = line.strip().split(',')
        n.append(float(parts[0]))
        tempo.append(float(parts[1]))

# Convertendo para arrays do numpy
n = np.array(n)
tempo = np.array(tempo)

# Criando pontos para a função identidade (y = x)
x = np.logspace(0, 5, 100)  # De 10^0 até 10^5

# Configurações do gráfico
plt.figure(figsize=(10, 6))
plt.grid(True, which="both", linestyle='--', alpha=0.6)

# Plotando os dados experimentais
plt.plot(n, tempo, 'o-', label='Dados Experimentais', markersize=8, linewidth=2)

# Plotando a função identidade
plt.plot(x, x, 'r--', label='Identidade (y = x)', linewidth=2)

# Configurações de escala e rótulos
plt.xscale('log')
plt.yscale('log')
plt.xlabel('log(Tempo de simulação)', fontsize=12)
plt.ylabel('log(Tempo de execução)', fontsize=12)
plt.title('Escalamento sobre o tempo de simulação', fontsize=14)
plt.legend(fontsize=12)

# Mostrando o gráfico
plt.tight_layout()
plt.savefig("plots/tempo.png")