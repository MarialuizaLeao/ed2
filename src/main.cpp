#include <stdio.h>
#include <stdlib.h>
#include <iostream>
#include <fstream>
#include "Fila.h"
#include "Msgassert.h"


using namespace std;

// definicoes de operacoes a serem testadas
#define ADD_URLS 1
#define ESCALONA_TUDO 2
#define ESCALONA 3
#define ESCALONA_HOST 4
#define VER_HOST 5
#define LISTA_HOSTS 6
#define LIMPA_HOST 7
#define LIMPA_TUDO 8

int leitura(string entrada){
    if (entrada == "ADD_URLS") return ADD_URLS;
    if (entrada == "ESCALONA_TUDO") return ESCALONA_TUDO;
    if (entrada == "ESCALONA") return ESCALONA;
    if (entrada == "ESCALONA_HOST") return ESCALONA_HOST;
    if (entrada == "VER_HOST") return VER_HOST;
    if (entrada == "LISTA_HOSTS") return LISTA_HOSTS;
    if (entrada == "LIMPA_HOST") return LIMPA_HOST;
    if (entrada == "LIMPA_TUDO") return LIMPA_TUDO;
    return 0;
}

string outFileName(string arquivo_entrada);

int main(int argc, char const *argv[]){    
    Fila lista_urls;
    string arquivo_entrada = argv[1];
    int tamanho = arquivo_entrada.length();
    ifstream opescolhida(arquivo_entrada);
    string arquivo_saida = arquivo_entrada.erase((tamanho - 4),4);
    arquivo_saida = arquivo_saida + "-out.txt";
    int op_int = 0;
    string op;
    string url;
    string nome_host;
    int quantidade;
    if(opescolhida.is_open()){
        while(!opescolhida.eof()){
            opescolhida >> op;
            op_int = leitura(op);
            switch(op_int){
                case ADD_URLS:
                        {
                            opescolhida >> quantidade;
                            avisoAssert(quantidade >= 1,"Quantidade de urls para serem adicionadas nao eh valida");
                            for(int n = 0; n < quantidade; n++)
                            {
                                string entrada;
                                opescolhida >> entrada;
                                lista_urls.inserir_url(entrada);
                            }
                            break;
                        }
                case ESCALONA_TUDO:
                        {
                            lista_urls.escalonar_todos(arquivo_saida);
                            break;
                        }
                case ESCALONA:
                        {
                            opescolhida >> quantidade;
                            if(quantidade > 0)
                            {
                                lista_urls.escalonar_qnt(quantidade,arquivo_saida);
                            }
                            else
                            {
                                avisoAssert(quantidade > 0,"Quantidade para ser escalonada deve ser maior que 0");
                            }
                            break;
                        }
                case ESCALONA_HOST:
                        {
                            opescolhida >> nome_host;
                            opescolhida >> quantidade;
                            bool existe = lista_urls.host_existe(nome_host);
                            if(existe && quantidade > 0)
                            {
                                lista_urls.escalonar_host(nome_host,arquivo_saida,quantidade);
                            }
                            else 
                            {
                                avisoAssert(existe,"Esse host nao existe");
                                avisoAssert(quantidade > 0,"Quantidade para ser escalonada deve ser maior que 0");
                            }
                            break;
                        }                
                case VER_HOST:
                        {
                            opescolhida >> nome_host;
                            No_host *aux;
                            bool existe = lista_urls.host_existe(nome_host);
                            aux = lista_urls.encontrar_host(nome_host);
                            if(existe)
                            {
                                aux->imprimir_todos(arquivo_saida);
                            }
                            else
                            {
                                avisoAssert(existe,"Esse host nao existe");
                            }
                            break;
                        }
                case LISTA_HOSTS:
                        {
                            lista_urls.imprimir_todos(arquivo_saida);
                            break;
                        }
                case LIMPA_HOST:
                        {
                            opescolhida >> nome_host;
                            No_host *aux;
                            bool existe = lista_urls.host_existe(nome_host);
                            if(existe)
                            {
                                aux = lista_urls.encontrar_host(nome_host);
                                int qnt_url = aux->encontrar_qnt_url();
                                aux->remove_qnt(qnt_url);
                            }
                            else
                            {
                                avisoAssert(existe,"Esse host nao existe");
                            }
                            break;
                        }
                case LIMPA_TUDO:
                        {
                            lista_urls.remove_todos();
                            break;
                        }
                default:
                {
                    erroAssert(0, "Opcao nao esta listada");
                }
            }
        }
        opescolhida.close();
    }
    else 
    { 
        erroAssert(0, "Não foi possível abrir o arquivo com as entradas");
    }
    lista_urls.remove_todos();
    return 0;
}