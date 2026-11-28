#include <stdio.h>
#include <stlib.h>
#include "ListaContatos.h"

struct elemento{
    CLIENTE dados;
    
    struct elemento *prox;
}

typedef struct elemento ELEM;

Lista*criaLista(){
    Lista *li; 
    li = (Lista*)malloc(sizeof(Lista));
    if(li != NULL){
        *li = NULL;
    }
    return li;
}

void abortaPrograma(){
    printf("ERRO! Lista nao foi alocada, ");
    printf("progama sera encerrado...\n\n\n");
    system("pause");
    exit(1);
}
void apagaLista(Lista *li){
    if(li != NULL){
        ELEM *no;
        while((*li) != NULL){
            no = *li;
            *li = (*li)->prox;
            free(no);
        }
        free(li);
    }
}

int tamanhoLista(Lista *li){
    if(li == NULL){
        abortaPrograma;
    }
    int acum = 0;
    ELEM *no = *li;
    while(no != NULL){
        acum++;
        no = no->prox;
    }
    return acum;
}
int listaVazia(Lista *li){
    if(li == NULL){
        abortaPrograma();
    }

    if(*li == NULL){
        return 1;
    }
        return 0;
}




int insereOrdenado(Lista *li, CLIENTE cl){
    if(li == NULL){
        abortaPrograma();
    }

    ELEM *no = (ELEM*) malloc(sizeof(ELEM));
    if(no == NULL){
        return 0;
    }

    no->dados = cl;

    if(listaVazia(li)){ // insere no inicio
        no->prox = (*li);
        *li = no;
        return cl.codigo;
    }else{
        ELEM *ant, *atual = *li;

        while(atual != NULL && atual->dados.codigo < cl.codigo){
            ant = atual; // posiciona entre os nos
            atual = atual->prox;
        }

        // impede a insercao de codigos repetidos
        if(atual != NULL && atual->dados.codigo == cl.codigo){
            free(no);
            return 0;
        }

        // insere se estiver na primeira posicao
        if(atual == *li){
            no->prox = (*li);
            *li = no;
        }else{
            // insere em qualquer outra posicao
            no->prox = ant->prox;
            ant->prox = no;
        }

        return cl.codigo;
    }
}


int removeOrdenado(Lista *li, int codigo){
    int codRemovido;

    // Verifica se a lista foi alocada
    if(li == NULL){
        abortaPrograma();
    }

    ELEM *ant, *no = *li;

    // Percorre a lista ate encontrar o codigo ou chegar ao fim
    while(no != NULL && no->dados.codigo != codigo){
        ant = no;
        no = no->prox;
    }

    // Se no == NULL, a lista esta vazia ou o codigo nao existe
    if(no == NULL){
        return 0;
    }

    // Remove o primeiro elemento ou ajusta o ponteiro do anterior
    if(no == *li){
        *li = no->prox;
    }else{
        ant->prox = no->prox;
    }

    codRemovido = no->dados.codigo;
    free(no); // Libera a memoria do no removido

    return codRemovido;
}


int consultaConteudo(Lista *li, int codigo, CLIENTE *cl){
    if(li == NULL){
        abortaPrograma();
    }

    ELEM *no = *li;

    while(no != NULL && no->dados.codigo != codigo){
        no = no->prox;
    }

    if(no == NULL){
        return 0;
    }else{
        *cl = no->dados;
        return 1;
    }
}




// Converte uma string para minusculas em um buffer auxiliar
void paraMinusculo(char destino[], const char origem[]){
    int i = 0;
    while(origem[i] != '\0'){
        destino[i] = tolower((unsigned char)origem[i]);
        i++;
    }
    destino[i] = '\0';
}

// Exibe os dados de um unico cliente (reutilizada nos relatorios, edicao e remocao)
void exibeCliente(CLIENTE cl){
    printf("\nCodigo: %d", cl.codigo);
    printf("\nNome: %s", cl.nome);
    printf("\nEmpresa: %s", cl.empresa);
    printf("\nDepartamento: %s", cl.departamento);
    printf("\nTelefone fixo: %s", cl.tel_fixo);
    printf("\nTelefone celular: %s", cl.tel_cel);
    printf("\nE-mail: %s\n", cl.email);
}

// Busca e exibe todos os clientes com o nome informado (ignorando maiusculas/minusculas)
int consultaNome(Lista *li, char nome[]){
    if(li == NULL){
        abortaPrograma();
    }

    ELEM *no = *li;
    int encontrou = 0;
    char nomeBusca[100], nomeAtual[100]; // ajuste o tamanho para o mesmo do struct CLIENTE

    paraMinusculo(nomeBusca, nome);

    while(no != NULL){
        paraMinusculo(nomeAtual, no->dados.nome);

        // Use strstr(nomeAtual, nomeBusca) != NULL se quiser busca parcial
        if(strcmp(nomeAtual, nomeBusca) == 0){
            exibeCliente(no->dados);
            encontrou = 1;
        }
        no = no->prox;
    }

    return encontrou;
}


// Exibe os dados de um unico cliente (reutilizada nos relatorios, edicao e remocao)
void exibeCliente(CLIENTE cl){
    printf("\nCodigo: %d", cl.codigo);
    printf("\nNome: %s", cl.nome);
    printf("\nEmpresa: %s", cl.empresa);
    printf("\nDepartamento: %s", cl.departamento);
    printf("\nTelefone fixo: %s", cl.tel_fixo);
    printf("\nTelefone celular: %s", cl.tel_cel);
    printf("\nE-mail: %s\n", cl.email);
}





// Busca e exibe todos os clientes com o nome informado (ignorando maiusculas/minusculas)
int consultaNome(Lista *li, char nome[]){
    if(li == NULL){
        abortaPrograma();
    }

    ELEM *no = *li;
    int encontrou = 0;
    char nomeBusca[100], nomeAtual[100]; // ajuste o tamanho para o mesmo do struct CLIENTE

    paraMinusculo(nomeBusca, nome);

    while(no != NULL){
        paraMinusculo(nomeAtual, no->dados.nome);

        // Use strstr(nomeAtual, nomeBusca) != NULL se quiser busca parcial
        if(strcmp(nomeAtual, nomeBusca) == 0){
            exibeCliente(no->dados);
            encontrou = 1;
        }
        no = no->prox;
    }

    return encontrou;
}




int editaCliente(Lista *li, CLIENTE cl) {
    // Verifica se a lista foi devidamente alocada na memoria
    if (li == NULL) {
        abortaPrograma();
    }

    // Ponteiro auxiliar recebe o inicio da lista para nao perder a referencia
    ELEM *no = *li;

    // Percorre a lista enquanto nao chegar ao fim e nao encontrar o codigo
    while (no != NULL && no->dados.codigo != cl.codigo) {
        no = no->prox;
    }

    // Se no == NULL, a lista estava vazia ou o cliente nao existe
    if (no == NULL) {
        return 0;
    } else {
        // Sobrescreve os dados antigos do no com a struct atualizada
        no->dados = cl;
        return 1;
    }
}





CLIENTE coletaDados(int codigo){
    CLIENTE cl;

    cl.codigo = codigo;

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
