#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include "ListaContatos.h"
void exibeCliente();
int main(){
    

    Lista *li = criaLista();
    if(li == NULL){
        abortaPrograma();
    }

    int opcao, codigo, x;
    char nome[50], conf;
    CLIENTE cl;

    carregaArquivo(li, "contatos.bin");

    do{
        system("cls");
        printf("=== LISTA DE CONTATOS ===\n\n");
        printf("1 - Inserir novo contato\n");
        printf("2 - Listar todos os contatos\n");
        printf("3 - Buscar contato por codigo\n");
        printf("4 - Buscar contato por nome\n");
        printf("5 - Editar contato\n");
        printf("6 - Remover contato\n");
        printf("0 - Salvar e sair\n");
        printf("\nEscolha uma opcao: ");
        scanf("%d", &opcao);

        switch(opcao){
            case 1:
                system("cls");
                printf("=== INSERIR CONTATO ===\n");
                printf("\nDigite o codigo: ");
                scanf("%d", &codigo);

                if(consultaConteudo(li, codigo, &cl)){
                    printf("\nErro: ja existe um contato com esse codigo!\n");
                }else{
                    cl = coletaDados(codigo);
                    x = insereOrdenado(li, cl);
                    if(x){
                        printf("\nContato %d inserido com sucesso!\n", x);
                    }else{
                        printf("\nErro ao inserir contato!\n");
                    }
                }
                printf("\n");
                system("pause");
                break;

            case 2:
                system("cls");
                printf("=== LISTA DE CONTATOS ===\n");
                if(listaVazia(li)){
                    printf("\nNenhum contato cadastrado.\n");
                }else{
                    imprimeLista(li);
                    printf("\nTotal de contatos: %d\n", tamanhoLista(li));
                }
                printf("\n");
                system("pause");
                break;

            case 3:
                system("cls");
                printf("=== BUSCAR POR CODIGO ===\n");
                if(listaVazia(li)){
                    printf("\nA lista esta vazia!\n");
                }else{
                    printf("\nDigite o codigo do contato: ");
                    scanf("%d", &codigo);

                    x = consultaConteudo(li, codigo, &cl);
                    if(x){
                      exibeCliente(cl);
                    }else{
                        printf("\nContato nao encontrado!\n");
                    }
                }
                printf("\n");
                system("pause");
                break;

            case 4:
                system("cls");
                printf("=== BUSCAR POR NOME ===\n");
                if(listaVazia(li)){
                    printf("\nA lista esta vazia!\n");
                }else{
                    printf("\nDigite o nome do contato: ");
                    scanf(" %49[^\n]", nome);

                    x = consultaNome(li, nome);
                    if(!x){
                        printf("\nNenhum contato encontrado com esse nome.\n");
                    }
                }
                printf("\n");
                system("pause");
                break;

            case 5:
                system("cls");
                printf("=== EDITAR CONTATO ===\n");
                if(listaVazia(li)){
                    printf("\nA lista esta vazia!\n");
                }else{
                    printf("\nDigite o codigo do contato que deseja editar: ");
                    scanf("%d", &codigo);

                    if(consultaConteudo(li, codigo, &cl)){
                        printf("\nDados atuais:\n");
                        exibeCliente(cl);
                        printf("\nDeseja realmente editar este contato? (s/n): ");
                        scanf(" %c", &conf);

                        if(conf == 's' || conf == 'S'){
                            cl = coletaDados(codigo);
                            x = editaCliente(li, cl);
                            if(x){
                                printf("\nContato editado com sucesso!\n");
                            }else{
                                printf("\nErro ao editar contato!\n");
                            }
                        }else{
                            printf("\nEdicao cancelada.\n");
                        }
                    }else{
                        printf("\nContato nao encontrado!\n");
                    }
                }
                printf("\n");
                system("pause");
                break;

            case 6:
                system("cls");
                printf("=== REMOVER CONTATO ===\n");
                if(listaVazia(li)){
                    printf("\nA lista esta vazia!\n");
                }else{
                    printf("\nDigite o codigo do contato que deseja remover: ");
                    scanf("%d", &codigo);

                    if(consultaConteudo(li, codigo, &cl)){
                        printf("\nContato encontrado:\n");
                        exibeCliente(cl);

                        printf("\nTem certeza que deseja remover? (s/n): ");
                        scanf(" %c", &conf);

                        if(conf == 's' || conf == 'S'){
                            x = removeOrdenado(li, codigo);
                            if(x){
                                printf("\nContato %d removido com sucesso!\n", x);
                            }else{
                                printf("\nErro ao remover contato!\n");
                            }
                        }else{
                            printf("\nRemocao cancelada.\n");
                        }
                    }else{
                        printf("\nContato nao encontrado!\n");
                    }
                }
                printf("\n");
                system("pause");
                break;

          case 0:
                    x = salvaArquivo(li, "contatos.bin");

                    if(x){
                        printf("\nDados salvos com sucesso!\n");
                    }else{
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
    }while(opcao != 0);
     printf("\nEncerrando o programa...\n");
     apagaLista(li);
    return 0;
}

void exibeCliente(CLIENTE cl){
printf("\nCodigo: %d", cl.codigo);
printf("\nNome: %s", cl.nome);
printf("\nEmpresa: %s", cl.empresa);
printf("\nDepartamento: %s", cl.departamento);
printf("\nTelefone fixo: %s", cl.tel_fixo);
printf("\nTelefone celular: %s", cl.tel_cel);
printf("\nE-mail: %s\n", cl.email);
}
