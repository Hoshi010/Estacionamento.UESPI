#include "modelos.h"
#include "dominio.h"
#include "interface.h"
#include  "arquivo.h"

/** Essa função é a primeira que deve ser utilizada pelo programa, pois pergunta se o programa
 * vai operar usando um arquivo JÁ EXISTENTE ou se deverá criar um arquivo em branco.
 * @param arq é um ponteiro que guarda o arquivo utilizado
 * @param nome_arq é uma string que possui o nome do arquivo 
 * @param quantidade é um ponteiro que armazenará a quantidade de vagas lidas caso o usuario escolha a opcao 1
 */
void menuInicio(estacionamento veiculos[], char nome_arquivo[]) 
{
    char nome_arq[14] = {0}, *pont = NULL;
    int opcao, c;

    do { //do/while para o menu
        printf("\nSelecione modo de inicialização do estacionamento.\n 1) Abrir arquivo existente\n 2) Criar arquivo em branco\n> ");
        scanf("%d", &opcao);
        if (opcao != 1 && opcao != 2) {
            printf(VERMELHO "ERRO: digite apenas 1 ou 2." RESET);
        }
        while ((c = getchar()) != '\n' && c != EOF); //limpeza do buffer para o fgets
    } while (opcao != 1 && opcao != 2);

    if (opcao == 1) {
        printf("\nNome do arquivo:\n> ");
        
        do { //do/while pra caso o usuario escreva mais caractere do que a string suporta
            fgets(nome_arq, sizeof(nome_arq), stdin);
            pont = strchr(nome_arq, '\n');
            if (pont == NULL) {
                printf(VERMELHO "\t\nERRO: limite de caracteres ultrapassado. Digite no máximo 13 caracteres." RESET);
                while ((c = getchar()) != '\n' && c != EOF); //limpeza do buffer para o próximo fgets do loop
            }
        } while (pont == NULL);
        
        nome_arq[strcspn(nome_arq, "\r\n")] = '\0';

        if (carregarDados(nome_arq, veiculos, 1) == 1) {
            printf("\nEstamos criando um arquido com o nome %s...", nome_arq);
            FILE *arq = fopen(nome_arq, "w");
            if (arq == NULL) {
                printf(VERMELHO "\n\tERRO: falha ao criar arquivo %s.", nome_arq);
            }

            fclose(arq);
        }
        
    } else {
        printf("\nNome do arquivo:\n> ");
        
        do { //do/while pra caso o usuario escreva mais caractere do que a string suporta
            fgets(nome_arq, sizeof(nome_arq), stdin);
            pont = strchr(nome_arq, '\n');
            if (pont == NULL) {
                printf(VERMELHO "\t\nERRO: limite de caracteres ultrapassado. Digite no máximo 13 caracteres." RESET);
                while ((c = getchar()) != '\n' && c != EOF); //limpeza do buffer para o próximo fgets do loop
            }
        } while (pont == NULL);
        
        nome_arq[strcspn(nome_arq, "\r\n")] = '\0';

        FILE *arq = fopen(nome_arq, "w");
        if (arq == NULL) {
            printf(VERMELHO "\n\tERRO: falha ao criar arquivo %s.", nome_arq);
        }

        fclose(arq);

    }

    strcpy(nome_arquivo, nome_arq);

}

void menu_ADM_Cliente(int *opcaoMenu1)
{
    int opcaoUsuario;

    printf("\n\t[ ESTACIONAMENTO ]\n\n");
    do
    {
        printf("Selecione uma opcao:");
        printf("\n1) Cliente \n2) Administrador \n\n");
        scanf("%d", &opcaoUsuario);
        if((opcaoUsuario!=1)&&(opcaoUsuario!=2))
        {
            printf("\n\t[ Opcao invalida! Tente novamente ]\n\n");
        }
    } while((opcaoUsuario!=1)&&(opcaoUsuario!=2));
    *opcaoMenu1=opcaoUsuario;
    return;
}

void menuCliente(int *opcaoMenu2)
{
    int opcaoCliente;

    printf("\t[ Menu do Cliente ]\n\n");
    printf("OBS: 1min = 0,01 centavos\n");
    printf("\nOla, cliente! Deseja...\n");
    do
    {
        printf("1) Ocupar vaga \n2) Calcular valor da estadia\n\n");
        scanf("%d", &opcaoCliente);
        if((opcaoCliente!=1)&&(opcaoCliente!=2))
        {
            printf("\n\t[ Opcao invalida! Tente novamente ]\n\n");
        }
    }
    while((opcaoCliente!=1)&&(opcaoCliente!=2));
    *opcaoMenu2=opcaoCliente;
    return;
}

void menuAdm(int *opcaoMenu3)
{
    int opcaoAdm;

    printf("\t[ Menu do ADM ]\n\n");
    do
    {
        printf("\n1) Procurar veiculo \n2) Estado das vagas \n3) Relatorio de movimentacao e rendimento\n\n");
        scanf("%d", &opcaoAdm);
        if((opcaoAdm!=1)&&(opcaoAdm!=2)&&(opcaoAdm!=3))
        {
            printf("\n\t[ Opcao invalida! Tente novamente ]\n\n");
        }
    }
    while((opcaoAdm!=1)&&(opcaoAdm!=2)&&(opcaoAdm!=3));
    *opcaoMenu3=opcaoAdm;
    return;
}

/*eh exibido sempre que uma funcao eh finalizada, para saber se o usuario deseja finalizar o atendimento
ou solicitar outra funcao*/
void retornarMenu (int *opcoes)
{
    int retornaMenu;
    printf("\nDeseja mais alguma coisa?\n");
    printf("1) Retornar ao menu\n");
    printf("2) Sair\n");
    scanf("%d", &retornaMenu);
    *opcoes=retornaMenu;
    return;
}