import numpy as np
import matplotlib.pyplot as plt
from matplotlib.animation import FuncAnimation
from mpl_toolkits.mplot3d import Axes3D

# Função para ler os dados do arquivo e separar por superfícies
def load_surfaces(file_path):
    with open(file_path, 'r') as file:
        blocks = file.read().split('\n\n')  # Separa por linhas vazias
    
    Z_data = []
    for block in blocks:
        if block.strip() == '':
            continue  # Ignora blocos vazios
        data = np.fromstring(block, sep=',').reshape(-1, 3)
        x = data[:, 0]
        y = data[:, 1]
        z = data[:, 2]
        n = int(np.sqrt(len(z)))  # Assume malha quadrada (ex: 10x10)
        Z = z.reshape(n, n)
        Z_data.append(Z)
    
    return Z_data

# Carrega os dados do arquivo
file_path = 'gado.csv'
Z_data = load_surfaces(file_path)

# Cria a malha fixa (assumindo mesma estrutura para todos os frames)
n = Z_data[0].shape[0]
X, Y = np.meshgrid(np.arange(1, n+1), np.arange(1, n+1))

# Configura a figura 3D
fig = plt.figure(figsize=(10, 7))
ax = fig.add_subplot(111, projection='3d')
ax.set_xlabel('X')
ax.set_ylabel('Y')
ax.set_zlabel('Z')
ax.set_title('Evolução Temporal da Superfície')

# Define os limites dos eixos (ajuste conforme necessário)
z_min = np.min(Z_data) - 0.1
z_max = np.max(Z_data) + 0.1
ax.set_zlim(z_min, z_max)

# Inicializa a superfície (primeiro frame)
surf = ax.plot_surface(X, Y, Z_data[0], cmap='viridis', alpha=0.8)

# Função para atualizar cada quadro
def update(frame):
    ax.clear()
    ax.set_xlabel('X')
    ax.set_ylabel('Y')
    ax.set_zlabel('Z')
    ax.set_title("Simulação t = {}".format(frame + 1))
    surf = ax.plot_surface(X, Y, Z_data[frame], cmap='viridis', alpha=0.8)
    ax.set_zlim(z_min, z_max)  # Mantém os limites fixos
    return surf

# Cria a animação
animation = FuncAnimation(
    fig,
    update,
    frames=len(Z_data),
    interval=200,  # Tempo entre quadros (ms)
    blit=False,
    repeat=True
)

plt.tight_layout()
plt.show()

# Salva a animação (opcional)
animation.save('deslizamento.gif', writer='pillow', fps=15)