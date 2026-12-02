/*implementa e expoe as funçoes de dominio e controle de vagas e ou tarifas (operacoes.h e tipos.h)*/
#include "patio_operacoes.h"
#include <ctype.h>
#include <stdio.h>
#include <string.h>

static void padronizar_placa(char *destino, const char *origem) {
    int j = 0;
    for (int i = 0; origem[i] != '\0' && j < TAM_PLACA - 1; i++) {
        if (origem[i] != '-' && origem[i] != ' ') {
            destino[j++] = (char)toupper((unsigned char)origem[i]);
        }
    }
    destino[j] = '\0';
}

void zerar_vagas(vaga_t patio[]) {
    for (int i = 0; i < TOTAL_VAGAS; i++) {
        patio[i].numero = i + 1;
        patio[i].placa[0] = '\0';
        patio[i].entrada_hora = 0;
        patio[i].entrada_minuto = 0;
        patio[i].saida_hora = 0;
        patio[i].saida_minuto = 0;
        patio[i].estadia_horas = 0;
        patio[i].estadia_minutos = 0;
        patio[i].valor_pago = 0.0;
        patio[i].status = LIVRE;
    }
}

int buscar_placa(const vaga_t patio[], const char *placa) {
    char alvo[TAM_PLACA];
    padronizar_placa(alvo, placa);

    for (int i = 0; i < TOTAL_VAGAS; i++) {
        if (patio[i].status == OCUPADA && strcmp(patio[i].placa, alvo) == 0) {
            return i;
        }
    }
    return -1;
}

bool ocupar_vaga(vaga_t patio[], int numero_vaga, const char *placa, int hora, int minuto) {
    int idx = numero_vaga - 1;

    if (idx < 0 || idx >= TOTAL_VAGAS) {
        return false;
    }
    if (patio[idx].status == OCUPADA) {
        return false;
    }
    if (hora < 0 || hora > 23 || minuto < 0 || minuto > 59) {
        return false;
    }
    if (buscar_placa(patio, placa) != -1) {
        return false;
    }

    padronizar_placa(patio[idx].placa, placa);
    if (strlen(patio[idx].placa) != 7) {
        patio[idx].placa[0] = '\0';
        return false;
    }

    patio[idx].entrada_hora = hora;
    patio[idx].entrada_minuto = minuto;
    patio[idx].saida_hora = 0;
    patio[idx].saida_minuto = 0;
    patio[idx].estadia_horas = 0;
    patio[idx].estadia_minutos = 0;
    patio[idx].valor_pago = 0.0;
    patio[idx].status = OCUPADA;

    return true;
}

bool calcular_permanencia(vaga_t *vaga) {
    int total_entrada = (vaga->entrada_hora * 60) + vaga->entrada_minuto;
    int total_saida = (vaga->saida_hora * 60) + vaga->saida_minuto;

    if (total_saida < total_entrada) {
        return false;
    }

    int diff = total_saida - total_entrada;
    vaga->estadia_horas = diff / 60;
    vaga->estadia_minutos = diff % 60;
    return true;
}

double calcular_valor(const vaga_t *vaga) {
    int total_minutos = (vaga->estadia_horas * 60) + vaga->estadia_minutos;

    if (total_minutos <= TOLERANCIA_MINUTOS) {
        return 0.0;
    }

    int horas_cobradas = (total_minutos + 59) / 60;
    double total = horas_cobradas * TARIFA_HORA;
    return (total < COBRANCA_MINIMA) ? COBRANCA_MINIMA : total;
}

bool liberar_vaga(vaga_t patio[], const char *placa, int hora_saida, int minuto_saida, vaga_t *recibo) {
    if (hora_saida < 0 || hora_saida > 23 || minuto_saida < 0 || minuto_saida > 59) {
        return false;
    }

    int idx = buscar_placa(patio, placa);
    if (idx == -1) {
        return false;
    }

    patio[idx].saida_hora = hora_saida;
    patio[idx].saida_minuto = minuto_saida;

    if (!calcular_permanencia(&patio[idx])) {
        return false;
    }

    patio[idx].valor_pago = calcular_valor(&patio[idx]);

    if (recibo != NULL) {
        *recibo = patio[idx];
    }

    patio[idx].placa[0] = '\0';
    patio[idx].entrada_hora = 0;
    patio[idx].entrada_minuto = 0;
    patio[idx].saida_hora = 0;
    patio[idx].saida_minuto = 0;
    patio[idx].estadia_horas = 0;
    patio[idx].estadia_minutos = 0;
    patio[idx].valor_pago = 0.0;
    patio[idx].status = LIVRE;

    return true;
}

int contar_vagas(const vaga_t patio[], int *livres, int *ocupadas) {
    int qtd_livres = 0;

    for (int i = 0; i < TOTAL_VAGAS; i++) {
        if (patio[i].status == LIVRE) {
            qtd_livres++;
        }
    }

    if (livres != NULL) {
        *livres = qtd_livres;
    }
    if (ocupadas != NULL) {
        *ocupadas = TOTAL_VAGAS - qtd_livres;
    }

    return qtd_livres;
}