#include <stdio.h>
#include <stdlib.h>
#include "ListaContatos.h"

int main()
{


    Lista *li = criaLista();
    if(li == NULL)
    {
        abortaPrograma();
    }

    int opcao, codigo, x;
    char nome[50], conf;
    CLIENTE cl;
    
    //tenta carregar contatos salvos no arquivo 
    carregaArquivo(li, "contatos.bin");

    do
    {
        system("cls");
        printf("LISTA DE CONTATOS\n");
        printf("1 - Inserir novo contato\n");
        printf("2 - Listar todos os contatos\n");
        printf("3 - Buscar contato por codigo\n");
        printf("4 - Buscar contato por nome\n");
        printf("5 - Editar contato\n");
        printf("6 - Remover contato\n");
        printf("0 - Salvar e sair\n");
        printf("Escolha uma opcao: ");
        
        //valida se usuario digita algo que não seja numero
        if(scanf("%d", &opcao) != 1)
        {
            //limpamos buffer do teclado para nao ter loop 
            while(getchar() != '\n');
            opcao = -1;
        }
        switch(opcao)
        {
        case 1:
            system("cls");
            printf("INSERIR CONTATO\n");
            printf("Digite o codigo: ");
            scanf("%d", &codigo);

            if(consultaConteudo(li, codigo, &cl))
            {
                printf("\nErro: ja existe um contato com esse codigo!\n");
            }
            else
            {
                cl = coletaDados();
                cl.codigo = codigo;
                x = insereOrdenado(li, cl);
                if(x)
                {
                    printf("\nContato %d inserido com sucesso!\n", x);
                }
                else
                {
                    printf("\nErro ao inserir contato!\n");
                }
            }
            printf("\n");
            //pausa e espera o usuario digitar algo
            system("pause");
            break;

        case 2:
            system("cls");
            printf("LISTA DE CONTATOS\n");
            if(listaVazia(li))
            {
                printf("\nNenhum contato cadastrado.\n");
            }
            else
            {
                imprimeLista(li);
                printf("\nTotal de contatos: %d\n", tamanhoLista(li));
            }
            printf("\n");
            system("pause");
            break;

        case 3:
            system("cls");
            printf("BUSCAR POR CODIGO\n");
            if(listaVazia(li))
            {
                printf("\nA lista esta vazia!\n");
            }
            else
            {
                printf("\nDigite o codigo do contato: ");
                scanf("%d", &codigo);
                //busca contato pelo codigo, caso true, preenche o cl internamente atrvés de ponteiro
                x = consultaConteudo(li, codigo, &cl);
                if(x)
                {
                    exibeCliente(cl);
                }
                else
                {
                    printf("\nContato nao encontrado!\n");
                }
            }
            printf("\n");
            system("pause");
            break;

        case 4:
            system("cls");
            printf("BUSCAR POR NOME\n");
            if(listaVazia(li))
            {
                printf("\nA lista esta vazia!\n");
            }
            else
            {
                printf("\nDigite o nome do contato: ");
                //le ate 49 caracteres com espaços
                scanf(" %49[^\n]", nome);
                //exibe os contatos que correspondem (pelo menos de forma parcial) ao nome
                x = consultaNome(li, nome);
                if(!x)
                {
                    printf("\nNenhum contato encontrado com esse nome.\n");
                }
            }
            printf("\n");
            system("pause");
            break;

        case 5:
            system("cls");
            printf("EDITAR CONTATO\n");
            if(listaVazia(li))
            {
                printf("\nA lista esta vazia!\n");
            }
            else
            {
                printf("\nDigite o codigo do contato que deseja editar: ");
                scanf("%d", &codigo);
                
                //verificamos se o contato ja existe antes
                if(consultaConteudo(li, codigo, &cl))
                {
                    printf("\nDados atuais:\n");
                    exibeCliente(cl);
                    printf("\nDeseja realmente editar este contato? (s/n): ");
                    //espaco antes do %c para ignorar quebras de linhas
                    scanf(" %c", &conf);

                    if(conf == 's' || conf == 'S')
                    {
                        cl = coletaDados();
                        cl.codigo = codigo;
                        x = editaCliente(li, cl);
                        if(x)
                        {
                            printf("\nContato editado com sucesso!\n");
                        }
                        else
                        {
                            printf("\nErro ao editar contato!\n");
                        }
                    }
                    else
                    {
                        printf("\nEdicao cancelada.\n");
                    }
                }
                else
                {
                    printf("\nContato nao encontrado!\n");
                }
            }
            printf("\n");
            system("pause");
            break;

        case 6:
            system("cls");
            printf("REMOVER CONTATO\n");
            if(listaVazia(li))
            {
                printf("\nA lista esta vazia!\n");
            }
            else
            {
                printf("\nDigite o codigo do contato que deseja remover: ");
                scanf("%d", &codigo);
                
                //verificar se o código existe
                if(consultaConteudo(li, codigo, &cl))
                {
                    printf("\nContato encontrado:\n");
                    exibeCliente(cl);

                    printf("\nTem certeza que deseja remover? (s/n): ");
                    scanf(" %c", &conf);

                    if(conf == 's' || conf == 'S')
                    {
                        x = removeOrdenado(li, codigo);
                        if(x)
                        {
                            printf("\nContato %d removido com sucesso!\n", x);
                        }
                        else
                        {
                            printf("\nErro ao remover contato!\n");
                        }
                    }
                    else
                    {
                        printf("\nRemocao cancelada.\n");
                    }
                }
                else
                {
                    printf("\nContato nao encontrado!\n");
                }
            }
            printf("\n");
            system("pause");
            break;

        case 0:
            //salva todos os contatos da lista em arquivo binário
            x = salvaArquivo(li, "contatos.bin");

            if(x)
            {
                printf("\nDados salvos com sucesso!\n");
            }
            else
            {
                printf("\nErro ao salvar arquivo!\n");
                printf("O programa nao sera encerrado.\n");
                opcao = -1;
                printf("\n");
                system("pause");
            }
            break;

        default:
            printf("\nOpcao invalida!\n\n");
            system("pause");
            break;
        }
    }
    while(opcao != 0);
    printf("\nEncerrando o programa...\n");
    //por fim, liberamos toda a memória que foi alocada pra lista dinamica
    apagaLista(li);
    return 0;
}


