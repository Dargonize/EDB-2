import pandas as pd
import matplotlib.pyplot as plt
import numpy as np

# 1. Ler o arquivo CSV gerado pelo C++
try:
    df = pd.read_csv('resultados.csv')
except FileNotFoundError:
    print("Erro: O arquivo 'resultados.csv' não foi encontrado. Rode o programa em C++ primeiro.")
    exit()

# Obter a lista de algoritmos únicos presentes no arquivo
algoritmos = df['algoritmo'].unique()

# Função para calcular o crescimento teórico de cada algoritmo
def calc_teorico(n_vals, t_vals, tipo):
    n_last = n_vals[-1]
    t_last = t_vals[-1]
    
    if tipo == 'Busca_Sequencial':
        # O(n)
        c = t_last / n_last
        return c * n_vals, "O(n)"
    elif tipo == 'Busca_Binaria':
        # O(log n)
        c = t_last / np.log2(n_last)
        return c * np.log2(n_vals), "O(log n)"
    elif tipo == 'Insertion_Sort':
        # O(n²)
        c = t_last / (n_last**2)
        return c * (n_vals**2), "O(n²)"
    elif tipo == 'Merge_Sort':
        # O(n log n)
        c = t_last / (n_last * np.log2(n_last))
        return c * n_vals * np.log2(n_vals), "O(n log n)"
        
    return t_vals, "Desconhecido"

print("Iniciando a geração de todos os gráficos...\n")

# Estilos definidos para manter os gráficos consistentes
config_estilos = {
    'Busca_Sequencial': {'cor': '#1f77b4', 'marker': 's', 'nome': 'Busca Sequencial'}, # Azul
    'Busca_Binaria':    {'cor': '#2ca02c', 'marker': '^', 'nome': 'Busca Binária'},    # Verde
    'Insertion_Sort':   {'cor': '#d62728', 'marker': 'o', 'nome': 'Insertion Sort'},   # Vermelho
    'Merge_Sort':       {'cor': '#9467bd', 'marker': 'D', 'nome': 'Merge Sort'}        # Roxo
}

# ==========================================
# PARTE 1: GERAR OS GRÁFICOS INDIVIDUAIS
# ==========================================
for alg in algoritmos:
    df_alg = df[df['algoritmo'] == alg]
    n_vals = df_alg['n'].values
    t_vals = df_alg['tempo_us'].values
    
    # Calcular curva teórica projetada
    t_teorico, label_teorico = calc_teorico(n_vals, t_vals, alg)
    
    cor = config_estilos.get(alg, {'cor': '#000'})['cor']
    nome_alg = config_estilos.get(alg, {'nome': alg})['nome']
    
    plt.figure(figsize=(10, 6))
    
    # Plot da linha empírica e teórica
    plt.plot(n_vals, t_vals, marker='o', linewidth=2, color=cor, label=f'Empírico ({nome_alg})')
    plt.plot(n_vals, t_teorico, linestyle='--', linewidth=2, color='gray', alpha=0.8, label=f'Teórico {label_teorico}')
    
    plt.title(f'Análise de Complexidade: {nome_alg}', fontsize=14, pad=15)
    plt.xlabel('Tamanho da Entrada (n)', fontsize=12)
    plt.ylabel('Tempo de Execução (Microssegundos)', fontsize=12)
    plt.legend(loc="upper left", fontsize=11)
    plt.grid(True, linestyle=':', alpha=0.7)
    
    nome_arquivo = f'grafico_{alg.lower()}.png'
    plt.savefig(nome_arquivo, dpi=300, bbox_inches='tight')
    plt.close() # Fecha a figura para liberar memória
    print(f" -> Gráfico individual salvo: {nome_arquivo}")


# ==========================================
# PARTE 2: GERAR OS GRÁFICOS COMPARATIVOS
# ==========================================
plt.figure(figsize=(12, 7))

for alg in algoritmos:
    df_alg = df[df['algoritmo'] == alg]
    n_vals = df_alg['n'].values
    t_vals = df_alg['tempo_us'].values
    
    estilo = config_estilos.get(alg, {'cor': '#000', 'marker': 'o', 'nome': alg})
    
    # Plota apenas a linha empírica de cada algoritmo
    plt.plot(n_vals, t_vals, marker=estilo['marker'], color=estilo['cor'], 
             linewidth=2, markersize=6, label=estilo['nome'])

plt.title('Comparação Empírica de Todos os Algoritmos', fontsize=14, pad=15)
plt.xlabel('Tamanho da Entrada (n)', fontsize=12)
plt.ylabel('Tempo de Execução (Microssegundos)', fontsize=12)
plt.legend(loc="upper left", fontsize=11)
plt.grid(True, linestyle=':', alpha=0.7)

nome_arquivo_comp = 'grafico_comparativo.png'
plt.savefig(nome_arquivo_comp, dpi=300, bbox_inches='tight')
print(f" -> Gráfico comparativo salvo: {nome_arquivo_comp}")

# BÔNUS: Comparativo em Escala Logarítmica (Ótimo para o relatório!)
plt.yscale('log')
plt.ylabel('Tempo de Execução (us) - Escala Logarítmica', fontsize=12)
plt.title('Comparação Empírica (Escala Logarítmica no Eixo Y)', fontsize=14, pad=15)
plt.savefig('grafico_comparativo_log.png', dpi=300, bbox_inches='tight')
plt.close()
print(f" -> Gráfico comparativo (Escala Log) salvo: grafico_comparativo_log.png")

print("\n>>> Todos os 6 gráficos foram gerados com sucesso! <<<")