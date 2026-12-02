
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
        while((*li) != NULL)
        {
            no = *li;
            *li = (*li)->prox;
            free(no);
        }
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

    ELEM *no = (ELEM*) malloc(sizeof(ELEM));
    if(no == NULL)
    {
        return 0;
    }

    no->dados = cl;

    if(listaVazia(li))
    {
        no->prox = (*li);
        *li = no;
        return cl.codigo;
    }
    else
    {
        ELEM *ant, *atual = *li;

        while(atual != NULL && atual->dados.codigo < cl.codigo)
        {
            ant = atual;
            atual = atual->prox;
        }


        if(atual != NULL && atual->dados.codigo == cl.codigo)
        {
            free(no);
            return 0;
        }

        if(atual == *li)
        {
            no->prox = (*li);
            *li = no;
        }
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


    while(no != NULL && no->dados.codigo != codigo)
    {
        ant = no;
        no = no->prox;
    }


    if(no == NULL)
    {
        return 0;
    }


    if(no == *li)
    {
        *li = no->prox;
    }
    else
    {
        ant->prox = no->prox;
    }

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

    while(no != NULL && no->dados.codigo != codigo)
    {
        no = no->prox;
    }

    if(no == NULL)
    {
        return 0;
    }
    else
    {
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


    while (no != NULL && no->dados.codigo != cl.codigo)
    {
        no = no->prox;
    }

    if (no == NULL)
    {
        return 0;
    }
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


// Função responsável por carregar os registros do arquivo binário para a lista dinâmica
int carregaArquivo(Lista *li, char nomeArquivo[]) {
    if (li == NULL) {
        abortaPrograma();
    }

    FILE *f = fopen(nomeArquivo, "rb");
    if (f == NULL) {
        return 0;
    }

    CLIENTE c;
    int total_lido;


    while ((total_lido = fread(&c, sizeof(CLIENTE), 1, f)) == 1) {
        insereOrdenado(li, c);
    }


    fclose(f);

    return 1;
}

// Função responsável por salvar todos os contatos da lista dinâmica em um arquivo binário
int salvaArquivo(Lista *li, char nomeArquivo[]) {
    if (li == NULL) {
        abortaPrograma();
    }

    FILE *f;
    f = fopen(nomeArquivo, "wb");
    if (f == NULL) {
        printf("Erro na abertura!\n");
        system("pause");
        exit(1);
    }


    ELEM *no = *li;
    int total_gravado;


    while (no != NULL) {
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
