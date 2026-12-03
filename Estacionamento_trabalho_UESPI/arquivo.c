#include "modelos.h"
#include "dominio.h"
#include "interface.h"
#include  "arquivo.h"

/**
 * @brief Carrega os dados de um arquivo e os organiza em um vetor do tipo estacionamento.
 * @param nome_arquivo é o arquivo onde estão as informações que serão lidas;
 * @param veiculo[] é o vetor do tipo estacionamento que serão armazenadas as informações;
 * @param mensagem indica 1 se quer exibir mensagem de erro/sucesso e 0 se não
 */
int carregarDados(const char nome_arquivo[], estacionamento veiculo[totalVagas], int mensagem) {
    /* LÓGICA: Abre o arquivo repassado e lê linha por linha. A cada leitura, verifica se já leu as vagas até o while retornar NULL, se não tiver lido, 
    formata e armazena os valores da linha para a struct estacionamento. Se não tiver mais dados no arquivo, interrompe a função e 
    passa a quantidade de variáveis lidas pro ponteiro quantidade. :) */
    int codigo, placaNum, entradaHora, entradaMinuto, saidaHora, saidaMinuto, status, estadiaHora, estadiaMinuto;
    char placaLet[4];

    FILE *todas_vagas = fopen(nome_arquivo, "r");
    if (todas_vagas == NULL) {
        if (mensagem == 1) {
            printf(VERMELHO "\n\tERRO: arquivo não existe. %s." RESET, nome_arquivo);
        }

    return 1; //retorna 1 indicando que o arquivo não existe

    } else {
        if (mensagem == 1) {
            printf(VERDE "\n\tArquivo %s encontrado." RESET, nome_arquivo);
        }
    }

    int i = 0; //contador
    char linha[512];
    while (fgets(linha, sizeof(linha), todas_vagas) != NULL) {
        linha[strcspn(linha, "\r\n")] = '\0'; //serve para trocar o '\n' do final de cada linha por \0
        if (linha[0] == '\0') continue; //serve para pular linhas em branco do documento

        //if para armazenar os dados do documento na struct
        if ((sscanf(linha, "%d;%3s-%d;%d:%d;%d:%d;%d;%d:%d", &codigo, placaLet, &placaNum, &entradaHora, 
            &entradaMinuto, &saidaHora, &saidaMinuto, &status, &estadiaHora, &estadiaMinuto)) != 10) {
            if (mensagem == 1) printf(VERMELHO "\n\tERRO: falha ao ler vaga número %d. Apenas %d vagas foram lidas corretamente." RESET, i+1, i);
            
            fclose(todas_vagas); //fecha arquivo
            return 2; //retorna 2 indicando que deu erro na leitura
        }
        
        if (status == 1) {
            estacionamento v = {codigo, placaNum, "", entradaHora, entradaMinuto, saidaHora, saidaMinuto, status, estadiaHora, estadiaMinuto};
            strcpy(v.placaLet, placaLet);
            veiculo[codigo-1] = v;
            i++; //acrescento 1 a i para cada vaga que foi lida corretamente
        }
    }

    //essa parte é para o caso já acabaram os dados do arquivo
    if (mensagem == 1) {
        printf(VERDE "\n\t%d vagas foram lidas corretamente." RESET, i);
    }
    
    fclose(todas_vagas);

    return 0;
}

void escreverLinha(FILE *arq, estacionamento v)
{
    fprintf(arq, "%d;%s-%04d;%02d:%02d;%02d:%02d;%d;%02d:%02d\n",
            v.codigo, v.placaLet, v.placaNum,
            v.entradaHora, v.entradaMinuto,
            v.saidaHora, v.saidaMinuto,
            v.status, v.estadiaHora, v.estadiaMinuto);
}

void salvarDados(char nome_arq[14], estacionamento veiculo) 
{   

    char linha[501], placaLet[4];
    int hora, min, placaNum, status, atualizado = 0;
    FILE *temp = fopen("arquivo_temporario.txt", "w"); 
    if (temp == NULL) {
        return;
    }

    FILE *arq = fopen(nome_arq, "r");
    if (arq != NULL) {

        while (fgets(linha, sizeof(linha), arq) != NULL) {
            if (sscanf(linha, "%*d;%3s-%d;%d:%d;%*d:%*d;%d", placaLet, &placaNum, &hora, &min, &status) == 5 && strcmp(placaLet, veiculo.placaLet) == 0
                && placaNum == veiculo.placaNum && hora == veiculo.entradaHora && min == veiculo.entradaMinuto && 
                status == 1) {
                    escreverLinha(temp, veiculo);
                    atualizado = 1;
            } else {
                    fputs(linha, temp);
            } 
        }
    
        fclose(arq);
    }
        if (atualizado == 0) {
            escreverLinha(temp, veiculo);
        }

        fclose(temp);
        remove(nome_arq);
        rename("arquivo_temporario.txt", nome_arq);
}