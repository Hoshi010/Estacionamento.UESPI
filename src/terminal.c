/*implementa e expoe a interaçao do usuario com o terminal (menu/ formataçao de tabelas e ou relatorios)*/
//boa sorte gatinhas!
void menu ()
{
    int opcaoUsuario, opcaoCliente, opcaoAdm;
    printf("\t[ ESTACIONAMENTO ]\n\n");
    do
    {
        printf("Selecione uma opcao:");
        printf("\n1) Cliente \n2) Administrador \n\n");
        scanf("%d", &opcaoUsuario);
        if((opcaoUsuario!=1)&&(opcaoUsuario!=2))
        {
            printf("\n\t[Opcao invalida! Tente novamente]\n\n");
        }
    }
    while((opcaoUsuario!=1)&&(opcaoUsuario!=2));

    if(opcaoUsuario==1)
    {
        //fazer uma funcao para cada opcao!!
        printf("\nOla, cliente! Deseja...\n");
        printf("1) Ocupar vaga \n2) Ver valor da estadia\n\n");
        scanf("%d", &opcaoCliente);

        if(opcaoCliente==1)
        {
            /*
            funcao "ocupar" entra aqui!
            (SOS) FALTA: codigo para preencher a vaga e registro do veiculo; a placa, modelo e posição são indicados pelo
            usuario, mas o horario deve ser preenchido usando a hora do sistema(PC);
            */
            //boa sorte gatinhas!
void menu ()
{
    int opcaoUsuario, opcaoCliente, opcaoAdm;
    printf("\t[ ESTACIONAMENTO ]\n\n");
    do
    {
        printf("Selecione uma opcao:");
        printf("\n1) Cliente \n2) Administrador \n\n");
        scanf("%d", &opcaoUsuario);
        if((opcaoUsuario!=1)&&(opcaoUsuario!=2))
        {
            printf("\n\t[Opcao invalida! Tente novamente]\n\n");
        }
    }
    while((opcaoUsuario!=1)&&(opcaoUsuario!=2));

    if(opcaoUsuario==1)
    {
        //fazer uma funcao para cada opcao!!
        printf("\nOla, cliente! Deseja...\n");
        printf("1) Ocupar vaga \n2) Ver valor da estadia\n\n");
        scanf("%d", &opcaoCliente);

        if(opcaoCliente==1)
        {
            /*
            funcao "ocupar" entra aqui!
            (SOS) FALTA: codigo para preencher a vaga e registro do veiculo; a placa, modelo e posição são indicados pelo
            usuario, mas o horario deve ser preenchido usando a hora do sistema(PC);
            */
        }
        else if(opcaoCliente==2)
        {
            /*
            /*
            tabela de preços
            até 30min = R$ 5,00
            até 1h = R$ 8,00
            até 2h = R$ 12,00
            adicional por hora ou fração a partir de 3h += R$ 2,00
*/
            funcoes de "converter tempo", "permanencia" e "estadiaValor" entram aqui!
            FALTA: eu (andressa) estou fazendo agr (26/11 - 21:11) kkkkkk

            */
        }
    }
    else if(opcaoUsuario==2)
    {
        do
        {
            //fazer uma funcao para cada opcao!!
            printf("\n1) Procurar veiculo \n2) Estado das vagas \n3) Relatorio de movimentacao e rendimento\n\n");
            scanf("%d", &opcaoAdm);
            switch(opcaoAdm)
            {
            case 1:
                /*
                FALTA: funcao para procurar veiculo através da placa; deve mostrar a vaga ocupada pelo veículo, ou não, caso
                ele não esteja no estacionamento, nesse caso deve haver um aviso
                */
                break;
            case 2:
                /*
                FALTA: funcao pra contar a quantidade de vagas livres (0) e vagas ocupadas (1); situacoes especiais
                (estacionamento cheio ou vazio) devem ter aviso separado
                */
                break;
            case 3:
                /*
                (SOS) FALTA: manter num arquivo à parte, todos os registros de todos os veiculos que circularam no estacionamento
                num determinado periodo; o nosso codigo deve acessar esse arquivo e mostrar as informacoes do periodo indicado pelo
                usuario.
                */
                break;
            default:
                printf("\n\t[Opcao invalida! Tente novamente]\n\n");
                break;
            }
        }
        while((opcaoAdm!=1)&&(opcaoAdm!=2)&&(opcaoAdm!=3));
    }
}
        }
        else if(opcaoCliente==2)
        {
            /*
            funcoes de "converter tempo", "permanencia" e "estadiaValor" entram aqui!
            FALTA: eu (andressa) estou fazendo agr (26/11 - 21:11) kkkkkk
            */
        }
    }
    else if(opcaoUsuario==2)
    {
        do
        {
            //fazer uma funcao para cada opcao!!
            printf("\n1) Procurar veiculo \n2) Estado das vagas \n3) Relatorio de movimentacao e rendimento\n\n");
            scanf("%d", &opcaoAdm);
            switch(opcaoAdm)
            {
            case 1:
                /*
                FALTA: funcao para procurar veiculo através da placa; deve mostrar a vaga ocupada pelo veículo, ou não, caso
                ele não esteja no estacionamento, nesse caso deve haver um aviso
                */
                break;
            case 2:
                /*
                FALTA: funcao pra contar a quantidade de vagas livres (0) e vagas ocupadas (1); situacoes especiais
                (estacionamento cheio ou vazio) devem ter aviso separado
                */
                break;
            case 3:
                /*
                (SOS) FALTA: manter num arquivo à parte, todos os registros de todos os veiculos que circularam no estacionamento
                num determinado periodo; o nosso codigo deve acessar esse arquivo e mostrar as informacoes do periodo indicado pelo
                usuario.
                */
                break;
            default:
                printf("\n\t[Opcao invalida! Tente novamente]\n\n");
                break;
            }
        }
        while((opcaoAdm!=1)&&(opcaoAdm!=2)&&(opcaoAdm!=3));
    }
}