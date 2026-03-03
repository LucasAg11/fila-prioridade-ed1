#include <stdio.h>
#include <string.h>

#define max_pacientes 50
#define nome_max 80

int CI=1, LI=1, CF=110, LF=30, CorT=2, CorF=3, SupD;

struct pacientes
{
	char nome[nome_max];
	int id, prioridade, chegada_ut, atendido_ut, temp_atendimento;
};

struct tipo_fila
{
	pacientes atendidos[max_pacientes];
	pacientes fila[max_pacientes];
	int inicio, fim, qtd;
};

void MolduraTempo(int CI, int LI, int CF, int LF, int CorT, int CorF, int SupE, int InfE, int SupD, int InfD, int LinC, int LinL, int temp){
    int i;
    textcolor(CorT);
    textbackground(CorF);
    gotoxy(CI,LI);    printf("%c",SupE);
    gotoxy(CF,LI);    printf("%c",SupD);
    gotoxy(CI,LF);    printf("%c",InfE);
    gotoxy(CF,LF);     printf("%c",InfD);
    for(i=CI+1; i<CF; i++)
    {
        gotoxy(i,LI);    printf("%c",LinC);
        Sleep(temp);
        gotoxy(i,LF);    printf("%c",LinC);
    }
    for(i=LI+1; i<LF; i++)
    {
        gotoxy(CI,i);    printf("%c",LinL);
        Sleep(temp);
        gotoxy(CF,i);    printf("%c",LinL);
	}
    textcolor(7);
    textbackground(0);
}

void Moldura(int CI, int LI, int CF, int LF, int CorT, int CorF, int SupE, int InfE, int SupD, int InfD, int LinC, int LinL){
    int i;
    textcolor(CorT);
    textbackground(CorF);
    gotoxy(CI,LI);    printf("%c",SupE);
    gotoxy(CF,LI);    printf("%c",SupD);
    gotoxy(CI,LF);    printf("%c",InfE);
    gotoxy(CF,LF);     printf("%c",InfD);
    for(i=CI+1; i<CF; i++)
    {
        gotoxy(i,LI);    printf("%c",LinC);
        gotoxy(i,LF);    printf("%c",LinC);
    }
    for(i=LI+1; i<LF; i++)
    {
        gotoxy(CI,i);    printf("%c",LinL);
        gotoxy(CF,i);    printf("%c",LinL);
	}
    textcolor(7);
    textbackground(0);
}

void MolduraPrincipal(int CI, int LI, int CF, int LF, int CorT, int CorF, int SupE, int InfE, int SupD, int InfD){
    int i;
    textcolor(CorT);
    textbackground(CorF);
    gotoxy(CI,LI);    printf("%c",SupE);
    gotoxy(CF,LI);    printf("%c",SupD);
    gotoxy(CI,LF);    printf("%c",InfE);
    gotoxy(CF,LF);     printf("%c",InfD);
    for(i=CI+1; i<CF; i++)
    {
        gotoxy(i,LI);    printf("%c",205);
        gotoxy(i,LF);    printf("%c",205);
    }
    for(i=LI+1; i<LF; i++)
    {
        gotoxy(CI,i);    printf("%c",186);
        gotoxy(CF,i);    printf("%c",186);
    }
    for(i=LI+1; i<LF; i++)
    {
    	gotoxy(31,i);
    	printf("%c", 186);
    }
    for(i=31;i<CF;i++)
    {
    	gotoxy(i,8);
    	printf("%c", 205);
    }
    textcolor(7);
    textbackground(0);
    for(i=33;i<119;i++)
    {
    	gotoxy(i,11);
    	printf("%c", 46);
	}
    textcolor(7);
    textbackground(0);
}

void Inicializar(tipo_fila &f)
{
	f.fim = -1;
	f.inicio = 0;
	f.qtd = 0; 
}

int FilaVazia(int qtd)
{
	if(qtd == 0)
		return 1;
	else
		return 0;	
}

int AtendidosVazio(int qtd)
{
	if(qtd == 0)
		return 1;
	else
		return 0;	
}

int FilaCheia(int qtd)
{
	if(qtd == 24)
		return 1;
	else
		return 0;	
}

void Inserir(tipo_fila &f, pacientes elem) 
{
	int i = f.fim;
    pacientes aux;
    if (FilaCheia(f.qtd) == 1)
    {
    	gotoxy(3,29);
        printf("### Fila cheia!! ###");
        Sleep(1000);
    }
    else
	    {
		    if (f.qtd == 0) // Se a fila está vazia, o primeiro elemento vai para a posição 0
		    {
		        f.inicio = 0;
		        f.fim = 0;
		    }
		    else
			    {
			        f.fim = (f.fim + 1) % max_pacientes;
			    }
			    f.fila[f.fim] = elem;
			    f.qtd++;
			    while (i != f.inicio && f.fila[i].prioridade < f.fila[(i-1+max_pacientes)%max_pacientes].prioridade)
			    {
			        // Troca os elementos de posição
			        aux = f.fila[i];
			        f.fila[i] = f.fila[(i-1+max_pacientes)%max_pacientes];
			        f.fila[(i-1+max_pacientes)%max_pacientes] = aux;
			
			        i = (i-1+max_pacientes)%max_pacientes;
			    }
		}
}

pacientes retirar(tipo_fila &f)
{
	pacientes aux = f.fila[f.inicio];
	if(FilaVazia(f.qtd) == 1)
	{
		printf("/tFila vazia!!!");
		return aux;
	}
	else
	{
		f.inicio = (f.inicio+1) % max_pacientes;
		f.qtd--;
		return aux;
	}
}


void ExibirFila(tipo_fila f)
{
	int i, pos;
	
	gotoxy(3,5);
	//verificou se está vazio
	if(FilaVazia(f.qtd) == 1)
	{
		printf("\tFila vazia!!!");
	}
	else
	{
		for (i = 0; i < f.qtd ; i++)
		{
			gotoxy(4,5+i);
			pos = (f.inicio + i) % max_pacientes;
			printf("%d", f.fila[pos].id);
			gotoxy(7,5+i);
			printf("%s",f.fila[pos].nome);
			gotoxy(25,5+i);
			printf("%d",f.fila[pos].prioridade);
	        printf("\n");
		}
	}
}

void ExibirAtendidos(tipo_fila &f, int qtd)
{
	int i, col = 34, lin = 12, colT = 33;
	//verificou se está vazio
	if(AtendidosVazio(qtd) == 1)
	{
		gotoxy(col,lin);
		printf("\t Nenhum atendido ate o momento!!!");
	}
	else
	{
		for (i = 0; i < qtd ; i++)
		{
			if(lin == 29)
			{
				col += 24;
				lin = 12;
				colT += 24;
			}
			gotoxy(colT,11);
			printf("Cod    Nome");
			gotoxy(col,lin);
			printf("%d", f.atendidos[i].id);
			gotoxy(col+3,lin);
			printf("%s",f.atendidos[i].nome);
		//	gotoxy(col+20,lin);
		//	printf("%d",f.atendidos[i].prioridade);	
	        lin++;
		}
	}
}

void ExibirAtendimento(pacientes atd)
{
	int i, pos;
	gotoxy(62,5);
	printf("Cod|      Nome      |Prd.");
	gotoxy(62,6);
	printf("%d", atd.id);
	gotoxy(67,6);
	printf("%s",atd.nome);
	gotoxy(85,6);
	printf("%d",atd.prioridade);
}

















