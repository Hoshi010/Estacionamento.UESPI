/*define constantes,enums e structs*/
#ifndef PATIO_TIPOS_H
#define PATIO_TIPOS_H 
#include <stdbool.h>
#include <stddef.h>
#include <time.h>
/*limites e constantes*/
#define MAXIMO_DE_VAGAS 30
#define MAX_HISTORICO 100
#define TAMANHO_PLACA 8
#define TAM_DATA_HORA 20 /* formato esperado: "DD-MM-AAAA HH:MM"*/
/*tarifas p/hora */
#define TARIFA_CARRO 5.0
#define TARIFA_MOTO 3.0
#define TARIFA_UTILITARIO 7.0
#define COBRANCA_MINIMA 3.0
#define TOLERANCIA_MINUTOS 10
typedef enum{
    moto=1,
    carro=2,    
    utilitario=3
} tipo_veiculo_t;   
typedef enum{
    vaga_livre=0,
    vaga_ocupada=1
}estado_vaga_t;
typedef struct{
    int numero; /*numero da vaga*/
    estado_vaga_t estado; 
    char placa[TAMANHO_PLACA];
    tipo_veiculo_t tipo;
    char hora_entrada[TAM_DATA_HORA];
    time_t hora_entrada_t; /*hora de entrada em formato time_t*/
}vaga_estacionamento;
typedef struct{
    int cod_movimento;
    int numero_vaga;
    char placa[TAMANHO_PLACA];
    tipo_veiculo_t tipo;
    char hora_entrada[TAM_DATA_HORA];
    char hora_saida[TAM_DATA_HORA];
    int minutos_permanencia;
    double valor_pago;
}evento_historico_t;
typedef struct{
    vaga_estacionamento vagas[MAXIMO_DE_VAGAS];
    int total_vagas_ocupadas;
    evento_historico_t historico[MAX_HISTORICO];
    int total_historico;
    int prox_codigo;
}patio_estacionamento_t;
#endif