#include "Fila.h"
#include "Msgassert.h"
#include <fstream> 

//Costrutor
// inicia as variaveis
Fila::Fila(){
    qnt_url_total = 0;
    qnt_host = 0;
    primeiro_host = nullptr;
    ultimo_host = nullptr;
}

//Busca o host e responde true caso ja esteja presente na fila 
//de hosts
bool Fila::host_existe(string nome_host){
//Entrada: nome do host
//Saida: verdadeiro caso o host esteja na fila e falso caso contrario
    No_host* aux;

    bool existe = true;
    aux = encontrar_host(nome_host);
    if(aux == nullptr)
        existe = false;

    return existe;
}

//Insere o host no final da fila
void Fila::insere_final(string nome_host, string url_completa){
//Entrada: nome do host e a url valida completa
    No_host* novo;

    novo = new No_host(nome_host);
    //a lista esta vazia
    if(primeiro_host == nullptr)
    {
        primeiro_host = novo;
        ultimo_host = novo; 
        ultimo_host->insere(url_completa);
        qnt_host++;
    }
    //deve ser adicionado atras do ultimo elemento
    else
    {
        ultimo_host->proximo_host = novo;
        ultimo_host = novo;
        //adiciona o url na lista
        ultimo_host->insere(url_completa);
        qnt_host++;
    }
}

//Insere o url na fila caso seja um url valido
void Fila::inserir_url(string url_completa){
//Entrada: url completa lida do arquivo de entrada
    if(html(url_completa) && http(url_completa))
    {
        string nome_host = encontra_host(url_completa);
        No_host* aux;
        aux = encontrar_host(nome_host);

        if( aux == nullptr)
        {
            insere_final(nome_host,url_completa);
            qnt_url_total++;
        }
        else
        {
            aux->insere(url_completa);
            qnt_url_total++;
        }
    }
    else
    {
        cout << "O valor passado nao eh uma url valida" << endl;
    }
}

//Checa a fila de hosts para encontrar o No_host com o nome passado como parametro
No_host* Fila::encontrar_host(string nome_host){
//Entrada: nome do host
//Saida: ponteiro para o No_host com esse nome caso esteja na fila, caso contrario, devolve um ponteiro nulo
    No_host* aux;

    aux = primeiro_host;
    while(aux != nullptr)
    {
        if(aux->nome_host == nome_host)
            break;
        aux = aux->proximo_host;
    }

    return aux;
}

//Escalona toda a fila
void Fila::escalonar_todos(string arquivo_saida){
//Entrada: nome do arquivo onde a saida deve ser impressa
    avisoAssert(qnt_url_total != 0, "A lista nao contem nenhum url para ser escalonado");
    No_host* aux;

    aux = primeiro_host;
    while(aux != nullptr)
    {
        aux->escalonar(aux->qnt_url,arquivo_saida);
        aux = aux->proximo_host;
    }
    qnt_url_total = 0;
}

//Escalona uma certa quantidade passada como parametro
void Fila::escalonar_qnt(int quantidade,string arquivo_saida){
//Entrada: quantidade a ser escalonada e nome do arquivo onde a saida deve ser impressa
    avisoAssert(quantidade <= qnt_url_total, "O numero de urls a serem escalonados eh superior ao numero de url na lista");
    avisoAssert(qnt_url_total != 0, "A lista nao contem nenhum url para ser escalonado");

    No_host* aux;

    aux = primeiro_host;
    while(aux != nullptr && quantidade >= 1)
    {
        if(aux->qnt_url >= quantidade)
        {
            aux->escalonar(quantidade,arquivo_saida);
            break;
        }
        else
        {
            quantidade -= aux->qnt_url;
            aux->escalonar(aux->qnt_url,arquivo_saida);
            aux = aux->proximo_host;
        }
    }
    qnt_url_total -= quantidade;
}

//Escalona uma certa quantidade passada como parametro
//de um host especifico
void Fila::escalonar_host(string nome_host,string arquivo_saida, int quantidade){
//Entrada: nome do host que deve ser escalonado, nome do arquivo onde a saida deve ser impressa e a quantidade a ser escalonada
    No_host* aux;
    aux = encontrar_host(nome_host);
    avisoAssert(quantidade <= aux->qnt_url, "O numero de urls a serem escalonados eh superior ao numero de url na lista");
    avisoAssert(qnt_url_total != 0, "A lista nao contem nenhum url para ser escalonado");
    aux->escalonar(quantidade,arquivo_saida);
    qnt_url_total -= quantidade;
}

//Imprime no arquivo tds os nomes de host
void Fila::imprimir_todos(string arquivo_saida){
//Entrada: nome do arquivo onde a saida deve ser impressa
    if(qnt_host > 0)
    {
        No_host* aux;

        aux = primeiro_host;
        ofstream imprimir(arquivo_saida, ios::app);
        erroAssert(imprimir.is_open(),"Nao foi possivel abrir o arquivo para impressao dos hosts");

        while (aux != nullptr)
        {
            imprimir << aux->nome_host << endl;
            aux = aux->proximo_host;
        }
        imprimir.close();
    }
}

//Remove tds os hosts e seus urls
void Fila::remove_todos(){
    No_host* aux1;
    if(qnt_host == 0)
    {
        avisoAssert(0,"A lista ja esta vazia");
        return;
    }
    aux1 = primeiro_host->proximo_host;
    while( aux1 != nullptr)
    {
        primeiro_host->proximo_host = aux1->proximo_host;
        delete aux1;
        aux1 = primeiro_host->proximo_host;
    }
    primeiro_host = nullptr;
    ultimo_host = nullptr;
    qnt_host = 0;
    qnt_url_total = 0;
}