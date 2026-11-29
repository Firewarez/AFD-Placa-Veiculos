// Automato finito determinístico (AFD) para validar placas de veículos
// Lib MAP usada para armazenar a função de transição do autômato
// Lib Utility usada para armazenar o par de estado e caractere como chave do map

#include <iostream>
#include <map>
#include <utility>
#include <set>

void RegEx(std::string n) {

	std::string atual = "q0"; // Estado atual - Começa no estado inicial
	std::set<std::string> finais = { "A8", "q7_m" }; // Conjunto de estados finais (A8 = antigo, q7_m = Mercosul)
	std::map<std::pair<std::string, char>, std::string> delta; // Função de transição

	// Define a string placa e le a sua entrada
	std::string placa;
	std::getline(std::cin, placa);
	int contador = 0; // Contador para verificar o tamanho da placa

	// ---- Inicio: 3 letras A-Z (q0 -> q1 -> q2 -> q3) ----
	// q0 = nao li nada | q1 = li 1 letra | q2 = li 2 letras
	// q3 = li as 3 letras (decide o formato: '-' -> antigo, digito -> Mercosul)
	for (char l = 'A'; l <= 'Z'; l++) {
		delta[{"q0", l}] = "q1";
		delta[{"q1", l}] = "q2";
		delta[{"q2", l}] = "q3";
	}

	// ---- Ramo antigo: hifen + 4 digitos (q3 -'-'-> A4 -> A5 -> A6 -> A7 -> A8) ----
	// A4 = li o hifen | A5, A6, A7 = li 1, 2, 3 digitos
	// A8 = li os 4 digitos -> placa antiga completa (final, sem transicoes de saida)
	delta[{"q3", '-'}] = "A4";
	for (char d = '0'; d <= '9'; d++) {
		delta[{"A4", d}] = "A5";
		delta[{"A5", d}] = "A6";
		delta[{"A6", d}] = "A7";
		delta[{"A7", d}] = "A8";
	}

	// ---- Ramo Mercosul (q3 -0-9-> q4 -A-Z-> q5_mercosul -0-9-> q6_mercosul -0-9-> q7_m) ----
	// TODO: falta a transicao q3 -0-9-> q4
	for (char l = 'A'; l <= 'Z'; l++) {
		delta[{"q4", l}] = "q5_mercosul";
		for (char d = '0'; d <= '9'; d++) {
			delta[{"q5_mercosul", d}] = "q6_mercosul";
			delta[{"q6_mercosul", d}] = "q7_m";
		}
	}

	// Percorre a string placa e atualiza o estado atual com base na função de transição
	for (int i = 0; i < placa.size(); i++) {
		char c = placa[i];


		if (delta.count({ atual, c }) == 0) return 0; // se a transição não existir, a placa é inválida
		atual = delta[{ atual, c }]; // Atualiza o estado atual com base na função de transição
		if ((c < 'A' || c > 'Z') && (c < '0' || c > '9') && (c != '-')) return 0; // se o caractere não for uma letra, número ou hífen, a placa é inválida

	}

	// Verifica se o estado atual é final
	finais.count(atual) > 0 ? std::cout << "Placa válida" : std::cout << "Placa inválida";

	std::cout << std::endl;

	return;
}

int main() {

	

	return 0;
}