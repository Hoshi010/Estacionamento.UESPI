#ifndef MODELOS_H
#define MODELOS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define VERMELHO "\x1b[31m"
#define VERDE "\x1b[32m"
#define RESET "\x1b[0m"

#define totalVagas 30

typedef struct
{
    int codigo;
    int placaNum;
    char placaLet[4];
    int entradaHora;
    int entradaMinuto;
    int saidaHora;
    int saidaMinuto;
    int status;
    int estadiaHora;
    int estadiaMinuto;
} estacionamento;

#endif