typedef struct cliente
{
    int codigo;
    char nome[50];
    char tel_fixo[20];
    char tel_cel[20];
    char empresa[50];
    char email[50];
    char departamento[20];
} CLIENTE;

typedef struct elemento* Lista;

//cria uma lista alocando memória 
Lista* criaLista();

// função que encerra o programa em casos excepcionais, exibe printf e sai 
void abortaPrograma();
// responsável por apagar todos os elementos e a lista 
void apagaLista(Lista *li);
// conta quantos elementos a lista possui percorrendo-a e retorna o tamanho da lista
int tamanhoLista(Lista *li);
// percorre todos os elementos e pra cada um imprime seus respectivos atributos
void imprimeLista(Lista *li);
// verifica se a lista não possui nenhum elemento e retorna 1 pra true e 0 para false
int listaVazia(Lista *li);
// imprime os campos do cliente 
void exibeCliente(CLIENTE cl);

// insere um cliente de forma ordenada em uma lista pelo seu código e retorna o código inserido
int insereOrdenado(Lista *li, CLIENTE cl);
// remove um cliente com base no seu código, mantém a lista ordenada e retorna o código removido
int removeOrdenado(Lista *li, int codigo);
// consulta o cliente através de seu código identificador, altera a estrutura através de um ponteiro e retorna 1 para true
int consultaConteudo(Lista *li, int codigo, CLIENTE *cl);
// tenta encontrar e exibe um nome correspondente sem diferenciar maiúsculas e minúsculas e sem correspondência exata, caso encontre pelo menos um, retorna 1 para true
int consultaNome(Lista *li, char nome[]);
// localiza o cliente através de seu código identificador, atualiza seus respectivos dados e retorna 1 para true
int editaCliente(Lista *li, CLIENTE cl);
// coleta os dados do cliente registrando suas entradas, mas não coleta o código, porque ela é usada na função de editar também (que não permite alteração de código identificador) 
CLIENTE coletaDados();
// carrega os registros do arquivo binário para a lista e retorna 1 para true
int carregaArquivo(Lista *li, char nomeArquivo[]);
// salva todos os contatos da lista em um arquivo binário e retorna 1 para true
int salvaArquivo(Lista *li, char nomeArquivo[]);
