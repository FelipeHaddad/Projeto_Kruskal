/**
 * Felipe Bertacco Haddad - RA: 10437372
 * Ana Julia Yaguti Matilha - RA: 10436655
 * João Pedro Sinzato Bocchini - RA: 10440034
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Definicao do numero maximo de vertices e arestas para o grafo da Figura 1
#define MAX_VERTICES 11 // Vertices A a K
#define MAX_EDGES 23    // O grafo possui 23 arestas

// Estrutura para representar uma aresta
typedef struct Edge {
    char src, dest; // Vertices de origem e destino (char para A, B, C, ...)
    int weight;     // Peso da aresta
} Edge;

// Estrutura para o grafo
typedef struct Graph {
    int V;              // Numero de vertices
    int E;              // Numero de arestas
    struct Edge* edges; // Array de todas as arestas
} Graph;

// Estrutura Union-Find (Disjoint Set) para deteccao de ciclos
// parent[i] armazena o pai do elemento i
int parent[MAX_VERTICES];
// rank[i] armazena a altura (rank) da arvore de i
int rank[MAX_VERTICES];

/**
 * Converte um rotulo de vertice (caractere 'A' a 'K') para um indice (0 a 10).
 * "label" O rotulo do vertice.
 * Retorna o indice correspondente.
 */
int label_to_index(char label) {
    // Assume que os rotulos sao A, B, C, ... em ordem alfabetica.
    return label - 'A';
}

/**
 * Converte um indice (0 a 10) para um rotulo de vertice (caractere 'A' a 'K').
 * "index" O indice do vertice.
 * Retorna o rotulo correspondente.
 */
char index_to_label(int index) {
    return (char)('A' + index);
}

/**
 * Inicializa a estrutura Union-Find.
 * Cada elemento e o pai de si mesmo e tem rank 0.
 * "V" Numero de vertices.
 */
void make_set(int V) {
    int i;
    for (i = 0; i < V; i++) {
        parent[i] = i;
        rank[i] = 0;
    }
}

/**
 * Encontra o representante (raiz) do conjunto ao qual o elemento 'i' pertence.
 * Implementa compressao de caminho.
 * "i" O indice do elemento.
 * Retorna o indice do representante do conjunto.
 */
int find_set(int i) {
    // Se i e a raiz
    if (parent[i] == i)
        return i;
    // Compressao de caminho: Atribui a raiz diretamente como pai
    parent[i] = find_set(parent[i]);
    return parent[i];
}

/**
 * Função: une os conjuntos que contem 'x' e 'y'.
 * Implementa uniao por rank
 * "x" O indice de um elemento.
 * "y" O indice de outro elemento.
 */
void union_sets(int x, int y) {
    int rootX = find_set(x);
    int rootY = find_set(y);

    if (rootX != rootY) {
        // Uniao por rank: A arvore de menor rank se torna subarvore da de maior rank
        if (rank[rootX] < rank[rootY]) {
            parent[rootX] = rootY;
        } else if (rank[rootX] > rank[rootY]) {
            parent[rootY] = rootX;
        } else {
            // Se os ranks sao iguais, escolha um para ser o pai e incremente seu rank
            parent[rootY] = rootX;
            rank[rootX]++;
        }
    }
}

/**
 * Funcao de comparacao para qsort. Ordena arestas por peso (crescente).
 * "a" Ponteiro para a primeira aresta.
 * "b" Ponteiro para a segunda aresta.
 * Retorna um valor negativo se a.weight < b.weight, 0 se iguais, positivo se a.weight > b.weight.
 */
int compareEdges(const void* a, const void* b) {
    return ((Edge*)a)->weight - ((Edge*)b)->weight;
}

 // Implementa o Algoritmo de Kruskal para encontrar a AGM.
void kruskal_mst(Graph* graph) {
    // 1. Inicializa o Union-Find
    make_set(graph->V);

    // 2. Ordena todas as arestas em ordem nao decrescente de peso
    qsort(graph->edges, graph->E, sizeof(Edge), compareEdges);

    // Array para armazenar a AGM
    Edge mst[graph->V - 1]; // Uma AGM de V vertices tem V-1 arestas
    int mst_edge_count = 0;
    int total_weight = 0;

    printf("\n--- Algoritmo de Kruskal ---\n");
    printf("Arestas da Arvore Geradora de Custo Minimo (AGM):\n");

    // 3. Itera sobre todas as arestas ordenadas
    int i;
    for (i = 0; i < graph->E && mst_edge_count < graph->V - 1; i++) {
        Edge next_edge = graph->edges[i];

        // Converte rotulos de vertices para indices
        int u_index = label_to_index(next_edge.src);
        int v_index = label_to_index(next_edge.dest);

        // Verifica se a aresta (u, v) forma um ciclo (os vertices u e v nao estao no mesmo conjunto)
        if (find_set(u_index) != find_set(v_index)) {
            // A aresta nao forma ciclo; adiciona-a a AGM
            mst[mst_edge_count++] = next_edge;
            total_weight += next_edge.weight;

            // Une os conjuntos de u e v
            union_sets(u_index, v_index);

            printf("  (%c, %c) - Peso: %d\n", next_edge.src, next_edge.dest, next_edge.weight);
        }
    }

    // 4. Exibe o custo total
    printf("\nCusto Total da AGM: %d\n", total_weight);
}

int main() {
    FILE *file;
    // Abre o arquivo de entrada
    file = fopen("in.txt", "r");
    if (file == NULL) {
        perror("Erro ao abrir o arquivo in.txt");
        return 1;
    }

    // Inicializa a estrutura do grafo
    Graph* graph = (Graph*) malloc(sizeof(Graph));
    graph->V = MAX_VERTICES;
    graph->E = 0;
    graph->edges = (Edge*) malloc(MAX_EDGES * sizeof(Edge));

    // Leitura das arestas do arquivo in.txt
    printf("Lendo dados do arquivo in.txt...\n");
    char u, v;
    int w;
    while (fscanf(file, " %c %c %d", &u, &v, &w) == 3) {
        if (graph->E >= MAX_EDGES) {
             break;
        }
        graph->edges[graph->E].src = u;
        graph->edges[graph->E].dest = v;
        graph->edges[graph->E].weight = w;
        graph->E++;
    }

    fclose(file);
    printf("Leitura concluida. Vertices: %d, Arestas lidas: %d\n", graph->V, graph->E);

    // Executa o Algoritmo de Kruskal
    kruskal_mst(graph);

    // Libera a memoria
    free(graph->edges);
    free(graph);

    return 0;
}
