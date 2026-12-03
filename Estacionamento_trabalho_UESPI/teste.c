#include "modelos.h"
#include "dominio.h"
#include "interface.h"
#include  "arquivo.h"

int main()
{
    int opcaoUsuario=0, opcaoCliente=0, opcaoAdm=0, opcoesRetornarMenu=2, indice = 0;
    char nome_arquivo[14] = {0};
    estacionamento patio[totalVagas] = {0};

    menuInicio(patio, nome_arquivo);
    
    system("color 0E");
    do
    {
        menu_ADM_Cliente(&opcaoUsuario);
        if(opcaoUsuario==1)
        {
            menuCliente(&opcaoCliente);
            if(opcaoCliente==1)
            {
                indice = ocuparVaga(patio);
                salvarDados(nome_arquivo, patio[indice]);
                retornarMenu(&opcoesRetornarMenu);
            }
            else if(opcaoCliente==2)
            {
                localizaPlacaCliente(patio, nome_arquivo);
                retornarMenu(&opcoesRetornarMenu);
            }
        }
        else if(opcaoUsuario==2)
        {
            menuAdm(&opcaoAdm);
            switch(opcaoAdm)
            {
            case 1:
                localizaPlacaADM(patio);
                retornarMenu(&opcoesRetornarMenu);
                break;
            case 2:
                contarVagas(patio);
                retornarMenu(&opcoesRetornarMenu);
                break;
            case 3:
                for (int i = 0; i < totalVagas; i++) {
                    if (patio[i].status == 1) 
                    {
                        printf("\n\tVAGA %d", patio[i].codigo);
                        printf("\n%3s-%4d", patio[i].placaLet, patio[i].placaNum);
                        printf("\nHorário de entrada registrado: %d:%d", patio[i].entradaHora, patio[i].entradaMinuto);
                        if (patio[i].saidaHora == 0 && patio[i].saidaMinuto == 0 && patio[i].estadiaHora == 0 && patio[i].estadiaMinuto == 0) {
                            printf("\nHorário de saída e permanência não registrado.");
                        } else {
                            printf("\nHorário de saída registrado: %d:%d\n", patio[i].saidaHora, patio[i].saidaMinuto);
                        }
                    }
                }
                retornarMenu(&opcoesRetornarMenu);
                break;
            default:
                printf("\n\t[Opcao invalida! Tente novamente]\n\n");
                break;
            }
        }
    }
    while(opcoesRetornarMenu!=2);

    return 0;
}