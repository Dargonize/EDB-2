# Análise Empírica de Complexidade de Algoritmos 📊

Repositório destinado ao Trabalho Prático da Unidade I da disciplina de **Estruturas de Dados Básicos II** do Instituto Metrópole Digital (IMD/UFRN).

## 👥 Aluno
* **Daniel de Oliveira**

## 🎯 Objetivo do Projeto
O objetivo deste projeto é implementar, medir e analisar empiricamente o tempo de execução de algoritmos clássicos de busca e ordenação, comparando os resultados obtidos na prática com suas respectivas funções assintóticas teóricas (Notação Big-O).

## 🛠️ Algoritmos Analisados
1. **Busca Sequencial** - $O(n)$
2. **Busca Binária** - $O(\log n)$
3. **Insertion Sort** - $O(n^2)$
4. **Merge Sort** - $O(n \log n)$

> **Metodologia:** Para capturar com precisão o tempo de algoritmos extremamente rápidos (como a Busca Binária), foi implementada uma técnica de *benchmarking* por amplificação (múltiplas execuções em lote forçando o pior caso). O tempo foi medido em nanossegundos utilizando a biblioteca `<chrono>` do C++.

---

## 📈 Resultados Obtidos

Os testes foram executados com tamanhos de entrada ($n$) variando de 500 a 256.000 elementos. Abaixo estão os gráficos gerados via script Python que sobrepõem o tempo de execução empírico com a curva matemática teórica projetada.

### Comparativo Geral
O gráfico abaixo evidencia a brutal diferença de escalabilidade entre as classes de complexidade. Fica nítido como o crescimento quadrático do Insertion Sort ($O(n^2)$) esmaga as demais curvas contra o eixo X.
![Gráfico Comparativo](grafico_comparativo.png)

*(Temos também uma versão em escala logarítmica no repositório para melhor visualização das distâncias).*

### Análises Individuais

<details>
<summary><b>🔍 Clique aqui para ver os gráficos da Busca Sequencial e Binária</b></summary>

**Busca Sequencial ($O(n)$):** Crescimento estritamente linear.
![Busca Sequencial](grafico_busca_sequencial.png)

**Busca Binária ($O(\log n)$):** Achatamento da curva, comprovando altíssima eficiência.
![Busca Binária](grafico_busca_binaria.png)

</details>

<details>
<summary><b>📉 Clique aqui para ver os gráficos do Insertion Sort e Merge Sort</b></summary>

**Insertion Sort ($O(n^2)$):** Crescimento em formato parabólico, com alto custo de tempo para entradas maiores.
![Insertion Sort](grafico_insertion_sort.png)

**Merge Sort ($O(n \log n)$):** Crescimento suave e altamente escalável devido à técnica de divisão e conquista.
![Merge Sort](grafico_merge_sort.png)

</details>

---

## 🚀 Como Compilar e Executar localmente

### Pré-requisitos
* Compilador C++ (GCC/G++ recomendado)
* Python 3.x com as bibliotecas: `pandas`, `matplotlib`, `numpy`

### 1. Gerar os Dados (C++)
Compile o código-fonte otimizado:
```bash
g++ main.cpp -o analise -O3