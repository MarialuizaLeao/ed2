#ifndef OPERACOES_H
#define OPERACOES_H

#include <iostream>
#include <string>
#include <regex>


using namespace std;

bool html(string entrada);

bool http(string entrada);

int contador_barras(string url);

string encontra_host(string url);

string retirar_www(string url);

string retirar_barra_final(string url);

string escalonador(string url);

#endif