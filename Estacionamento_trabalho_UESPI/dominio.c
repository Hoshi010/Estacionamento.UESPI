#include "modelos.h"
#include "dominio.h"
#include "interface.h"
#include  "arquivo.h"

void lerInteiro(int *variavel, const char *formato) {
    int c;
    while (1) {
        int lidos = scanf(formato, variavel);
        int sobrou = 0;

        while ((c = getchar()) != '\n' && c != EOF) {
            sobrou = 1; // isso aq significa tinha algo depois do número
        }

        if (lidos == 1 && !sobrou) {
            break;
        }

        printf("ERRO: digite apenas o dois dígitos que respeitem os limites estabelecidos.\n> ");
    }
}

int ocuparVaga(estacionamento *patio)
{
    int vaga, placaNum;
    char placaLet[4];

    do
    {
        printf("\nNumero da vaga (1 a %d): ", totalVagas);
        scanf("%d", &vaga);
        
        if (vaga < 1 || vaga > totalVagas)
        {
            printf("\n[ Vaga inexistente! Escolha entre 0 e %d ]\n", totalVagas);
        }
        else if (patio[vaga-1].status == 1)
        {
            printf("\n[ Vaga ocupada! Tente escolher outra vaga novamente ]\n");
        }
    } while (vaga < 1 || vaga > totalVagas || patio[vaga-1].status != 0);

    vaga = vaga - 1; //pra ficar nos indices certos
    patio[vaga].codigo = vaga+1;
    patio[vaga].status=1;
    printf("\nFinalize seu cadastro: ");
    printf("\nPlaca (ex: ABC1234): ");
    scanf("%3s %4d", placaLet, &placaNum);

    do { //bloco pra ler e tratar erros da leitura das horas da entrada
            printf("HORAS da entrada do veículo (0 - 23): ");
            lerInteiro(&patio[vaga].entradaHora, "%d");
            if (patio[vaga].entradaHora < 0 || patio[vaga].entradaHora > 23) {
            
                printf("ERRO: valor ultrapassa limite estabelecido.\n");
            }
        } while (patio[vaga].entradaHora < 0 || patio[vaga].entradaHora > 23);

        do {
            printf("MINUTOS da entrada do veículo (0 - 59): ");
            lerInteiro(&patio[vaga].entradaMinuto, "%d");
            if (patio[vaga].entradaMinuto < 0 || patio[vaga].entradaMinuto > 59) {
                                            
                printf("ERRO: valor ultrapassa limite estabelecido.\n");
            }
        } while (patio[vaga].entradaMinuto < 0 || patio[vaga].entradaMinuto > 59);

    printf("Cadastro concluido!\n");

    patio[vaga].saidaHora = patio[vaga].saidaMinuto = 0; //zerando o horario da saida
    patio[vaga].estadiaHora = patio[vaga].estadiaMinuto = 0; //zerando o horario da estadia
    strcpy(patio[vaga].placaLet, placaLet);
    patio[vaga].placaNum=placaNum;
    return vaga;
}

//adaptado para ADM
void localizaPlacaADM(estacionamento patio[totalVagas])
{
    int placaNum, vaga = 0;
    char placaLet[4];

    printf("\nPlaca do veiculo: ");
    scanf("%3s %4d", placaLet, &placaNum);
    for(int i=0; i<totalVagas; i++)
    {
        if (patio[i].status == 1 && strcmp(patio[i].placaLet, placaLet) == 0 &&patio[i].placaNum == placaNum)
        {
            vaga=patio[i].codigo;
        }
    }

    if(vaga==0) {
        printf("Este veiculo nao se encontra estacionado no estabelecimento.\n");
    } else {
        printf("Este veiculo encontra-se estacionado na vaga %d.\n", vaga);
    }
    return;
}

//funcao pra contar a quantidade de vagas livres (0) e vagas ocupadas (1)
void contarVagas (estacionamento *patio)
{
    int vagasLivres=0;

    for(int i=0;i<totalVagas;i++)
    {
        if(patio[i].status==0)
        {
            vagasLivres++;
        }
    }
    if(vagasLivres==0)
    {
        printf("\nEstacionamento lotado! Todas as vagas foram ocupadas\n");
    }
    else if(vagasLivres==totalVagas)
    {
        printf("\nEstacionamento vazio!\n");
    }
    else
    {
        printf("\nVagas livres: %d\nVagas ocupadas: %d", vagasLivres, totalVagas-vagasLivres);
    }
}

//localiza o veiculo através da placa e registra hora de saida. adaptado para cliente que esta saindo
void localizaPlacaCliente (estacionamento *patio, char nome_arquivo[14])
{
    int placaNum, vaga;
    char placaLet[4];

    printf("\nPlaca do veiculo: ");
    scanf("%3s %4d", placaLet, &placaNum);
    for(int i=0; i<totalVagas; i++)
    {
        if (patio[i].status == 1 && strcmp(patio[i].placaLet, placaLet) == 0 &&patio[i].placaNum == placaNum)
        {
            vaga=i;
        }
    }

    do { //bloco pra ler e tratar erros de leitura das horas da saída
            printf("HORAS da saída do veículo (0 - 23): ");
            lerInteiro(&patio[vaga].saidaHora, "%d");
            if (patio[vaga].saidaHora < 0 || patio[vaga].saidaHora > 23) {
            
                printf("ERRO: valor ultrapassa limite estabelecido.\n");
            }
        } while (patio[vaga].saidaHora < 0 || patio[vaga].saidaHora > 23);

    do {
        printf("MINUTOS da saída do veículo (0 - 59): ");
        lerInteiro(&patio[vaga].saidaMinuto, "%d");
        if (patio[vaga].saidaMinuto < 0 || patio[vaga].saidaMinuto > 59) {
                                            
            printf("ERRO: valor ultrapassa limite estabelecido.\n");
        }
    } while (patio[vaga].saidaMinuto < 0 || patio[vaga].saidaMinuto > 59);
    
    estadiaValor(vaga, patio);
    patio[vaga].status=0;
    patio[vaga].codigo=vaga+1;
    salvarDados(nome_arquivo, patio[vaga]);
    return;
}

void estadiaValor (int vaga, estacionamento *patio)
{
    int total_entrada = patio[vaga].entradaHora * 60 + patio[vaga].entradaMinuto;
    int total_saida = patio[vaga].saidaHora * 60 + patio[vaga].saidaMinuto;
    int total_minutos = 0;

    if (total_entrada > total_saida) {
        patio[vaga].estadiaHora = patio[vaga].saidaHora - patio[vaga].entradaHora + 24;
        patio[vaga].estadiaMinuto = patio[vaga].saidaMinuto - patio[vaga].entradaMinuto + 60;
        total_minutos =  total_saida - total_entrada + 1440;
    } else if (total_entrada < total_saida) {
        patio[vaga].estadiaHora = patio[vaga].saidaHora;
        patio[vaga].estadiaMinuto = patio[vaga].saidaMinuto - patio[vaga].entradaMinuto;
        total_minutos =  total_saida - total_entrada;
    }

    
    printf("\n\n--- RECIBO DO VEÍCULO %3s-%d ---\n", patio[vaga].placaLet, patio[vaga].placaNum);
    printf("HORÁRIO DE ENTRADA:   %02d:%02d\n", patio[vaga].entradaHora, patio[vaga].entradaMinuto);
    printf("HORÁRIO DE SAÍDA:     %02d:%02d\n", patio[vaga].saidaHora, patio[vaga].saidaMinuto);
    printf("TEMPO DA ESTADIA:     %02d:%02d\n", patio[vaga].estadiaHora, patio[vaga].estadiaMinuto);
    printf("-----------------\n");
    printf("TOTAL A PAGAR:      R$%.2f", total_minutos*0.01);
}