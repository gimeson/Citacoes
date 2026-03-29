#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <algorithm>

using namespace std;

// Converte string para maiúsculas
string maiusculo(string texto) {
    transform(texto.begin(), texto.end(), texto.begin(), ::toupper);
    return texto;
}

// Formatar nome para citação bibliográfica
string formatarCitacao(string nomeCompleto) {
    vector<string> partes;
    string palavra;
    stringstream ss(nomeCompleto);

    // Separar nomes
    while (ss >> palavra) {
        partes.push_back(palavra);
    }

    if (partes.empty())
        return "";

    // Último sobrenome
    string sobrenome = maiusculo(partes.back());
    partes.pop_back();

    // Primeiro nome completo
    string resultado = sobrenome + ", ";

    if (!partes.empty()) {
        resultado += partes[0] + " ";
    }

    // Demais nomes viram iniciais
    for (int i = 1; i < partes.size(); i++) {
        resultado += toupper(partes[i][0]);
        resultado += ". ";
    }

    return resultado;
}

int main() {
    ifstream entrada("nomes.txt");
    ofstream saida("citacoes.txt");

    if (!entrada) {
        cout << "Erro ao abrir nomes.txt" << endl;
        return 1;
    }

    string linha;

    while (getline(entrada, linha)) {
        string citacao = formatarCitacao(linha);
        if (!citacao.empty())
            saida << citacao << endl;
    }

    entrada.close();
    saida.close();

    cout << "Arquivo citacoes.txt criado com sucesso!" << endl;

    return 0;
}