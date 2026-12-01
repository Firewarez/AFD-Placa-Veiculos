// Automato finito deterministico (AFD) para validar placas de veiculos
// (formato antigo ABC-1234 e formato Mercosul ABC1D23)
//
// Lib MAP     : armazena a funcao de transicao delta
// Lib Utility : par (estado, caractere) usado como chave do map
//
// Nomes de estados (iguais ao relatorio e ao diagrama):
//   q0..q3  -> trilho comum (3 letras)
//   A4..A8  -> ramo antigo   (hifen + 4 digitos)
//   M4..M7  -> ramo Mercosul (digito, letra, 2 digitos)
//   qErro   -> poco (estado de erro)

#include <iostream>
#include <map>
#include <utility>
#include <set>
#include <string>

using Transicoes = std::map<std::pair<std::string, char>, std::string>;

// Proximo estado. Par (estado, simbolo) ausente do map vai para o poco,
// o que torna delta total (todo simbolo tem destino, inclusive minusculas,
// espaco, '_' e qualquer outro caractere fora do alfabeto).
static std::string proximo(const Transicoes& delta, const std::string& estado, char c) {
	auto it = delta.find({ estado, c });
	return (it == delta.end()) ? "qErro" : it->second;
}

void RegEx() {

	std::string atual = "q0"; // Estado atual - Comeca no estado inicial
	std::set<std::string> finais = { "A8", "M7" }; // Estados finais: A8 = antigo completo, M7 = Mercosul completo
	Transicoes delta; // Funcao de transicao

	std::string placa;
	std::getline(std::cin, placa);
	if (!placa.empty() && placa.back() == '\r') placa.pop_back(); // entrada com fim de linha do Windows

	// ---------------------------------------------------------------
	// TRILHO COMUM: q0 -> q1 -> q2 -> q3 (tres letras maiusculas)
	// ---------------------------------------------------------------
	for (char l = 'A'; l <= 'Z'; l++) {
		delta[{"q0", l}] = "q1";
		delta[{"q1", l}] = "q2";
		delta[{"q2", l}] = "q3";
	}

	// ---------------------------------------------------------------
	// RAMO ANTIGO: q3 --'-'--> A4 -> A5 -> A6 -> A7 -> A8 (4 digitos)
	// (incluido aqui so para o programa compilar e ser testado inteiro;
	//  o bloco acima/abaixo marcado como ANTIGO e da parte do colega)
	// ---------------------------------------------------------------
	delta[{"q3", '-'}] = "A4";
	for (char d = '0'; d <= '9'; d++) {
		delta[{"A4", d}] = "A5";
		delta[{"A5", d}] = "A6";
		delta[{"A6", d}] = "A7";
		delta[{"A7", d}] = "A8";
	}

	// ---------------------------------------------------------------
	// RAMO MERCOSUL: q3 --digito--> M4 --letra--> M5 --digito--> M6 --digito--> M7
	// ---------------------------------------------------------------
	for (char d = '0'; d <= '9'; d++) {
		delta[{"q3", d}] = "M4"; // 4o simbolo e digito: decide o formato Mercosul
		delta[{"M5", d}] = "M6"; // 1o dos 2 digitos finais
		delta[{"M6", d}] = "M7"; // 2o dos 2 digitos finais (estado final)
	}
	for (char l = 'A'; l <= 'Z'; l++) {
		delta[{"M4", l}] = "M5"; // 5o simbolo e a letra
	}

	// ---------------------------------------------------------------
	// POCO: qErro volta para qErro com QUALQUER simbolo (os 256 valores de char).
	// A8 e M7 nao tem transicao propria: qualquer simbolo depois do fim da
	// placa cai no poco pelo "padrao" de proximo().
	// ---------------------------------------------------------------
	for (int c = 0; c < 256; c++) {
		delta[{"qErro", static_cast<char>(c)}] = "qErro";
	}

	// Le a placa inteira. Nao ha mais "return" no meio do laco: um erro leva
	// ao poco, que absorve o resto da palavra, e o resultado sai sempre no fim.
	for (char c : placa) {
		atual = proximo(delta, atual, c);
	}

	// Aceita somente se terminou em estado final; o estado diz o formato.
	if (atual == "A8") {
		std::cout << "Placa aceita (formato antigo)";
	}
	else if (atual == "M7") {
		std::cout << "Placa aceita (formato Mercosul)";
	}
	else {
		std::cout << "Placa rejeitada";
	}
	std::cout << std::endl;
}

int main() {

	RegEx();

	return 0;
}
