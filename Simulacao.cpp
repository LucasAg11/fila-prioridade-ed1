#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <conio2.h>
#include <time.h>
#include <windows.h>
#include "FilaPrioridades.h"

void LerArquivoTexto(FILE *PtrPct, tipo_fila &f, int ut, int &ColStr, int &LinStr, char &op)
{
	pacientes aux;
	if(PtrPct == NULL)
		printf("Erro de abertura!");
	else
		{
		    fscanf(PtrPct, "%[^;];%d;%d\n", &aux.nome, &aux.id, &aux.prioridade);
		    aux.chegada_ut = ut;
		    aux.temp_atendimento = rand() % (6 - 3 +1) + 3;
		    Inserir(f, aux);
		    LinStr++;
		}	
}

//RETIRAR DA FILA NO MOMENTO EM QUE ELE É ATENDIDO
void Simulacao(FILE *PtrPct, tipo_fila &f)
{
	int ut=0, paciente_lidos=0, paciente_atendidos=0, atendidos_total = 0, ColStr = 3, LinStr = 5;
	char op;
	float temp_medio=0;
	pacientes atd;
	
	atd.id=0;
	
	MolduraPrincipal(1,1,120,30,2,3,201,200,187,188);
	gotoxy(3,3);
	printf("### FILA DE ESPERA ###");
	gotoxy(3,4);
	printf("Cod|      Nome      |Priori.");
	gotoxy(60,3);
	printf("### EM ATENDIMENTO ###");
	gotoxy(62,10);
	printf("### ATENDIDOS ###");
	while(!feof(PtrPct) && op!=27)
	{
		//op = toupper(getch());
		if((ut%3)==0)
		{
			LerArquivoTexto(PtrPct, f, ut, ColStr, LinStr, op);
			paciente_lidos++;
		}
		
		/*if(FilaVazia(f.qtd) == 1) 
		{
			f.fila.atendido_ut = ut;
			atd = retirar(f); 
		}*/
		
		if(atd.id==0) 
		{
			atd = retirar(f); 
			atd.atendido_ut = ut;
		}
		else
			if(atd.temp_atendimento + atd.atendido_ut == ut)
			{
				temp_medio = temp_medio + (atd.atendido_ut - atd.chegada_ut);
				f.atendidos[paciente_atendidos] = atd;
				atd = retirar(f); 
				atd.atendido_ut = ut;
				paciente_atendidos++;
			}
		gotoxy(2,2);
		printf("%d",ut);
		gotoxy(92,2);
		printf("Inicio %d | Fim %d | QTD %d", f.inicio, f.fim, f.qtd);
		Sleep(20);
		ut++;
		clrscr();
		MolduraPrincipal(1,1,120,30,2,3,201,200,187,188);
		gotoxy(3,3);
		printf("### FILA DE ESPERA ###");
		gotoxy(3,4);
		printf("Cod|      Nome      |Priori.");
		gotoxy(60,3);
		printf("### EM ATENDIMENTO ###");
		gotoxy(62,10);
		printf("### ATENDIDOS ###");
		ExibirFila(f);
		ExibirAtendidos(f, paciente_atendidos);	
		ExibirAtendimento(atd);
	}
	clrscr();
	Moldura(38,5,80,20,2,1,201,200,187,188,205,186);
	gotoxy(50,7);
	printf("### RESUMO FINAL ###");
	temp_medio = temp_medio/(paciente_atendidos);
	gotoxy(41,10);
	printf("Total de pacientes atendidos: %d",paciente_atendidos);
	gotoxy(41,12);
	printf("Tempo medio de atendimento : %.1f", temp_medio);
}

void Iniciar(void)
{
	clrscr();
//valores: (CL,LI,CF,LF,CorT,CorF,SupE,SupD,InfE,InfD, LinC, LinL)
	Moldura(38,5,80,20,2,1,201,200,187,188,205,186);
	gotoxy(43,9);
	printf("### ATENDIMENTO DE PACIENTES ###");
//valores: (CL,LI,CF,LF,CorT,CorF,SupE,SupD,InfE,InfD, LinC, LinL, ColTemp, LinTemp)
	MolduraTempo(52,14,66,16,2,1,201,200,187,188,205,186,20);
	gotoxy(56,15);
	printf("INCIAR");
	getche();
	clrscr();
}

void teste (void)
{
	//moldura
	//cronometro
	//paciente sendo atendido no momento(nome, id, prioridade, horario de chegada,
	//horario que foi atendido, tempo de atendimento)
	//fila de espera
}

int main()
{
	tipo_fila fila;
	pacientes pct;
	FILE *PtrPct = fopen("Pacientes.txt","r");
	Iniciar();
	Inicializar(fila);
	Simulacao(PtrPct, fila);
	//ExibirFila(fila);
	getch();
	return 0;
}


