import matplotlib.pyplot as plt
import numpy as np

# Tamanhos dos vetores
tamanhos = ['100', '300', '500', '1000', '10000']

# Tamanhos dos vetores: 100, 300, 500, 1000, 10000

# Tempos simulados (em ms)
tempos_bubble = [0.001, 0.018, 0.055, 2.145, 215.320]
tempos_merge = [0.002, 0.008, 0.015, 0.038, 0.425]
tempos_quick = [0.001, 0.005, 0.010, 0.022, 0.245]


x = np.arange(len(tamanhos))
width = 0.25

fig, ax = plt.subplots(figsize=(10, 6))
rects1 = ax.bar(x - width, tempos_bubble, width, label='Bubble Sort', color='red')
rects2 = ax.bar(x, tempos_merge, width, label='Merge Sort', color='blue')
rects3 = ax.bar(x + width, tempos_quick, width, label='Quick Sort', color='green')

ax.set_ylabel('Tempo de Execução (ms)')
ax.set_title('Comparação de Tempo de Execução por Algoritmo e Tamanho de Vetor')
ax.set_xticks(x)
ax.set_xticklabels(tamanhos)
ax.legend()

plt.grid(axis='y', linestyle='--', alpha=0.7)
plt.tight_layout()
plt.show()
