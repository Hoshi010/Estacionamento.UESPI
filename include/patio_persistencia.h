/*define status do arquivo e logica do estado atual, e historico alem de tratar arquivo inexistente*/

#ifndef PATIO_PERSISTENCIA_H
#define PATIO_PERSISTENCIA_H
#include "patio_tipos.h" //incluido para esse codigo reconhecer a struct estacionamento

int salvarDados(const char nome_arquivo[], patio_estacionamento_t veiculos[], const int quantidade);
int carregarDados(const char nome_arquivo[], patio_estacionamento_t veiculo[], const int maximo, int *quantidade);
int atualizarDados(const char nome_arquivo[], patio_estacionamento_t dado_antigo, patio_estacionamento_t dado_novo);
#endif