#include <iostream>
#include "csv.h"

#include <ctime>
#include <fstream>
#include <iomanip>
#include <stdexcept>

using namespace std;

void registraResultado(const string& instancia, int vertices, int arestas,const string& algoritmo, const string& alfa, int iteracoes, int bloco, unsigned seed, double tempoMs, int melhorSolucao, double mediaFolhas, double melhorAlfa) {
    const string caminho = "resultados/resultados.csv";
    time_t agora = time(0);
    tm* horarioLocal = localtime(&agora);
    char dataHora[20];

    if (horarioLocal == 0 || strftime(dataHora, sizeof(dataHora), "%Y-%m-%d %H:%M:%S", horarioLocal) == 0) {
        throw runtime_error("Erro ao obter data e hora.");
    }

    ifstream existente(caminho.c_str());
    bool escreverCabecalho = !existente || existente.peek() == ifstream::traits_type::eof();

    ofstream arquivo(caminho.c_str(), ios::app);
    if (!arquivo) {
        throw runtime_error("Erro ao abrir resultados/resultados.csv.");
    }

    // escreve o cabeçalho apenas quando o arquivo está vazio
    if (escreverCabecalho) {
        arquivo << "data_hora,instancia,vertices,arestas,algoritmo,alfa,"
        "iteracoes,bloco,semente,tempo_ms,melhor_solucao_folhas,"
        "media_folhas,melhor_alfa\n";
    }

    arquivo << '"' << dataHora << "\",\"" << instancia << "\"," << vertices
            << ',' << arestas << ",\"" << algoritmo << "\",\"" << alfa << "\",";

    if (iteracoes >= 0) arquivo << iteracoes;
    arquivo << ',';

    if (bloco >= 0) arquivo << bloco;
    arquivo << ',' << seed << ',' << fixed << setprecision(3) << tempoMs
            << ',' << melhorSolucao << ',';

    if (mediaFolhas >= 0) arquivo << mediaFolhas;
    arquivo << ',';
    
    if (melhorAlfa >= 0) arquivo << melhorAlfa;
    arquivo << '\n';

    if (!arquivo) {
        throw runtime_error("Erro ao gravar resultados/resultados.csv.");
    }
}