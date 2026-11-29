/*implementa e expoe funçoes de carregar e salvar arquivos com tratamento de falhas*/
#include <stdio.h>
#include <string.h>
#include "patio_persistencia.h"

/**
 * @brief Salva os dados em um arquivo repassado da sua escolha.
 * @param norme_arquivo é a string do nome do arquivo em que os dados serão salvos;
 * @param veiculos é um vetor de structs que contem os dados que serão salvos;
 * @param quantidade é a quantidade de veiculos que deverão ser salvo;
 * @return Retorna 0 se a função funcionar e 1 caso não.
 */
int salvarDados(const char nome_arquivo[], estacionamento veiculos[], const int quantidade) {
    /* LÓGICA: abre um arquivo (se ele não existir, cria um) e escreve dentro dele as informações repassadas 
    */

    FILE *vagas = fopen(nome_arquivo, "w"); //declara uma variavel para o arquivo e abre ele no modo escrita
    if (vagas == NULL) { //verifica se o arquivo foi aberto corretamente
        printf("ERRO 009: erro ao abrir o arquivo %s.", nome_arquivo); //imprime o tipo de erro
        return 1; //retorna 0 se deu errado e para a funcao
    }

    for (int i = 0; i < quantidade; i++) { //se abrir o arquivo deu certo, o for le cada um dos elementos do vetor veiculos
        fprintf(vagas, "%d;%s;%d;%d;%d\n", veiculos[i].placa, veiculos[i].modelo, veiculos[i].entradaSegundos, veiculos[i].saidaSegundos, veiculos[i].posicao);
        //os dados são separados por ;
    }

    fclose(vagas);
    return 0; //retorna 0 caso a função funcione corretamente e 1 caso não
}


/**
 * @brief Carrega os dados de um arquivo e os organiza em um vetor do tipo estacionamento.
 * @param nome_arquivo é o arquivo onde estão as informações que serão lidas;
 * @param veiculo[] é o vetor do tipo estacionamento que serão armazenadas as informações;
 * @param maximo é a quantidade máxima de variáveis do tipo estacionamento que podem ser lidas;
 * @param quantidade é um ponteiro que armazenará a quantidade de dados lidos. 
 */
int carregarDados(const char nome_arquivo[], estacionamento veiculo[], const int maximo, int *quantidade) {
    /* LÓGICA: Abre o arquivo repassado e armazena as informações de cada linha numa variável linha usando um while. Como cada linha do 
    arquivo original tem todas as informações de apenas uma variável do tipo estacionamento, separadas apenas por ;, cada variável linha 
    vai ficar X;X;X;X;X\n no fgets. Como \n vem junto, eu trato a variável primeiro para retirá-lo e depois uso um sscanf e uma % especifica 
    para colocar todos os dados nas variáveis certas :)
    */
    FILE *vagas = fopen(nome_arquivo, "r");
    if (vagas == NULL) {
        printf("ERRO 009: erro ao abrir o arquivo %s.", nome_arquivo);
        return 1;
    }

    int i = 0;
    char linha[301];
    while (i < maximo && fgets(linha, sizeof(linha), vagas) != NULL) {

        //como o fgets utilizado acima para de ler sempre que lê '\n', cada char linha[301] sempre vai ter o formato X;X;X;X;X\n
        //o '\n' precisa ser trocado pra evitar erros bobos futuros
        linha[strcspn(linha, "\r\n")] = '\0'; //entao troco o '\n' do final de cada linha por \0 e fica X;X;X;X;X\0

        //esse sscanf armazena os dados armazenados na linha nas suas respectivas variáveis 
        //o if == 5 verifica se todas as variáveis foram lidas
        if (sscanf(linha, "%d;%29[^;];%d;%d;%d", &veiculo[i].placa, veiculo[i].modelo, 
            &veiculo[i].entradaSegundos, &veiculo[i].saidaSegundos, &veiculo[i].posicao) == 5) {
            i++; //adicioan 1 a cada variável lida
        } else {
            printf("ERRO 005: variáveis não foram lidas.");
            fclose(vagas); //fecho o arquivo pra evitar erros bobos
            return 1;
        }
        
    }

    *quantidade = i;
    fclose(vagas);
    return 0;
}


/**
 * @brief Atualiza um dado do arquivo repassado, seja para um valor novo ou para um valor nulo (excluir). 
 * @brief Aviso: preencha todas as variáveis de estacionamento do dado_novo com '\0' ou 0 para excluir o dado.
 * @param nome_arquivo é o arquivo onde está o dado que precisa de mudança;
 * @param dado_antigo é o dado do tipo estacionamento que precisa de mudança;
 * @param dado_novo é o dado do tipo estacionamento que será colocado no lugar do dado antigo;
 */
int atualizarDados(const char nome_arquivo[], estacionamento dado_antigo, estacionamento dado_novo) {
    /* LÓGICA: eu crio um arquivo temporário vagas_temp e vou copiando todas informações do arquivo original vagas nesse arquivo temporário.
       A cada informação copiada, eu verifico se ela é igual a variável dado antigo (que foi repassada pelo usuário), ou seja, checo se
       essa é a variável que o usuário quer mudar o valor (ou deletar). Se for, eu mudo ela pelos dados da variável dado_novo. Após
       isso, excluo o arquivo vagas e renomeio o arquivo vagas_temp com o nome do original e ele vira o novo arquivo original :D    
    */

    FILE *vagas = fopen(nome_arquivo, "r"); //arquivo original
    if (vagas == NULL) {
        printf("ERRO 009: erro ao abrir o arquivo %s.", nome_arquivo);
        return 1;
    }

    FILE *vagas_temp = fopen("data/temp.csv", "w"); //arquivo temporário 
        if (vagas_temp == NULL) {
            printf("ERRO 009: erro ao abrir o arquivo %s.", nome_arquivo);
            return 1;
        }

    int encontrou = 1; //verifica se o valor antigo foi encontrado no arquivo
    char linha[301];
    while (fgets(linha, sizeof(linha), vagas) != NULL) {
        
        linha[strcspn(linha, "\r\n")] = '\0';

        int placa, entradaSegundos, saidaSegundos, posicao;
        char modelo[30];

        if (sscanf(linha, "%d;%29[^;];%d;%d;%d", &placa, modelo, &entradaSegundos, &saidaSegundos, &posicao) != 5) {
            printf("ERRO 005: variáveis não foram lidas.");
            fclose(vagas);
            fclose(vagas_temp);
            return 1;
        }

        //esse if procura o dado que precisa ser alterado está presente no arquivo repassado
        if (placa == dado_antigo.placa && strcmp(modelo, dado_antigo.modelo) == 0 && 
            entradaSegundos == dado_antigo.entradaSegundos && saidaSegundos == dado_antigo.saidaSegundos && 
            posicao == dado_antigo.posicao) {

                encontrou = 0;

                if (dado_novo.placa == 0 && dado_novo.modelo[0] == '\0' &&
                    dado_novo.entradaSegundos == 0 && dado_novo.saidaSegundos == 0 && 
                    dado_novo.posicao == 0) { //caso o usuário queira deletar

                    //não copia nada :o

                } else { //caso não queira deletar
                    fprintf(vagas_temp, "%d;%s;%d;%d;%d\n", dado_novo.placa, dado_novo.modelo, dado_novo.entradaSegundos, dado_novo.saidaSegundos, dado_novo.posicao);
                    //copia a linha para o arquivo temporário com os dados atualizados repassados pelo usuário
                }

        } else {
            fprintf(vagas_temp, "%s\n", linha); //copia a linha para o arquivo temporário
        }


    }

    fclose(vagas);
    fclose(vagas_temp);

    if (remove(nome_arquivo) != 0) { //exclui arquivo original
        printf("ERRO 008: erro ao excluir arquivo %s.", nome_arquivo);
        return 1;
    }

    if (rename("data/temp.csv", nome_arquivo) != 0) { //transforma arquivo copia em arquivo original
        printf("ERRO 007: erro ao renomear arquivo data/temp.csv");
        return 1;
    }

    if (encontrou == 1) {
        printf("ERRO 006: dado não encontrado no arquivo %s.", nome_arquivo);
        return 1;
    } else {
        return 0;
    }
}