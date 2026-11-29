/*implementa e expoe as funçoes de dominio e controle de vagas e ou tarifas (operacoes.h e tipos.h)*/
#include "patio_operacoes.h"
#include <ctype.h>
#include <stdio.h>
#include <string.h>

const char *rotulo_veiculo(tipo_veiculo_t tipo) {
    switch (tipo) {
        case moto:
            return "Moto";
        case carro:
            return "Carro";
        case utilitario:
            return "Utilitario";
        default:
            return "Desconhecido";
    }
}

const char *msg_resultado_operacao(resultado_operacao_t res) {
    switch (res) {
        case RES_OK:
            return "Operacao concluida com sucesso.";
        case RES_LOTADO:
            return "Estacionamento lotado.";
        case RES_VAGA_INVALIDA:
            return "Numero de vaga invalido.";
        case RES_VAGA_OCUPADA:
            return "Vaga ja esta ocupada.";
        case RES_VAGA_LIVRE:
            return "Vaga esta livre.";
        case RES_PLACA_DUPLICADA:
            return "Veiculo com esta placa ja se encontra no patio.";
        case RES_PLACA_INEXISTENTE:
            return "Placa nao encontrada no patio.";
        case RES_DADO_INVALIDO:
            return "Dados invalidos.";
        case RES_SAIDA_ANTERIOR_A_ENTRADA:
            return "Horario de saida anterior ao horario de entrada.";
        case RES_HISTORICO_CHEIO:
            return "Historico de movimentacoes atingiu o limite maximo.";
        default:
            return "Status desconhecido.";
    }
}

void prepara_patio(patio_estacionamento_t *patio) {
    if (!patio) {
        return;
    }

    patio->total_vagas_ocupadas = 0;
    patio->total_historico = 0;
    patio->prox_codigo = 1;

    for (int i = 0; i < MAXIMO_DE_VAGAS; i++) {
        patio->vagas[i].numero = i + 1;
        patio->vagas[i].estado = vaga_livre;
        patio->vagas[i].placa[0] = '\0';
        patio->vagas[i].tipo = carro;
        patio->vagas[i].hora_entrada[0] = '\0';
        patio->vagas[i].hora_entrada_t = 0;
    }
}

bool valida_placa(const char *placa) {
    if (!placa) {
        return false;
    }

    char limpa[TAMANHO_PLACA];
    size_t k = 0;

    for (size_t i = 0; placa[i] != '\0'; i++) {
        if (placa[i] == '-' || placa[i] == ' ') {
            continue;
        }
        if (k >= TAMANHO_PLACA - 1) {
            return false;
        }
        limpa[k++] = (char)toupper((unsigned char)placa[i]);
    }
    limpa[k] = '\0';

    if (k != 7) {
        return false;
    }

    for (int i = 0; i < 3; i++) {
        if (!isalpha((unsigned char)limpa[i])) {
            return false;
        }
    }

    if (!isdigit((unsigned char)limpa[3])) {
        return false;
    }

    bool antigo = isdigit((unsigned char)limpa[4]) &&
                  isdigit((unsigned char)limpa[5]) &&
                  isdigit((unsigned char)limpa[6]);

    bool mercosul = isalpha((unsigned char)limpa[4]) &&
                    isdigit((unsigned char)limpa[5]) &&
                    isdigit((unsigned char)limpa[6]);

    return antigo || mercosul;
}

void normaliza_placa(char *placa) {
    if (!placa) {
        return;
    }

    size_t w = 0;
    for (size_t r = 0; placa[r] != '\0' && w < TAMANHO_PLACA - 1; r++) {
        if (placa[r] != '-' && placa[r] != ' ') {
            placa[w++] = (char)toupper((unsigned char)placa[r]);
        }
    }
    placa[w] = '\0';
}

bool converte_data_hora(const char *data_hora_str, struct tm *data_hora_tm) {
    if (!data_hora_str || strlen(data_hora_str) != 16) {
        return false;
    }

    int d = 0, m = 0, a = 0, h = 0, min = 0;
    if (sscanf(data_hora_str, "%2d-%2d-%4d %2d:%2d", &d, &m, &a, &h, &min) != 5) {
        return false;
    }

    if (data_hora_str[2] != '-' || data_hora_str[5] != '-' ||
        data_hora_str[10] != ' ' || data_hora_str[13] != ':') {
        return false;
    }

    if (a < 1900 || a > 2200 || m < 1 || m > 12 || d < 1 || d > 31 ||
        h < 0 || h > 23 || min < 0 || min > 59) {
        return false;
    }

    struct tm info;
    memset(&info, 0, sizeof(info));
    info.tm_year = a - 1900;
    info.tm_mon = m - 1;
    info.tm_mday = d;
    info.tm_hour = h;
    info.tm_min = min;
    info.tm_sec = 0;
    info.tm_isdst = -1;

    struct tm copia = info;
    if (mktime(&copia) == (time_t)-1) {
        return false;
    }

    if (copia.tm_year != info.tm_year ||
        copia.tm_mon != info.tm_mon ||
        copia.tm_mday != info.tm_mday ||
        copia.tm_hour != info.tm_hour ||
        copia.tm_min != info.tm_min) {
        return false;
    }

    if (data_hora_tm) {
        *data_hora_tm = info;
    }

    return true;
}

const vaga_estacionamento *busca_vaga_por_placa(const patio_estacionamento_t *patio,
                                               const char *placa) {
    if (!patio || !placa) {
        return NULL;
    }

    char alvo[TAMANHO_PLACA];
    snprintf(alvo, sizeof(alvo), "%s", placa);
    normaliza_placa(alvo);

    for (int i = 0; i < MAXIMO_DE_VAGAS; i++) {
        if (patio->vagas[i].estado == vaga_ocupada &&
            strcmp(patio->vagas[i].placa, alvo) == 0) {
            return &patio->vagas[i];
        }
    }

    return NULL;
}

resultado_operacao_t calcula_tarifa(tipo_veiculo_t tipo,
                                    time_t entrada,
                                    time_t saida,
                                    int *minutos_permanencia,
                                    double *valor_pago) {
    if (saida < entrada) {
        return RES_SAIDA_ANTERIOR_A_ENTRADA;
    }

    double seg = difftime(saida, entrada);
    int minutos = (int)(seg / 60.0);
    if (minutos < 0) {
        minutos = 0;
    }

    double tarifa_hora = TARIFA_CARRO;
    switch (tipo) {
        case moto:
            tarifa_hora = TARIFA_MOTO;
            break;
        case carro:
            tarifa_hora = TARIFA_CARRO;
            break;
        case utilitario:
            tarifa_hora = TARIFA_UTILITARIO;
            break;
        default:
            return RES_DADO_INVALIDO;
    }

    double valor = 0.0;
    if (minutos > TOLERANCIA_MINUTOS) {
        int horas = (minutos + 59) / 60;
        valor = (double)horas * tarifa_hora;
        if (valor < COBRANCA_MINIMA) {
            valor = COBRANCA_MINIMA;
        }
    }

    if (minutos_permanencia) {
        *minutos_permanencia = minutos;
    }
    if (valor_pago) {
        *valor_pago = valor;
    }

    return RES_OK;
}
/* Regista a entrada de um veículo no pátio, validando placa, categoria,
 * data/hora, lotação, duplicidade de placa e disponibilidade da vaga.
 * Devolve o número da vaga atribuída por referência em vaga_atribuida. */
resultado_operacao_t registra_entrada(patio_estacionamento_t *patio,
                                      const char *placa,
                                      tipo_veiculo_t tipo,
                                      const char *hora_entrada,
                                      int vaga_solicitada,
                                      int *vaga_atribuida) {
    if (!patio || !placa || !hora_entrada) {
        return RES_DADO_INVALIDO;
    }

    if (!valida_placa(placa)) {
        return RES_DADO_INVALIDO;
    }

    if (tipo != moto && tipo != carro && tipo != utilitario) {
        return RES_DADO_INVALIDO;
    }

    struct tm tm_ent;
    if (!converte_data_hora(hora_entrada, &tm_ent)) {
        return RES_DADO_INVALIDO;
    }
    time_t ts_entrada = mktime(&tm_ent);
    if (ts_entrada == (time_t)-1) {
        return RES_DADO_INVALIDO;
    }

    if (patio->total_vagas_ocupadas >= MAXIMO_DE_VAGAS) {
        return RES_LOTADO;
    }

    if (busca_vaga_por_placa(patio, placa) != NULL) {
        return RES_PLACA_DUPLICADA;
    }

    int idx = -1;
    if (vaga_solicitada > 0) {
        if (vaga_solicitada > MAXIMO_DE_VAGAS) {
            return RES_VAGA_INVALIDA;
        }
        idx = vaga_solicitada - 1;
        if (patio->vagas[idx].estado == vaga_ocupada) {
            return RES_VAGA_OCUPADA;
        }
    } else {
        for (int i = 0; i < MAXIMO_DE_VAGAS; i++) {
            if (patio->vagas[i].estado == vaga_livre) {
                idx = i;
                break;
            }
        }
        if (idx == -1) {
            return RES_LOTADO;
        }
    }

    vaga_estacionamento *v = &patio->vagas[idx];
    v->estado = vaga_ocupada;
    snprintf(v->placa, sizeof(v->placa), "%s", placa);
    normaliza_placa(v->placa);
    v->tipo = tipo;
    snprintf(v->hora_entrada, sizeof(v->hora_entrada), "%s", hora_entrada);
    v->hora_entrada_t = ts_entrada;

    patio->total_vagas_ocupadas++;

    if (vaga_atribuida) {
        *vaga_atribuida = v->numero;
    }

    return RES_OK;
}
/* Regista a saída de um veículo a partir da placa e da hora de saída,
 * calcula a permanência e o valor devido, guarda o evento no histórico,
 * devolve o recibo por referência e liberta a vaga ocupada. */
resultado_operacao_t registra_saida(patio_estacionamento_t *patio,
                                    const char *placa,
                                    const char *hora_saida,
                                    evento_historico_t *recibo) {
    if (!patio || !placa || !hora_saida) {
        return RES_DADO_INVALIDO;
    }

    if (!valida_placa(placa)) {
        return RES_DADO_INVALIDO;
    }

    struct tm tm_sai;
    if (!converte_data_hora(hora_saida, &tm_sai)) {
        return RES_DADO_INVALIDO;
    }
    time_t ts_saida = mktime(&tm_sai);
    if (ts_saida == (time_t)-1) {
        return RES_DADO_INVALIDO;
    }

    char alvo[TAMANHO_PLACA];
    snprintf(alvo, sizeof(alvo), "%s", placa);
    normaliza_placa(alvo);

    int idx = -1;
    for (int i = 0; i < MAXIMO_DE_VAGAS; i++) {
        if (patio->vagas[i].estado == vaga_ocupada &&
            strcmp(patio->vagas[i].placa, alvo) == 0) {
            idx = i;
            break;
        }
    }

    if (idx == -1) {
        return RES_PLACA_INEXISTENTE;
    }

    if (patio->total_historico >= MAX_HISTORICO) {
        return RES_HISTORICO_CHEIO;
    }

    vaga_estacionamento *v = &patio->vagas[idx];
    int minutos = 0;
    double valor = 0.0;

    resultado_operacao_t res = calcula_tarifa(v->tipo,
                                              v->hora_entrada_t,
                                              ts_saida,
                                              &minutos,
                                              &valor);
    if (res != RES_OK) {
        return res;
    }

    evento_historico_t ev;
    memset(&ev, 0, sizeof(ev));
    ev.cod_movimento = patio->prox_codigo++;
    ev.numero_vaga = v->numero;
    snprintf(ev.placa, sizeof(ev.placa), "%s", v->placa);
    ev.tipo = v->tipo;
    snprintf(ev.hora_entrada, sizeof(ev.hora_entrada), "%s", v->hora_entrada);
    snprintf(ev.hora_saida, sizeof(ev.hora_saida), "%s", hora_saida);
    ev.minutos_permanencia = minutos;
    ev.valor_pago = valor;

    patio->historico[patio->total_historico++] = ev;

    if (recibo) {
        *recibo = ev;
    }

    v->estado = vaga_livre;
    v->placa[0] = '\0';
    v->hora_entrada[0] = '\0';
    v->hora_entrada_t = 0;
    if (patio->total_vagas_ocupadas > 0) {
        patio->total_vagas_ocupadas--;
    }

    return RES_OK;
}
/* Calcula o total arrecadado e o subtotal por categoria de veículo com base
 * no histórico, aplicando filtro opcional por intervalo de datas (início e fim)
 * e devolvendo os resultados por referência nos parâmetros de saída. */
void consolidar_financeiro(const patio_estacionamento_t *patio,
                           const char *data_inicio,
                           const char *data_fim,
                           double *total_arrecadado,
                           double por_tipo[4]) {
    double total = 0.0;
    double acum_tipo[4] = {0.0, 0.0, 0.0, 0.0};

    int di = 0, mi = 0, ai = 0;
    int df = 0, mf = 0, af = 0;
    bool tem_ini = (data_inicio && sscanf(data_inicio, "%2d-%2d-%4d", &di, &mi, &ai) == 3);
    bool tem_fim = (data_fim && sscanf(data_fim, "%2d-%2d-%4d", &df, &mf, &af) == 3);
    long chave_ini = tem_ini ? ((long)ai * 10000L + (long)mi * 100L + (long)di) : 0L;
    long chave_fim = tem_fim ? ((long)af * 10000L + (long)mf * 100L + (long)df) : 0L;

    if (patio) {
        for (int i = 0; i < patio->total_historico; i++) {
            const evento_historico_t *ev = &patio->historico[i];

            if (tem_ini || tem_fim) {
                int ds = 0, ms = 0, as = 0;
                if (sscanf(ev->hora_saida, "%2d-%2d-%4d", &ds, &ms, &as) != 3) {
                    continue;
                }
                long chave_saida = (long)as * 10000L + (long)ms * 100L + (long)ds;
                if (tem_ini && chave_saida < chave_ini) {
                    continue;
                }
                if (tem_fim && chave_saida > chave_fim) {
                    continue;
                }
            }

            total += ev->valor_pago;
            if (ev->tipo >= moto && ev->tipo <= utilitario) {
                acum_tipo[ev->tipo] += ev->valor_pago;
            }
        }
    }

    if (total_arrecadado) {
        *total_arrecadado = total;
    }

    if (por_tipo) {
        for (int t = 0; t < 4; t++) {
            por_tipo[t] = acum_tipo[t];
        }
    }
}