#include "verificador.h"

#include <queue>

using namespace std;

ResultadoVerificacao verificaSolucao(Grafo* grafo, Grafo* solucao, int valorObjetivoReportado) {
    ResultadoVerificacao resultado = {false, false, 0};

    if(grafo == 0 || solucao == 0 || grafo->getN() != solucao->getN() ||  grafo->getN() <= 0) {
        return resultado;
    }

    const int n = grafo->getN();
    const auto& matriz = solucao->getMatriz();
    int numeroArestas = 0;
    vector<int> graus(n, 0);
    bool viavel = true;

    // confere as arestas e calcula os graus da solução
    for(int i = 0; i < n; i++) {
        if(matriz[i][i] != 0) {
            viavel = false;
        }

        for(int j = i + 1; j < n; j++) {
            if (matriz[i][j] == 1) {
                numeroArestas++;
                graus[i]++;
                graus[j]++;
                if (!grafo->verificaAresta(i + 1, j + 1)) {
                    viavel = false;
                }
            }
        }
    }

    if (numeroArestas != n - 1) {
        viavel = false;
    }

    // busca em largura para verificar se a solução é conexa
    queue<int> fila;
    vector<bool> visitado(n, false);

    fila.push(0);
    visitado[0] = true;

    int verticesVisitados = 0;

    while(!fila.empty()){
        const int atual = fila.front();
        fila.pop();
        ++verticesVisitados;

        for(int vizinho = 0; vizinho < n; ++vizinho) {
            if(!visitado[vizinho] &&
                (matriz[atual][vizinho] == 1 ||
                 matriz[vizinho][atual] == 1)) {
                visitado[vizinho] = true;
                fila.push(vizinho);
            }
        }
    }

    if (verticesVisitados != n) {
        viavel = false;
    }

    // objetivo = quantidade de vértices de grau 1 (folhas)
    resultado.valorObjetivo = 0;
    for(int grau : graus) {
        if(grau == 1) {
            resultado.valorObjetivo++;
        }
    }

    resultado.viavel = viavel;
    resultado.verificaObjetivo = resultado.valorObjetivo == valorObjetivoReportado;
    return resultado;
}