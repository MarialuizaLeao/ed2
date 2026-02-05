#include "No_host.h"
#include "Msgassert.h"
#include <fstream> 

//Construtor
// inicia as variaveis
No_host::No_host(string nome_host){
//Entrada: nome do novo host
    qnt_url = 0;
    this->nome_host = nome_host;
    primeiro_url = nullptr;
    ultimo_url = nullptr;
    proximo_host = nullptr;
}

//Checa a lista de url para encontrar o No_url passado como parametro
No_url* No_host::encontrar_url(string url){
//Entrada: url valida
//Saida: ponteiro para o No_url com a url passada como parametro
    No_url* aux;

    aux = primeiro_url;
    //enquanto nao chega no final da lista
    while(aux != nullptr)
    {
        if(aux->url == url)
            break;
        aux = aux->proximo_url;
    }

    return aux;
}

//Verifica se a url ja esta dentro da lista
bool No_host::eh_repetida(string url_completa){
//Entrada: url valida
//Saida: verdadeiro caso a url ja esteja na lista e falso caso contrario
    No_url *aux;

    bool repetida = false;
    aux = encontrar_url(url_completa);
    if(aux != nullptr) 
        repetida = true;

    return repetida;
}

//Chama as outras funcoes de inserir
void No_host::insere(string url_completa){
//Entrada: url valida
    url_completa = retirar_barra_final(url_completa);
    url_completa = retirar_www(url_completa);
    if(eh_repetida(url_completa))
    {
        avisoAssert(0,"A url ja esta na lista");
    }
    else
    {
        No_url *novo;

        novo = new No_url(url_completa);
        qnt_url++;
        //Caso a lista esteja vazia
        if(primeiro_url == nullptr)
        {
            primeiro_url = novo;
            ultimo_url = novo;
        }
        //Se nao, chama a funcao posiciona que adiciona a nova url na posicao certa dentro da lista
        else
        {
            Posiciona(novo);
        }
    }
}

//Posiciona a nova url no devido lugar dentro da lista
void No_host::Posiciona(No_url *novo){
//Entrada: ponteiro para o novo No_url
    No_url *aux, *aux_proximo;

    aux = primeiro_url;
    aux_proximo = primeiro_url;
    if(novo->n_barras < aux->n_barras)
    {
        insere_inicio(novo);
        return;
    }
    aux_proximo = aux_proximo->proximo_url;
    while(aux != nullptr)
    {
        //Deve inser depois do ultimo url
        if(aux_proximo == nullptr)
        {
            insere_final(novo);
            return;
        }
        //Deve inserir dps da aux
        else if(aux_proximo->n_barras > novo->n_barras)
            {
                insere_posicao(novo,aux);
                return;
            }
        aux = aux_proximo;
        aux_proximo = aux->proximo_url;
    }
}

//Insere no inicio da lista de urls 
void No_host::insere_inicio(No_url *p){
//Entrada: ponteiro para o novo No_url
    p->proximo_url = primeiro_url;
    primeiro_url = p;
}

//Insere no meio da lista
void No_host::insere_posicao(No_url *p, No_url *antes){
//Entrada: ponteiro para o novo No_url
    p->proximo_url = antes->proximo_url;
    antes->proximo_url = p;
}

//Insere o url no final da lista
void No_host::insere_final(No_url *p){
//Entrada: ponteiro para o novo No_url
    ultimo_url->proximo_url = p;
    ultimo_url = p;
}

//Imprime tds as urls desse host no arquivo
void No_host::imprimir_todos(string arquivo_saida){
//Entrada: nome do arquivo onde a saida deve ser impressa
    ofstream imprimir(arquivo_saida, ios::app);
    erroAssert(imprimir.is_open(),"Nao foi possivel abrir o arquivo para impressao dos url");
    No_url *aux;
    aux = primeiro_url;
    //enquanto nao chega no final da lista
    while(aux != nullptr)
    {
        imprimir << aux->url << endl;
        aux = aux->proximo_url;
    }
    imprimir.close();
}

//Escalona a quantidade de urls passada como parametro
void No_host::escalonar(int quantidade,string arquivo_saida){
//Entrada: quantidade a ser escalonada e nome do arquivo onde a saida deve ser impressa
    ofstream imprimir(arquivo_saida, ios::app);
    avisoAssert(quantidade <= qnt_url,"Quantidade passada eh superior ao numero de urls desse host");
    erroAssert(imprimir.is_open(),"Nao foi possivel abrir o arquivo para impressao do escalonamento");
    No_url *aux;

    aux = primeiro_url;
    //chama o escalonados a quantidade de vezes passada
    for(int n = 0; n < quantidade; n++)
    {
        imprimir << escalonador(aux->url) << endl;
        aux = aux->proximo_url;
    }
    //remove o url
    remove_qnt(quantidade);

    imprimir.close();
}

//Remove do No_host a quantidade de urls passada como parametro
void No_host::remove_qnt(int quantidade){
//Entrada: quantidade de urls a ser removida
    avisoAssert(quantidade <= qnt_url,"Quantidade passada eh superior ao numero de urls");

    No_url *aux1, *aux2;

    aux1 = primeiro_url;
    aux2 = primeiro_url;
    for(int n = 0; n < quantidade; n++)
    {
        aux2 = aux2->proximo_url;
        delete(aux1);
        aux1 = aux2;
    }
    primeiro_url = aux2;
    qnt_url -= quantidade;
}


//Retorna a quantidade de urls desse host
int No_host::encontrar_qnt_url(){
    return qnt_url;
}
