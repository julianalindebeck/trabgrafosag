#include "saida.h"

#include <fstream>
#include <stdexcept>

using namespace std;

void salvaGrafos(
    Grafo& grafoUsado,
    Grafo& resultadoGuloso,
    const vector<Grafo*>& resultadosRandomizados,
    const vector<float>& alfasRandomizados,
    Grafo& resultadoReativo,
    const string& caminho
) {

    ofstream arquivo(caminho.c_str());

    if (!arquivo) {
        throw runtime_error("Erro ao criar arquivo de saida.");
    }

    arquivo << "Grafo usado\n";
    grafoUsado.imprimeGrafo(arquivo);

    arquivo << "\nResultado guloso\n";
    resultadoGuloso.imprimeGrafo(arquivo);

    for (size_t i = 0; i < resultadosRandomizados.size(); i++) {

        arquivo << "\nResultado guloso randomizado - alfa "
                << alfasRandomizados[i] << "\n";

        resultadosRandomizados[i]->imprimeGrafo(arquivo);
    }

    arquivo << "\nResultado guloso reativo\n";
    resultadoReativo.imprimeGrafo(arquivo);

    if (!arquivo) {
        throw runtime_error("Erro ao gravar arquivo de saida.");
    }
}