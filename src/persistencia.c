/*implementa e expoe funçoes de carregar e salvar arquivos com tratamento de falhas*/
#include <stdio.h>
#include <string.h>
#include "patio_persistencia.h"

/**
 * @brief Salva os dados em um arquivo repassado da sua escolha.
 * @param nome_arquivo é a string do nome do arquivo em que os dados serão salvos;
 * @param veiculos é um vetor de structs que contem os dados que serão salvos;
 * @param quantidade é a quantidade de veiculos que deverão ser salvo;
 * @return Retorna 0 se a função funcionar e 1 caso não.
 */
int salvarDados(const char nome_arquivo[], patio_estacionamento_t veiculos[], const int quantidade) {
    /* LÓGICA: abre um arquivo (se ele não existir, cria um) e escreve dentro dele as informações repassadas */
    FILE *vagas = fopen(nome_arquivo, "w"); //declara uma variavel para o arquivo e abre ele no modo escrita
    if (vagas == NULL || veiculos == NULL || quantidade < 0) {
        if (vagas != NULL) fclose(vagas);
        printf("ERRO 009: erro ao abrir o arquivo %s.\n", nome_arquivo ? nome_arquivo : "");
        return 1; //retorna 1 se deu errado e para a funcao
    }
    for (int i = 0; i < quantidade; i++) { //se abrir o arquivo deu certo, o for le cada um dos elementos do vetor veiculos
        const patio_estacionamento_t *p = &veiculos[i];
        fprintf(vagas, "PATIO;%d;%d;%d\n", p->total_vagas_ocupadas, p->total_historico, p->prox_codigo);
        for (int v = 0; v < MAXIMO_DE_VAGAS; v++) {
            const vaga_estacionamento *vg = &p->vagas[v];
            fprintf(vagas, "VAGA;%d;%d;%s;%d;%s;%lld\n", vg->numero, (int)vg->estado,
                    vg->placa[0] ? vg->placa : "-", (int)vg->tipo,
                    vg->hora_entrada[0] ? vg->hora_entrada : "-", (long long)vg->hora_entrada_t); //os dados são separados por ;
        }
        for (int h = 0; h < p->total_historico && h < MAX_HISTORICO; h++) {
            const evento_historico_t *ev = &p->historico[h];
            fprintf(vagas, "HIST;%d;%d;%s;%d;%s;%s;%d;%.2f\n", ev->cod_movimento, ev->numero_vaga,
                    ev->placa[0] ? ev->placa : "-", (int)ev->tipo,
                    ev->hora_entrada[0] ? ev->hora_entrada : "-",
                    ev->hora_saida[0] ? ev->hora_saida : "-", ev->minutos_permanencia, ev->valor_pago); //os dados são separados por ;
        }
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
int carregarDados(const char nome_arquivo[], patio_estacionamento_t veiculo[], const int maximo, int *quantidade) {
    /* LÓGICA: Abre o arquivo repassado e armazena as informações de cada linha numa variável linha usando um while. Como cada linha do
    arquivo original tem todas as informações de apenas uma variável do tipo estacionamento, separadas apenas por ;, cada variável linha
    vai ficar X;X;X;X;X\n no fgets. Como \n vem junto, eu trato a variável primeiro para retirá-lo e depois uso um sscanf e uma % especifica
    para colocar todos os dados nas variáveis certas :) */
    FILE *vagas = fopen(nome_arquivo, "r");
    if (vagas == NULL) {
        printf("ERRO 009: erro ao abrir o arquivo %s.\n", nome_arquivo);
        return 1;
    }
    int i = 0;
    char linha[512];
    while (i < maximo && fgets(linha, sizeof(linha), vagas) != NULL) {
        linha[strcspn(linha, "\r\n")] = '\0'; //troco o '\n' do final de cada linha por \0
        if (linha[0] == '\0') continue;
        int ocup = 0, hist = 0, prox = 1;
        if (sscanf(linha, "PATIO;%d;%d;%d", &ocup, &hist, &prox) != 3 || hist < 0 || hist > MAX_HISTORICO) {
            printf("ERRO 005: variáveis não foram lidas.\n"); fclose(vagas); return 1;
        }
        memset(&veiculo[i], 0, sizeof(patio_estacionamento_t));
        veiculo[i].total_vagas_ocupadas = ocup; veiculo[i].prox_codigo = prox;
        for (int v = 0; v < MAXIMO_DE_VAGAS; v++) {
            char pl[TAMANHO_PLACA], he[TAM_DATA_HORA]; int num, est, tp; long long ts;
            if (!fgets(linha, sizeof(linha), vagas) ||
                sscanf(linha, "VAGA;%d;%d;%7[^;];%d;%19[^;];%lld", &num, &est, pl, &tp, he, &ts) != 6) {
                printf("ERRO 005: variáveis não foram lidas.\n"); fclose(vagas); return 1;
            }
            vaga_estacionamento *vg = &veiculo[i].vagas[v];
            vg->numero = num; vg->estado = (estado_vaga_t)est; vg->tipo = (tipo_veiculo_t)tp; vg->hora_entrada_t = (time_t)ts;
            snprintf(vg->placa, TAMANHO_PLACA, "%s", strcmp(pl, "-") == 0 ? "" : pl);
            snprintf(vg->hora_entrada, TAM_DATA_HORA, "%s", strcmp(he, "-") == 0 ? "" : he);
        }
        for (int h = 0; h < hist; h++) {
            evento_historico_t ev; memset(&ev, 0, sizeof(ev));
            char pl[TAMANHO_PLACA], he[TAM_DATA_HORA], hs[TAM_DATA_HORA]; int tp;
            if (!fgets(linha, sizeof(linha), vagas) ||
                sscanf(linha, "HIST;%d;%d;%7[^;];%d;%19[^;];%19[^;];%d;%lf",
                       &ev.cod_movimento, &ev.numero_vaga, pl, &tp, he, hs, &ev.minutos_permanencia, &ev.valor_pago) != 8) {
                printf("ERRO 005: variáveis não foram lidas.\n"); fclose(vagas); return 1;
            }
            ev.tipo = (tipo_veiculo_t)tp;
            snprintf(ev.placa, TAMANHO_PLACA, "%s", strcmp(pl, "-") == 0 ? "" : pl);
            snprintf(ev.hora_entrada, TAM_DATA_HORA, "%s", strcmp(he, "-") == 0 ? "" : he);
            snprintf(ev.hora_saida, TAM_DATA_HORA, "%s", strcmp(hs, "-") == 0 ? "" : hs);
            veiculo[i].historico[veiculo[i].total_historico++] = ev; //adiciona 1 a cada variável lida
        }
        i++;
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
int atualizarDados(const char nome_arquivo[], patio_estacionamento_t dado_antigo, patio_estacionamento_t dado_novo) {
    /* LÓGICA: eu crio um arquivo temporário vagas_temp e vou copiando todas informações do arquivo original vagas nesse arquivo temporário.
       A cada informação copiada, eu verifico se ela é igual a variável dado antigo (que foi repassada pelo usuário), ou seja, checo se
       essa é a variável que o usuário quer mudar o valor (ou deletar). Se for, eu mudo ela pelos dados da variável dado_novo. Após
       isso, excluo o arquivo vagas e renomeio o arquivo vagas_temp com o nome do original e ele vira o novo arquivo original :D */
    patio_estacionamento_t lista[MAXIMO_DE_VAGAS];
    int qtd = 0, encontrou = 0, novo_qtd = 0;
    patio_estacionamento_t atualizada[MAXIMO_DE_VAGAS];
    if (carregarDados(nome_arquivo, lista, MAXIMO_DE_VAGAS, &qtd) != 0) return 1;
    for (int i = 0; i < qtd; i++) {
        bool igual = (lista[i].total_vagas_ocupadas == dado_antigo.total_vagas_ocupadas &&
                      lista[i].total_historico == dado_antigo.total_historico &&
                      lista[i].prox_codigo == dado_antigo.prox_codigo);
        for (int v = 0; igual && v < MAXIMO_DE_VAGAS; v++) {
            igual = (lista[i].vagas[v].numero == dado_antigo.vagas[v].numero &&
                     lista[i].vagas[v].estado == dado_antigo.vagas[v].estado &&
                     strcmp(lista[i].vagas[v].placa, dado_antigo.vagas[v].placa) == 0 &&
                     lista[i].vagas[v].tipo == dado_antigo.vagas[v].tipo &&
                     strcmp(lista[i].vagas[v].hora_entrada, dado_antigo.vagas[v].hora_entrada) == 0 &&
                     lista[i].vagas[v].hora_entrada_t == dado_antigo.vagas[v].hora_entrada_t);
        }
        if (igual) {
            encontrou = 1;
            if (!(dado_novo.total_vagas_ocupadas == 0 && dado_novo.total_historico == 0 && dado_novo.prox_codigo == 0)) { //caso não queira deletar
                atualizada[novo_qtd++] = dado_novo; //copia para o arquivo temporário com os dados atualizados repassados pelo usuário
            }
        } else {
            atualizada[novo_qtd++] = lista[i]; //copia a linha para o arquivo temporário
        }
    }
    if (!encontrou) { printf("ERRO 006: dado não encontrado no arquivo %s.\n", nome_arquivo); return 1; }
    if (salvarDados("data/temp.csv", atualizada, novo_qtd) != 0) return 1;
    if (remove(nome_arquivo) != 0) { printf("ERRO 008: erro ao excluir arquivo %s.\n", nome_arquivo); return 1; } //exclui arquivo original
    if (rename("data/temp.csv", nome_arquivo) != 0) { printf("ERRO 007: erro ao renomear arquivo data/temp.csv\n"); return 1; } //transforma arquivo copia em arquivo original
    return 0;
}