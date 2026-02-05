#include <iostream>
#include <string>
#include "No_url.h"
#include "Operacoes_string.h"

//Construtor
// inicia as variaveis
No_url::No_url(string url){
//Entrada: url valida
    this->url = url;
    n_barras = contador_barras(url);
    proximo_url = nullptr;
}

using namespace std;
