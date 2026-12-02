/*define constantes,enums e structs*/
#ifndef PATIO_TIPOS_H
#define PATIO_TIPOS_H 
#define TOTAL_VAGAS 30
#define TAM_PLACA 8
#define TARIFA_HORA 5.0
#define COBRANCA_MINIMA 3.0
#define TOLERANCIA_MINUTOS 10

typedef enum { LIVRE = 0, OCUPADA = 1 } status_vaga_t;

typedef struct {
    int numero;
    char placa[TAM_PLACA];
    int entrada_hora;
    int entrada_minuto;
    int saida_hora;
    int saida_minuto;
    int estadia_horas;
    int estadia_minutos;
    double valor_pago;
    status_vaga_t status;
} vaga_t;

#endif