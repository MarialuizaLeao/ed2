#ifndef FILA_H
#define FILA_H

#include "No_url.h"
#include "No_host.h"
#include "Operacoes_string.h"

class Fila
{
public:
	Fila();
	void inserir_url(string r);
	void insere_final(string p,string nome_host);
	No_host* encontrar_host(string nome_host);
	bool host_existe(string nome_host);
	void escalonar_host(string nome_host, string arquivo_saida,int quantidade);
	void escalonar_todos(string arquivo_saida);
	void escalonar_qnt(int quantidade,string arquivo_saida);
	void imprimir_todos(string arquivo_saida);
	void remove_todos();

private:
	int qnt_host;
	int qnt_url_total;
	No_host *primeiro_host;
	No_host *ultimo_host;
};

#endif