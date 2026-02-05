#ifndef NO_HOST_H
#define NO_HOST_H

#include "No_url.h"
#include "Operacoes_string.h"

class No_host
{
	public:
		No_host(string nome_host);
		int encontrar_qnt_url();
		No_url* encontrar_url(string url);
		bool eh_repetida(string entrada);
		void insere(string r);
		void insere_inicio(No_url *p);
		void insere_final(No_url *p);
		void insere_posicao(No_url *p, No_url *antes);
		void escalonar(int quantidade,string arquivo_saida);
		void remove_qnt(int quantidade);
		void imprimir_todos(string arquivo_saida);
		
	private:
		int qnt_url;
		string nome_host;
		No_url *primeiro_url;
		No_url *ultimo_url;
		No_host *proximo_host;
		void Posiciona(No_url* novo);

	friend class Fila;
};

#endif