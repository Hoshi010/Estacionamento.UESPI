#ifndef INTERFACE_H
#define INTERFACE_H

#include "modelos.h"

void menuInicio(estacionamento veiculos[], char nome_arquivo[]);
void menu_ADM_Cliente(int *opcaoMenu1);
void menuCliente(int *opcaoMenu2);
void menuAdm(int *opcaoMenu3);
void retornarMenu (int *opcoes);

#endif