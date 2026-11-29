/*define status do arquivo e logica do estado atual, e historico alem de tratar arquivo inexistente*/

#ifndef PATIO_ERSISTENCIA_H
#define PATIO_PERSISTENCIA_H
#include "patio_tipos.h" //incluido para esse codigo reconhecer a struct estacionamento

int salvarDados(const char nome_arquivo[], estacionamento veiculos[], const int quantidade);
int carregarDados(const char nome_arquivo[], estacionamento veiculo[], const int maximo, int *quantidade);
int atualizarDados(const char nome_arquivo[], estacionamento dado_antigo, estacionamento dado_novo);

#endif