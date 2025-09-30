#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <stack>
#include <limits>

using namespace std;

enum Cor { BRANCO, CINZA, PRETO };

struct pontosParada {
    int id;
    Cor cor;
    int tempoDescoberta;
    int tempoTermino;
    int pai;
    int distancia;
};

int tempo;
int passos;          
stack<int> pilha;    
int visitados;       // conta quantos nós foram visitados
int maxMemoria;      // uso máximo de memória (fila/pilha)

// BFS -------------------------------------------------
void BFS(vector<pontosParada>& paradas, vector<int>* listaAdj, int n, int inicio, int fim){
    for (int u = 0; u < n; u++) {
        paradas[u].cor = BRANCO;
        paradas[u].pai = -1;
        paradas[u].distancia = numeric_limits<int>::max();
    }
    paradas[inicio].cor = CINZA;
    paradas[inicio].pai = -1;
    paradas[inicio].distancia = 0;

    queue<int> fila;
    fila.push(inicio);

    visitados = 0;
    maxMemoria = 1;

    while (!fila.empty()) {
        int u = fila.front();
        fila.pop();
        visitados++;

        for (int v : listaAdj[u]) {
            if (paradas[v].cor == BRANCO) {
                paradas[v].cor = CINZA;
                paradas[v].distancia = paradas[u].distancia + 1;
                paradas[v].pai = u;
                fila.push(v);
                maxMemoria = max(maxMemoria, (int)fila.size());
            }
        }
        paradas[u].cor = PRETO;
    }

    vector<int> caminho;
    int atual = fim;
    while (atual != -1) {
        caminho.push_back(atual);
        atual = paradas[atual].pai;
    }
    reverse(caminho.begin(), caminho.end());

    cout << "Caminho encontrado (BFS): ";
    for (int v : caminho){
        cout << v + 1 << " ";
    } 
    cout << endl;

    cout << "Numero de passos (BFS): " << caminho.size() - 1 << endl;
    cout << "Nos visitados (BFS): " << visitados << endl;
    cout << "Uso maximo da fila (BFS): " << maxMemoria << endl;
}

// DFS -------------------------------------------------
bool DFS_VISIT(vector<pontosParada>& paradas, vector<int>* listaAdj, int u, int fim) {
    pilha.push(u);
    maxMemoria = max(maxMemoria, (int)pilha.size());
    visitados++;

    if (u == fim) return true; 

    paradas[u].cor = CINZA;
    tempo++;
    paradas[u].tempoDescoberta = tempo;

    for (int v : listaAdj[u]) {
        if (paradas[v].cor == BRANCO) {
            paradas[v].pai = u;
            passos++; // ida u -> v
            if (DFS_VISIT(paradas, listaAdj, v, fim)) return true;
            passos++; // volta v -> u
        }
    }

    paradas[u].cor = PRETO;
    tempo++;
    paradas[u].tempoTermino = tempo;

    pilha.pop(); 
    return false;
}

bool DFS(vector<pontosParada>& paradas, vector<int>* listaAdj, int n, int inicio, int fim) {
    for (int u = 0; u < n; u++) {
        paradas[u].cor = BRANCO;
        paradas[u].pai = -1;
    }
    tempo = 0;
    passos = 0;
    visitados = 0;
    maxMemoria = 0;

    pilha = stack<int>();

    return DFS_VISIT(paradas, listaAdj, inicio, fim);
}

// MAIN ------------------------------------------------
int main() {
    int vertice, arestas;
    int inicio, fim, busca;

    cout << "Escreva o numero de pontos de parada do seu labirinto: " << endl;
    cin >> vertice;
    cout << "Escreva o numero de caminhos possiveis entre os pontos de parada: " << endl;
    cin >> arestas;

    vector<int>* listaAdj = new vector<int>[vertice];
    vector<pontosParada> paradas(vertice);

    cout << "Escreva o pontos de parada que cada caminho liga em sequencia, exemplo: 1 2" << endl;
    for (int i = 0; i < arestas; i++) {
        int x, y;
        cin >> x >> y;

        listaAdj[x - 1].push_back(y - 1);
        listaAdj[y - 1].push_back(x - 1);
    }

    cout << "Escreva qual ponto de parada voce esta: " << endl;
    cin >> inicio;
    cout << "Escreva qual ponto de parada eh a saida do labirinto: " << endl;
    cin >> fim;
    cout << endl;

    cout << "Qual busca voce quer fazer? 1-em profundidade / 2-em largura" << endl;
    cin >> busca;
    cout << endl;

    if (busca == 1) {
        DFS(paradas, listaAdj, vertice, inicio - 1, fim - 1); 

        stack<int> ordem; 
        while (!pilha.empty()) {
            ordem.push(pilha.top());
            pilha.pop();
        }
        cout << "Caminho encontrado (DFS): ";
        while (!ordem.empty()) {
            cout << ordem.top() + 1 << " ";
            ordem.pop();
        }
        cout << endl;
        cout << "Numero de passos (DFS): " << passos << endl;
        cout << "Nos visitados (DFS): " << visitados << endl;
        cout << "Uso maximo da pilha (DFS): " << maxMemoria << endl;
    }
    else {
        BFS(paradas, listaAdj, vertice, inicio - 1, fim - 1);
    }

    delete[] listaAdj;
    return 0;
}
