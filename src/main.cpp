
#include <iostream>
#include <map>
#include <utility>
#include <set>
#include <string>
#include <vector>

void RegEx(const std::string& placa) {

    // Estado inicial
    std::string atual = "q0";

    // Estados finais do automato
    std::set<std::string> finais = {
        "q8_ant",
        "q7_m"
    };

    // Funcao de transicao
    std::map<std::pair<std::string, char>, std::string> delta;

    // Estado de erro
    const std::string estadoErro = "qErro";

    // Armazena o caminho percorrido
    std::vector<std::string> caminho;
    caminho.push_back(atual);

    // Tres letras iniciais
    for (char l = 'A'; l <= 'Z'; l++) {
        delta[{"q0", l}] = "q1";
        delta[{"q1", l}] = "q2";
        delta[{"q2", l}] = "q3";
    }

    // Formato antigo: ABC-1234
    delta[{"q3", '-'}] = "q4_ant";

    for (char d = '0'; d <= '9'; d++) {
        delta[{"q4_ant", d}] = "q5_ant";
        delta[{"q5_ant", d}] = "q6_ant";
        delta[{"q6_ant", d}] = "q7_ant";
        delta[{"q7_ant", d}] = "q8_ant";
    }

    // Formato Mercosul: ABC1D23
    for (char d = '0'; d <= '9'; d++) {
        delta[{"q3", d}] = "q4";
    }

    for (char l = 'A'; l <= 'Z'; l++) {
        delta[{"q4", l}] = "q5_mercosul";
    }

    for (char d = '0'; d <= '9'; d++) {
        delta[{"q5_mercosul", d}] = "q6_mercosul";
        delta[{"q6_mercosul", d}] = "q7_m";
    }

    // Percorre a placa
    for (char c : placa) {

        // Se ja estiver no estado de erro, permanece nele
        if (atual == estadoErro) {
            caminho.push_back(estadoErro);
            continue;
        }

        // Verifica se existe uma transicao
        auto transicao = delta.find({atual, c});

        if (transicao == delta.end()) {
            atual = estadoErro;
        } else {
            atual = transicao->second;
        }

        // Registra o estado percorrido
        caminho.push_back(atual);
    }

    // Verifica se a placa foi aceita
    bool aceita = finais.count(atual) > 0;

    // Exibe o resultado
    if (aceita) {
        std::cout << "Placa aceita" << std::endl;

        if (atual == "q8_ant") {
            std::cout << "Formato: antigo" << std::endl;
        } else {
            std::cout << "Formato: Mercosul" << std::endl;
        }

    } else {
        std::cout << "Placa rejeitada" << std::endl;
        std::cout << "Formato: nao identificado" << std::endl;
    }

    // Exibe o caminho percorrido
    std::cout << "Caminho: ";

    for (size_t i = 0; i < caminho.size(); i++) {
        std::cout << caminho[i];

        if (i < caminho.size() - 1) {
            std::cout << " -> ";
        }
    }

    std::cout << std::endl;
    std::cout << "-----------------------------" << std::endl;
}

int main() {

    std::string placa;

    std::cout << "Digite as placas (uma por linha)." << std::endl;
    std::cout << "Pressione Ctrl+Z e Enter para encerrar." << std::endl;
    std::cout << "-----------------------------" << std::endl;

    while (std::getline(std::cin, placa)) {
        RegEx(placa);
    }

    return 0;
}
