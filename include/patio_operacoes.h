/*define as regras de operaçoes, validaçao de placa, data/hora, entrada e saida, etc*/
#ifndef PATIO_OPERACOES_H
#define PATIO_OPERACOES_H
#include "patio_tipos.h"
typedef enum{
    RES_OK=0,
    RES_LOTADO,
    RES_VAGA_INVALIDA,
    RES_VAGA_OCUPADA,
    RES_VAGA_LIVRE,
    RES_PLACA_DUPLICADA,
    RES_PLACA_INEXISTENTE,
    RES_DADO_INVALIDO,
    RES_SAIDA_ANTERIOR_A_ENTRADA,
    RES_HISTORICO_CHEIO,
}resultado_operacao_t;
const char *rotulo_veiculo(tipo_veiculo_t tipo);
const char *msg_resultado_operacao(resultado_operacao_t res);
void prepara_patio(patio_estacionamento_t *patio);
bool valida_placa(const char *placa);
void normaliza_placa(char *placa);
bool converte_data_hora(const char *data_hora_str, struct tm *data_hora_tm);
const vaga_estacionamento *busca_vaga_por_placa(const patio_estacionamento_t *patio, const char *placa);
resultado_operacao_t calcula_tarifa(tipo_veiculo_t tipo, time_t entrada, time_t saida, int *minutos_permanencia, double *valor_pago); 
resultado_operacao_t registra_entrada(patio_estacionamento_t *patio, const char *placa, tipo_veiculo_t tipo, const char *hora_entrada, int vaga_solicitada, int *vaga_atribuida);
resultado_operacao_t registra_saida(patio_estacionamento_t *patio, const char *placa, const char *hora_saida, evento_historico_t *recibo);
void consolidar_financeiro(const patio_estacionamento_t *patio, const char *data_inicio, const char *data_fim, double *total_arrecadado, double por_tipo[4]);
#endif 