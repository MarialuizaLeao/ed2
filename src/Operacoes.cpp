#include "Operacoes_string.h"
#include "Msgassert.h"

//Verifica se eh uma pagina html
bool html(string entrada){
//Entrada: url
//Saida: verdadeiro caso seja html, falso caso contratrio
    bool eh_html = true;
    int tamanho = entrada.length();
    string extensao = entrada.substr((tamanho - 4),4);
    if(extensao == ".jpg" || extensao == ".gif" || extensao == ".jpg" || extensao == ".mp3" || extensao == ".avi" || extensao == ".pdf" || extensao == ".doc")
        eh_html = false;

    return eh_html;
}

//Verifica se segue o protocolo http
bool http(string entrada){
//Entrada: url
//Saida: verdadeiro caso siga o protocolo http, falso caso contrario
    bool eh_http = false;
    const regex pattern2("(http://)(www.)?[a-zA-Z0-9@:%._\\+~#?&//=]{2,256}\\.[a-z]{2,6}\\b([-a-zA-Z0-9@:%._\\+~#?&//=]*)");
    
    if(regex_match(entrada, pattern2)) 
        eh_http = true;
    
    return eh_http;
}


//Retira o www. caso esteja presente na url
string retirar_www(string url){
//Entrada: url valida
//Saida: url sem o www.
    string www = url.substr(7,4);
    
    if(www == "www.") 
        url.erase(7,4);

    return url;    
}

//Retira a barra final, caso haja
string retirar_barra_final(string url){
//Entrada: url valida
//Saida: url sem a barra no final
    int n = url.length();
    int i = url.find_last_of("/");

    if(i == (n-1))
        url.erase(i);

    return url;
}

//Encontra o host da url
string encontra_host(string url){
//Entrada: url valida
//Saida: host da url
    url.erase(0,7);
    string www = url.substr(0,4);
    
    if(www == "www.") 
        url.erase(0,4);

    int i = url.find_first_of("/");

    if(i != -1){
        url.erase(i);
    }
    return url;
}

//Conta o numero de barras presente na url
int contador_barras(string url){
//Entrada: url valida
//Saida: numero de barras na url
    int n = url.length();
    int i = url.find_last_of("/");

    if(i == (n-1))
        url.erase(i);

    int contador = -2;

    for (char i : url)
    {
        if(i == '/') contador ++;
    }

    return contador;
}

//Retira os fragmentos caso existam
string escalonador(string url){
//Entrada:url valida
//Saida:url sem fragmentos
    int i = url.find_first_of('#');

    if(i != -1)
        url.erase(i);

    return url;
}