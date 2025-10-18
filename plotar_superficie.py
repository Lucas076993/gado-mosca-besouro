import sys
import numpy as np
import matplotlib.pyplot as plt

file_path = sys.argv[1]
save_path = sys.argv[2]
limiar_z = float(sys.argv[3])  # Não utilizado no heatmap, mantido para compatibilidade

# Passo 1: Carregar dados
data = np.loadtxt(file_path, delimiter=',')
x = data[:, 0]
y = data[:, 1]
z = data[:, 2]

# Passo 2: Reformatar para malha
n_x = len(np.unique(x))
n_y = len(np.unique(y))
X = x.reshape(n_y, n_x)
Y = y.reshape(n_y, n_x)
Z = z.reshape(n_y, n_x)

# Passo 3: Plotar heatmap
plt.figure(figsize=(10, 8))

# Criar o heatmap com pcolormesh
heatmap = plt.pcolormesh(X, Y, Z, shading='auto', cmap='plasma')

# Configurações do plot
plt.colorbar(heatmap, label='Valores de Z')
plt.xlabel('Eixo X')
plt.ylabel('Eixo Y')
plt.title('Heatmap dos Dados')

# Salvar a figura
plt.savefig(save_path, dpi=300, bbox_inches='tight')
plt.close()