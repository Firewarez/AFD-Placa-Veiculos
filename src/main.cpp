// Automato finito determinístico (AFD) para validar placas de veículos
// Lib MAP usada para armazenar a função de transição do autômato
// Lib Utility usada para armazenar o par de estado e caractere como chave do map

#include <iostream>
#include <map>
#include <utility>
#include <set>
#include <string>
#include <cctype>

void RegEx() {

	std::string atual = "q0"; // Estado atual - Começa no estado inicial
	std::set<std::string> finais = { "q7_ant", "q8_ant", "q7_m" }; // Conjunto de estados finais
	std::map<std::pair<std::string, char>, std::string> delta; // Função de transição


	std::string placa;
	std::getline(std::cin, placa);
	

	// Montando as regras de transição
	// q0 -> q1 -> q2 -> q3 || Letras
	for (char l = 'A'; l <= 'Z'; l++) {
		delta[{"q0", l}] = "q1";
		delta[{"q1", l}] = "q2";
		delta[{"q2", l}] = "q3";
	}
	// q3 -> q4 || Primeiro número
	for (char d = '0'; d <= '9'; d++) {
		delta[{"q3", d}] = "q4";
	}

	// Antigo com hifen
	delta[{"q4", '-'}] = "q5_ant";
	for (char d = '0'; d <= '9'; d++) {
		delta[{"q4", d}] = "q5_ant";
		delta[{"q5_ant", d}] = "q6_ant";
		delta[{"q6_ant", d}] = "q7_ant";
		delta[{"q7_ant", d}] = "q8_ant";
	}

	// Antigo sem hifen
	for (char d = '0'; d <= '9'; d++) {
		delta[{"q4", d}] = "q5_ant";
	}

	// Mercosul
	for (char l = 'A'; l <= 'Z'; l++) {
		delta[{"q4", l}] = "q5_mercosul";
		
	}

	for (char d = '0'; d <= '9'; d++) {
		delta[{"q5_mercosul", d}] = "q6_mercosul";
		delta[{"q6_mercosul", d}] = "q7_m";
	}

	// Percorre a string placa e atualiza o estado atual com base na função de transição
	for (int i = 0; i < placa.size(); i++) {
		char c = placa[i];


		if (delta.count({ atual, c }) == 0) return; // se a transição não existir, a placa é inválida
		atual = delta[{ atual, c }]; // Atualiza o estado atual com base na função de transição
		if ((c < 'A' || c > 'Z') && (c < '0' || c > '9') && (c != '-')) return; // se o caractere não for uma letra, número ou hífen, a placa é inválida
		if (c != '-' && !std::isupper(c)) return; // se o caractere não for maiúscula, a placa é inválida

	}

	// Verifica se o estado atual é final
	finais.count(atual) > 0 ? std::cout << "Placa válida" : std::cout << "Placa inválida";

	std::cout << std::endl;

	return;
}

int main() {

	RegEx();

	return 0;
}