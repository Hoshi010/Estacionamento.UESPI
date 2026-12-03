#ifndef ARQUIVO_H
#define ARQUIVO_H

#include "modelos.h" 

int carregarDados(const char nome_arquivo[], estacionamento veiculo[totalVagas], int mensagem);
void salvarDados(char nome_arq[14], estacionamento veiculo);

#endif