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

Lista* criaLista();


void abortaPrograma();
void apagaLista(Lista *li);
int tamanhoLista(Lista *li);
void imprimeLista(Lista *li);
int listaVazia(Lista *li);
void exibeCliente(CLIENTE cl);
int insereOrdenado(Lista *li, CLIENTE cl);
int removeOrdenado(Lista *li, int codigo);
int consultaConteudo(Lista *li, int codigo, CLIENTE *cl);
int consultaNome(Lista *li, char nome[]);
int editaCliente(Lista *li, CLIENTE cl);
CLIENTE coletaDados();
int carregaArquivo(Lista *li, char nomeArquivo[]);
int salvaArquivo(Lista *li, char nomeArquivo[]);
