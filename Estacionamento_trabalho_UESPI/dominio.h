#ifndef DOMINIO_H
#define DOMINIO_H

#include "modelos.h"

void lerInteiro(int *variavel, const char *formato);
int ocuparVaga(estacionamento *patio);
void localizaPlacaADM(estacionamento *patio);
void contarVagas (estacionamento *patio);
void localizaPlacaCliente (estacionamento *patio, char nome_arquivo[14]);
void estadiaValor (int vaga, estacionamento *patio);
void permanencia(int vaga, estacionamento *patio);

#endif