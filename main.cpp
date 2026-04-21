/**
 * ============================================================
 *  Análise Empírica de Complexidade de Algoritmos
 *  Estruturas de Dados Básicos II – Trabalho Unidade I
 * ============================================================
 *
 *  Algoritmos analisados:
 *    1. Busca Sequencial  – O(n)
 *    2. Busca Binária     – O(log n)
 *    3. Insertion Sort    – O(n²)
 *    4. Merge Sort        – O(n log n)
 *
 *  Estratégia de medição por algoritmo
 *  ─────────────────────────────────────────────────────────
 *  Busca Sequencial:
 *    - Alvo fixado fora do vetor → pior caso real O(n):
 *      o loop percorre todos os n elementos sem encontrar.
 *    - REPETICOES_BUSCA execuções acumuladas em um único bloco
 *      cronometrado; divide-se pelo total para obter µs/chamada
 *      com boa resolução mesmo para n pequeno.
 *
 *  Busca Binária:
 *    - Alvo fora do vetor → pior caso (log n comparações até
 *      esgotar o espaço de busca).
 *    - REPETICOES_BUSCA_BIN = 100 000 porque cada chamada leva
 *      ~10–50 ns; acumular garante tempo total mensurável.
 *
 *  Insertion Sort:
 *    - Vetor em ordem DECRESCENTE → pior caso O(n²): máximo
 *      de comparações e deslocamentos a cada inserção.
 *    - Cada repetição recria o vetor decrescente do zero.
 *
 *  Merge Sort:
 *    - Vetor aleatório → caso médio ≈ θ(n log n).
 *    - Cada repetição usa semente diferente para independência.
 *
 *  Compilação:
 *    g++ -O0 -std=c++17 -o analise main.cpp
 *
 *  Execução:
 *    ./analise          →  gera resultados.csv
 * ============================================================
 */

#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <numeric>
#include <chrono>
#include <random>
#include <cmath>
#include <iomanip>
#include <functional>
#include <string>

// ============================================================
//  Tipos auxiliares
// ============================================================
using VecInt = std::vector<int>;
using Clock  = std::chrono::high_resolution_clock;
using Nanos  = std::chrono::nanoseconds;   // resolução de nanosegundos

// ============================================================
//  Constantes de repetição
//  Ajuste se sua máquina for mais lenta ou mais rápida.
// ============================================================
static const int REPETICOES_BUSCA     =  10'000;  // busca sequencial
static const int REPETICOES_BUSCA_BIN = 100'000;  // busca binária (muito rápida)
static const int REPETICOES_SORT      =       7;  // sorts (mais pesados)

// ============================================================
//  1. BUSCA SEQUENCIAL – O(n)
//     Percorre o vetor elemento a elemento procurando o alvo.
//     Retorna o índice encontrado ou -1 se não houver.
// ============================================================
int buscaSequencial(const VecInt& v, int alvo) {
    for (int i = 0; i < static_cast<int>(v.size()); ++i) {
        if (v[i] == alvo) return i;
    }
    return -1;
}

// ============================================================
//  2. BUSCA BINÁRIA – O(log n)
//     Requer vetor ordenado; divide o espaço de busca ao meio
//     a cada iteração.  Retorna o índice ou -1.
// ============================================================
int buscaBinaria(const VecInt& v, int alvo) {
    int esq = 0, dir = static_cast<int>(v.size()) - 1;
    while (esq <= dir) {
        int mid = esq + (dir - esq) / 2;
        if      (v[mid] == alvo) return mid;
        else if (v[mid] <  alvo) esq = mid + 1;
        else                     dir = mid - 1;
    }
    return -1;
}

// ============================================================
//  3. INSERTION SORT – O(n²)
//     Insere cada elemento na posição correta dentro do trecho
//     já ordenado à sua esquerda.
// ============================================================
void insertionSort(VecInt& v) {
    int n = static_cast<int>(v.size());
    for (int i = 1; i < n; ++i) {
        int chave = v[i];
        int j     = i - 1;
        while (j >= 0 && v[j] > chave) {
            v[j + 1] = v[j];
            --j;
        }
        v[j + 1] = chave;
    }
}

// ============================================================
//  4. MERGE SORT – O(n log n)
//     Divide recursivamente o vetor ao meio e intercala as
//     metades já ordenadas (paradigma divisão e conquista).
// ============================================================
void merge(VecInt& v, int esq, int mid, int dir) {
    VecInt esquerda(v.begin() + esq,     v.begin() + mid + 1);
    VecInt direita (v.begin() + mid + 1, v.begin() + dir + 1);
    int i = 0, j = 0, k = esq;
    while (i < (int)esquerda.size() && j < (int)direita.size()) {
        if (esquerda[i] <= direita[j]) v[k++] = esquerda[i++];
        else                            v[k++] = direita[j++];
    }
    while (i < (int)esquerda.size()) v[k++] = esquerda[i++];
    while (j < (int)direita.size())  v[k++] = direita[j++];
}

void mergeSort(VecInt& v, int esq, int dir) {
    if (esq >= dir) return;
    int mid = esq + (dir - esq) / 2;
    mergeSort(v, esq, mid);
    mergeSort(v, mid + 1, dir);
    merge(v, esq, mid, dir);
}

// ============================================================
//  Geradores de vetores
// ============================================================

// Vetor com inteiros aleatórios (caso médio)
VecInt gerarAleatorio(int n, unsigned seed = 42) {
    std::mt19937 rng(seed);
    std::uniform_int_distribution<int> dist(1, n * 10);
    VecInt v(n);
    for (auto& x : v) x = dist(rng);
    return v;
}

// Vetor em ordem DECRESCENTE → pior caso para Insertion Sort
VecInt gerarDecrescente(int n) {
    VecInt v(n);
    std::iota(v.begin(), v.end(), 1);  // 1, 2, ..., n
    std::reverse(v.begin(), v.end());  // n, n-1, ..., 1
    return v;
}

// ============================================================
//  Struct de resultado
// ============================================================
struct Medicao {
    int    n;
    double tempo_us;  // microssegundos por chamada (média)
};

// ============================================================
//  COLETA – Busca Sequencial
//
//  Pior caso: alvo = v.back() + 1  (valor ausente no vetor).
//  O laço percorre todos os n elementos antes de retornar -1.
//
//  Acumula REPETICOES_BUSCA chamadas em um único bloco
//  cronometrado e divide pelo número de repetições para
//  obter o tempo médio por chamada em µs.
// ============================================================
std::vector<Medicao> coletarBuscaSequencial(const std::vector<int>& tamanhos) {
    std::vector<Medicao> res;
    for (int n : tamanhos) {
        VecInt v = gerarAleatorio(n);
        std::sort(v.begin(), v.end());

        // Alvo garantidamente fora do vetor → pior caso
        int alvo = v.back() + 1;

        // Aquecimento (descartado — evita cold-start do cache)
        { volatile int s = buscaSequencial(v, alvo); (void)s; }

        // Bloco de medição acumulada
        auto inicio = Clock::now();
        for (int r = 0; r < REPETICOES_BUSCA; ++r) {
            volatile int x = buscaSequencial(v, alvo);
            (void)x;
        }
        auto fim = Clock::now();

        double ns_total = (double)std::chrono::duration_cast<Nanos>(fim - inicio).count();
        res.push_back({n, (ns_total / REPETICOES_BUSCA) / 1000.0});
    }
    return res;
}

// ============================================================
//  COLETA – Busca Binária
//
//  Pior caso: alvo fora do vetor → log₂(n) comparações até
//  os ponteiros esq/dir se cruzarem sem encontrar o elemento.
//
//  REPETICOES_BUSCA_BIN = 100 000 porque cada chamada leva
//  apenas ~10–50 ns; acumular garante tempo mensurável e
//  reduz o erro relativo de medição.
// ============================================================
std::vector<Medicao> coletarBuscaBinaria(const std::vector<int>& tamanhos) {
    std::vector<Medicao> res;
    for (int n : tamanhos) {
        VecInt v = gerarAleatorio(n);
        std::sort(v.begin(), v.end());

        // Alvo fora do vetor → pior caso
        int alvo = v.back() + 1;

        // Aquecimento
        { volatile int s = buscaBinaria(v, alvo); (void)s; }

        // Bloco de medição acumulada
        auto inicio = Clock::now();
        for (int r = 0; r < REPETICOES_BUSCA_BIN; ++r) {
            volatile int x = buscaBinaria(v, alvo);
            (void)x;
        }
        auto fim = Clock::now();

        double ns_total = (double)std::chrono::duration_cast<Nanos>(fim - inicio).count();
        res.push_back({n, (ns_total / REPETICOES_BUSCA_BIN) / 1000.0});
    }
    return res;
}

// ============================================================
//  COLETA – Insertion Sort
//
//  Pior caso: vetor em ordem DECRESCENTE.
//  A cada inserção, a chave precisa percorrer toda a parte
//  já ordenada → n*(n-1)/2 comparações e deslocamentos.
//  Cada repetição recria o vetor decrescente do zero.
// ============================================================
std::vector<Medicao> coletarInsertionSort(const std::vector<int>& tamanhos) {
    std::vector<Medicao> res;
    for (int n : tamanhos) {
        double totalNs = 0.0;
        for (int r = 0; r < REPETICOES_SORT; ++r) {
            VecInt v = gerarDecrescente(n);     // pior caso a cada repetição
            auto inicio = Clock::now();
            insertionSort(v);
            auto fim    = Clock::now();
            totalNs += (double)std::chrono::duration_cast<Nanos>(fim - inicio).count();
        }
        res.push_back({n, (totalNs / REPETICOES_SORT) / 1000.0});
    }
    return res;
}

// ============================================================
//  COLETA – Merge Sort
//
//  Caso médio com vetor aleatório (semente varia por repetição
//  para amostrar distribuições independentes).
// ============================================================
std::vector<Medicao> coletarMergeSort(const std::vector<int>& tamanhos) {
    std::vector<Medicao> res;
    for (int n : tamanhos) {
        double totalNs = 0.0;
        for (int r = 0; r < REPETICOES_SORT; ++r) {
            VecInt v = gerarAleatorio(n, 200 + r);
            auto inicio = Clock::now();
            mergeSort(v, 0, (int)v.size() - 1);
            auto fim    = Clock::now();
            totalNs += (double)std::chrono::duration_cast<Nanos>(fim - inicio).count();
        }
        res.push_back({n, (totalNs / REPETICOES_SORT) / 1000.0});
    }
    return res;
}

// ============================================================
//  Exportação CSV
// ============================================================
void exportarCSV(const std::string& nome,
                 const std::vector<Medicao>& dados,
                 std::ofstream& arq) {
    for (const auto& m : dados)
        arq << nome << "," << m.n << ","
            << std::fixed << std::setprecision(6) << m.tempo_us << "\n";
}

// ============================================================
//  Impressão de tabela no terminal
// ============================================================
void imprimirTabela(const std::string& titulo,
                    const std::vector<Medicao>& dados) {
    std::cout << "\n  === " << titulo << " ===\n";
    std::cout << std::setw(12) << "n"
              << std::setw(22) << "Tempo medio (µs)" << "\n";
    std::cout << std::string(36, '-') << "\n";
    for (const auto& m : dados)
        std::cout << std::setw(12) << m.n
                  << std::setw(22) << std::fixed << std::setprecision(6)
                  << m.tempo_us << "\n";
}

// ============================================================
//  MAIN
// ============================================================
int main() {
    // ----------------------------------------------------------
    //  Tamanhos de entrada compartilhados por todos os algoritmos.
    //  Progressão geométrica (~2x a cada passo) → espaço log-linear
    //  nos gráficos, revelando com clareza a classe de complexidade.
    // ----------------------------------------------------------
    const std::vector<int> tamanhos = {
        500, 1000, 2000, 4000, 8000,
        16000, 32000, 64000, 128000, 256000
    };

    // Insertion Sort é O(n²): limita a entradas menores para
    // evitar tempo de execução excessivo.
    const std::vector<int> tamanhosInsert = {
        500, 1000, 2000, 4000, 8000, 16000, 32000
    };

    std::cout << "================================================\n";
    std::cout << "  Analise Empirica de Complexidade             \n";
    std::cout << "  Estruturas de Dados Basicos II               \n";
    std::cout << "================================================\n";
    std::cout << "\n  Reps busca seq  : " << REPETICOES_BUSCA     << "\n";
    std::cout << "  Reps busca bin  : " << REPETICOES_BUSCA_BIN  << "\n";
    std::cout << "  Reps sorts      : " << REPETICOES_SORT        << "\n";

    std::cout << "\n[1/4] Busca Sequencial (pior caso: alvo ausente)...\n";
    auto dadosSeq = coletarBuscaSequencial(tamanhos);

    std::cout << "[2/4] Busca Binaria    (pior caso: alvo ausente)...\n";
    auto dadosBin = coletarBuscaBinaria(tamanhos);

    std::cout << "[3/4] Insertion Sort   (pior caso: vetor decrescente)...\n";
    auto dadosIns = coletarInsertionSort(tamanhosInsert);

    std::cout << "[4/4] Merge Sort       (caso medio: vetor aleatorio)...\n";
    auto dadosMrg = coletarMergeSort(tamanhos);

    // ----------------------------------------------------------
    //  Exibição no terminal
    // ----------------------------------------------------------
    imprimirTabela("Busca Sequencial – O(n)",       dadosSeq);
    imprimirTabela("Busca Binaria    – O(log n)",   dadosBin);
    imprimirTabela("Insertion Sort   – O(n^2)",     dadosIns);
    imprimirTabela("Merge Sort       – O(n log n)", dadosMrg);

    // ----------------------------------------------------------
    //  Exportação CSV
    // ----------------------------------------------------------
    std::ofstream csv("resultados.csv");
    csv << "algoritmo,n,tempo_us\n";
    exportarCSV("Busca_Sequencial", dadosSeq, csv);
    exportarCSV("Busca_Binaria",    dadosBin, csv);
    exportarCSV("Insertion_Sort",   dadosIns, csv);
    exportarCSV("Merge_Sort",       dadosMrg, csv);
    csv.close();

    std::cout << "\n[OK] Dados exportados para: resultados.csv\n";
    std::cout << "================================================\n";
    return 0;
}