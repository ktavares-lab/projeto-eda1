
#include <stdio.h>
#include <stdlib.h>
#include "ListaContatos.h"
#include <string.h>
#include <ctype.h>
struct elemento
{
    CLIENTE dados;

    struct elemento *prox;
};

typedef struct elemento ELEM;
char *strlwr(char *str);


Lista*criaLista()
{
    Lista *li;
    li = (Lista*)malloc(sizeof(Lista));
    // verifica se a alocação foi bem sucedida
    if(li != NULL)
    {
        *li = NULL;
    }
    return li;
}

void abortaPrograma()
{
    printf("ERRO! Lista nao foi alocada, ");
    printf("programa sera encerrado...\n\n\n");
    system("pause");
    exit(1);
}
void apagaLista(Lista *li)
{
    if(li != NULL)
    {
        ELEM *no;
        // percorre um elemento de cada vez e pra cada um exclui da lista 
        while((*li) != NULL)
        {
            no = *li;
            *li = (*li)->prox;
            free(no);
        }
        // exclui a lista da memória
        free(li);
    }
}

int tamanhoLista(Lista *li)
{
    if(li == NULL)
    {
        abortaPrograma();
    }
    int acum = 0;
    ELEM *no = *li;
    // percorre um elemento de cada vez e pra cada um incrementa o contador 
    while(no != NULL)
    {
        acum++;
        no = no->prox;
    }
    return acum;
}
char *strlwr(char *str)
{
    while(*str)
    {
        *str = tolower(*str);
        str++;
    }
    return str;
}
void imprimeLista(Lista *li)
{
    if(li == NULL)
    {
        abortaPrograma();
    }

    if(listaVazia(li))
    {
        printf("\nNenhum contato cadastrado.\n");
        return;
    }

    ELEM *no = *li;
    //percorre cada elemento e para cada um chama a função exibeCliente passando o atributo dados (Cliente), que imprime os seus campos. 
    while(no != NULL)
    {
        exibeCliente(no->dados);
        no = no->prox;
    }
}
int listaVazia(Lista *li)
{
    if(li == NULL)
    {
        abortaPrograma();
    }
    // se o primeiro elemento ao qual a lista aponta for nulo, a lista está vazia.
    if(*li == NULL)
    {
        return 1;
    }
    return 0;
}




int insereOrdenado(Lista *li, CLIENTE cl)
{
    if(li == NULL)
    {
        abortaPrograma();
    }
    
    // aloca um elemento na memória chamado no
    ELEM *no = (ELEM*) malloc(sizeof(ELEM));
    if(no == NULL)
    {
        return 0;
    }
    // atribui à struct dados desse elemento ao cliente recebido 
    no->dados = cl;

    // se a lista estiver vazia, nós atribuimos o prox do nó atual para o valor que o inicio da lista aponta (null) e atribuimos o prox da lista para o nó atual
    if(listaVazia(li))
    {
        no->prox = (*li);
        *li = no;
        return cl.codigo;
    }
    else
    {
        // se a lista nao estiver vazia, criamos dois ponteiros (anterior e atual) para percorre-la e inserir o no bem na intersecção delas
        ELEM *ant, *atual = *li;
        // enquanto o atual nao for nulo e o codigo dele for menor que o código do cliente, continuamos percorrendo
        while(atual != NULL && atual->dados.codigo < cl.codigo)
        {
            ant = atual;
            atual = atual->prox;
        }



        // se o codigo do cliente ja estiver na lista, excluimos o registro no e encerramos.
        if(atual != NULL && atual->dados.codigo == cl.codigo)
        {
            free(no);
            return 0;
        }
        // se o elemento atual for o primeiro elemento da lista, atribuimos o prox do no para o antigo primeiro elemento e fazemos o inicio da lista apontar para o no
        if(atual == *li)
        {
            no->prox = (*li);
            *li = no;
        }
        // se nenhuma das condições acima ocorrerem (o codigo nao existe na lista e a inserção não é no inicio), o no vai ser inserido entre o anterior e o antigo atual, entao atribuimos o 
        // prox do no atual ao prox do no anterior e o prox do no anterior para o no atual
    else
        {

            no->prox = ant->prox;
            ant->prox = no;
        }

        return cl.codigo;
    }
}


int removeOrdenado(Lista *li, int codigo)
{
    int codRemovido;


    if(li == NULL)
    {
        abortaPrograma();
    }

    ELEM *ant, *no = *li;

    //percorremos esse while ate achar o codigo 
    while(no != NULL && no->dados.codigo != codigo)
    {
        ant = no;
        no = no->prox;
    }

    //se o codigo nao existir na lista, encerramos a função
    if(no == NULL)
    {
        return 0;
    }

    // se o no a ser removido for o primeiro, fazemos a lista apontar para o elemento em que ele apontava (antigo 2 elemento) 
    if(no == *li)
    {
        *li = no->prox;
    }
    // se nenhuma das condições forem atendidas, vai ser uma remoção no meio/final, entao fazemos o prox do nó anterior apontar para o prox do no atual (que sera removido) 
    else
    {
        ant->prox = no->prox;
    }

    //pegamos seu codigo para retornar e excluimos da lista
    codRemovido = no->dados.codigo;
    free(no);

    return codRemovido;
}


int consultaConteudo(Lista *li, int codigo, CLIENTE *cl)
{
    if(li == NULL)
    {
        abortaPrograma();
    }

    ELEM *no = *li;
    
    //percorremos ate encontrar o no que possui o mesmo codigo
    while(no != NULL && no->dados.codigo != codigo)
    {
        no = no->prox;
    }
    //se o codigo nao existir, encerramos a função
    if(no == NULL)
    {
        return 0;
    }
    else
    {
        //atribuimos à estrutura cliente o conteudo do no e retornamos 1 (true) 
        *cl = no->dados;
        return 1;
    }
}

void exibeCliente(CLIENTE cl)
{
    printf("\nCodigo: %d", cl.codigo);
    printf("\nNome: %s", cl.nome);
    printf("\nEmpresa: %s", cl.empresa);
    printf("\nDepartamento: %s", cl.departamento);
    printf("\nTelefone fixo: %s", cl.tel_fixo);
    printf("\nTelefone celular: %s", cl.tel_cel);
    printf("\nE-mail: %s\n", cl.email);
}


int consultaNome(Lista *li, char nome[])
{
    if(li == NULL)
    {
        abortaPrograma();
    }
    
    ELEM *no = *li;
    int encontrou = 0;
    char nomeBusca[50], nomeAtual[50];
    
    strcpy(nomeBusca, nome);
    strlwr(nomeBusca);
    
    while(no != NULL)
    {
        strcpy(nomeAtual, no->dados.nome);
        strlwr(nomeAtual);

        // caso tenha correspondencia parcial, exibimos o cliente e atribuimos 1 ao retorno, para que o programa continue procurando outras correspondencias e só ao final retornar true
        if(strstr(nomeAtual, nomeBusca) != NULL)
        {
            exibeCliente(no->dados);
            encontrou = 1;
        }
        no = no->prox;
    }

    return encontrou;
}





int editaCliente(Lista *li, CLIENTE cl)
{

    if (li == NULL)
    {
        abortaPrograma();
    }

    ELEM *no = *li;

    //percorre ate encontrar o no com o mesmo código identificador
    while (no != NULL && no->dados.codigo != cl.codigo)
    {
        no = no->prox;
    }
    //se nao encontrou, encerra a função
    if (no == NULL)
    {
        return 0;
    }
    //caso encontre, atribui ao atributo dados do no a struct cliente recebida via parametro
    else
    {

        no->dados = cl;
        return 1;
    }
}


CLIENTE coletaDados()
{
    CLIENTE cl;

    printf("\nDigite o nome: ");
    scanf(" %49[^\n]", cl.nome);

    printf("Digite o telefone fixo: ");
    scanf(" %19[^\n]", cl.tel_fixo);

    printf("Digite o telefone celular: ");
    scanf(" %19[^\n]", cl.tel_cel);

    printf("Digite a empresa: ");
    scanf(" %49[^\n]", cl.empresa);

    printf("Digite o e-mail: ");
    scanf(" %49[^\n]", cl.email);

    printf("Digite o departamento: ");
    scanf(" %19[^\n]", cl.departamento);

    return cl;
}



int carregaArquivo(Lista *li, char nomeArquivo[]) {
    if (li == NULL) {
        abortaPrograma();
    }

    //abre o arquivo em modo rb para ler binarios 
    FILE *f = fopen(nomeArquivo, "rb");
    //se houve algum erro na abertura, encerra a função.
    if (f == NULL) {
        return 0;
    }

    CLIENTE c;
    int total_lido;

    //enquanto retornar 1, significa que o arquivo leu com sucesso.
    while ((total_lido = fread(&c, sizeof(CLIENTE), 1, f)) == 1) {
        insereOrdenado(li, c);
    }


    fclose(f);

    return 1;
}


int salvaArquivo(Lista *li, char nomeArquivo[]) {
    if (li == NULL) {
        abortaPrograma();
    }

    FILE *f;
    //abre em modo de escrita binário
    f = fopen(nomeArquivo, "wb");
    if (f == NULL) {
        printf("Erro na abertura!\n");
        system("pause");
        exit(1);
    }


    ELEM *no = *li;
    int total_gravado;


    
    while (no != NULL) {
        //retorna 1 em caso de gravacao bem sucedida
        total_gravado = fwrite(&(no->dados), sizeof(CLIENTE), 1, f);
        if (total_gravado != 1) {
            printf("Erro na escrita do arquivo\n");
            system("pause");
            exit(1);
        }
        no = no->prox;
    }


    fclose(f);

    return 1;
}
