/*define as regras de operaçoes, validaçao de placa, data/hora, entrada e saida, etc*/
#ifndef PATIO_OPERACOES_H
#define PATIO_OPERACOES_H
#include "patio_tipos.h"
#include <stdbool.h>
void zerar_vagas(vaga_t patio[]);
bool ocupar_vaga(vaga_t patio[], int numero_vaga, const char *placa, int hora, int minuto);
int buscar_placa(const vaga_t patio[], const char *placa);
bool calcular_permanencia(vaga_t *vaga);
double calcular_valor(const vaga_t *vaga);
bool liberar_vaga(vaga_t patio[], const char *placa, int hora_saida, int minuto_saida, vaga_t *recibo);
int contar_vagas(const vaga_t patio[], int *livres, int *ocupadas);
#endif 