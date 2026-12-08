#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <ctype.h>
#include <string.h>
#include <termios.h>
#include <unistd.h>
#include <time.h>

#define RESET   "\x1b[0m"
#define CIANO    "\x1b[36m"
#define MAGENTA "\x1b[35m"
#define AMARELO  "\x1b[33m"
#define BRANCO   "\x1b[37m"
#define VERMELHO "\x1b[31m"
#define VERDE "\x1b[32m"

// Implementação nativa de getch() para Linux (substitui conio.h)
int getch(void) {
    struct termios oldattr, newattr;
    int ch;
    tcgetattr(STDIN_FILENO, &oldattr);
    newattr = oldattr;
    newattr.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newattr);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldattr);
    return ch;
}

/*
Sumário:
1- Informações do jogo
2- Skip de dialogo
3- Ficha do Dragão (Escopo de Struct)
4- Ficha da Guardiã (Escopo de Struct)
5- Ficha do Dragão (Estado Atual)
6- Ficha da Guardiã (Estado Atual)
7- Missão Atual
8- Menu de Itens
9- Chefão: Guardião Caveira (Missão III)
10- Recompensa
11- Combate
12- Masmorras (Missão II)
13- Salvamento de arquivo
14- Carregamento de arquivo
15- Final do dia
16- Localização e Mapa
17- Desenvolvimento do Jogo
18- Introdução
19- Menu Inicial
20- Main
*/

//2 - Skip de diálogo
void skip() 
{
	printf(AMARELO "\n\n\n\nPressione [ENTER] para continuar...\n" RESET);
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
    system("clear");
}

//3 - Ficha do Dragão (Escopo de Struct)
struct Dragon 
{
	char *nome; //Nome do dragão
	char local[27]; //Local atual
	int local_codigo; //Codigo do local
	int missao; //Missão atual
	int item_missao[5]; //Item de missão
	int dia; //Dia atual
	int vida; //Ao chegar a zero, Game Over
	int vida_max; //Valor maximo da vida
	int afinidade; //Fiel (Igual a 3), Rebelde (Menor que 3) (30% de chance de desobedecer), Maligno (Menor que 0) (50% de chance de desobedecer e te atacar)
	//Condições do filhote 
	int saciez; //Comeu 3 bezerros no dia (+1) ou não (-1) (Necessário ser maior ou igual a 3)
	int integridade_filhote; //Acabou o dia com vida igual ou menor a 50% (-1) ou não (+1) (Necessário ser maior ou igual a 3)
};

//4 - Ficha da Guardiã (Escopo de Struct)
struct Guardian 
{
	int vida; //Ao chegar a zero, Game Over
	int vida_max; //Valor maximo da vida
	int flechas; //Quantidade de flechas restantes
	int mochila[10]; //Onde serão guardados os itens
};

//5- Ficha do Dragão (Estado Atual)
void estado_dragon(struct Dragon *dg)
{
	printf(MAGENTA "\n|==========| ESTADO DO DRAGÃO |==========|\n\n" RESET);
	printf(MAGENTA  "Nome: " RESET "%s\n", dg->nome); 
	printf(MAGENTA "Vida: " RESET "%d/%d\n", dg->vida, dg->vida_max); 
	printf(MAGENTA "Afinidade: " RESET "%d", dg->afinidade); 
	if(dg->afinidade >= 3) printf(VERDE " (Fiel)\n" RESET);
	else if(dg->afinidade < 3 && dg->afinidade >= 0) printf(AMARELO " (Rebelde)\n" RESET);
	else printf(VERMELHO "(Maligno)\n" RESET);
	printf(MAGENTA"Saciez: " RESET "%d", dg->saciez); 
	if(dg->saciez >= 3) printf(VERDE " (Bem alimentado)\n" RESET);
	else printf(VERMELHO " (Mal alimentado)\n" RESET);
	printf(MAGENTA"Integridade: " RESET "%d", dg->integridade_filhote); 
	if(dg->integridade_filhote >= 3) printf(VERDE " (Alta)\n" RESET); 
	else printf(VERMELHO "(Baixa)\n" RESET);	
	printf(CIANO "\n[~] OBS: Lembre-se sempre de deixar a saciez e integridade em 3, para subir a afinidade! [~]" RESET);
	
	skip();
}

//6- Ficha da Guardiã (Estado Atual)
void estado_guardian(struct Guardian *gd)
{
	system("clear");
	printf(MAGENTA "\n|==========| ESTADO DA GUARDIÃ |==========|\n\n" RESET);
	printf(MAGENTA "Vida:" RESET "%d/%d\n", gd->vida,gd->vida_max); 
	printf(MAGENTA "Flechas:" RESET "%d\n\n", gd->flechas); 
	skip();
}

//7- Missão atual
void missao(struct Dragon *dg)
{
	switch(dg->missao)
	{
		case 1:
			system("clear");
			printf(CIANO "[~] MISSÃO I - Achar a estrela cadente [~]\n\n" RESET);
			printf(MAGENTA "[@] Bartira: Posso estar ficando louca... Mas vi uma estrela cadente cair naquelas montanhas... Acho melhor ir lá... Talvez seja uma magia que possa me ajudar. [@]\n\n" RESET);
			printf(CIANO "[~] Vá até as montanhas traiçoeiras para achar a estrela cadente. [~]\n\n" RESET);
			skip();
			break;
		case 2:
			system("clear");
			printf(CIANO "[~] MISSÃO II - Coletar os fragmentos mágicos [~]\n\n" RESET);
			printf(VERMELHO "[@] PARAG: Ainda te acho bastante incompetente... Mas não custa tentar. Vá lá se matar procurando os fragmentos e, se talvez sobreviver, será recompensada com minha preciosíssima informação. [@]\n\n" RESET);
			printf(CIANO "[~] Coletar os 3 fragmentos mágicos nas localizações especificas. Um está na Planície do Sol Nascente, outro na Lagoa Sombria, e outro na Baía da Caveira. [~]\n\n" RESET);
			skip();
			break;
		case 21:
			system("clear");
			printf(CIANO "[~] MISSÃO II - Dar os fragmentos mágicos a Parag [~]\n\n" RESET);
			printf(MAGENTA "[@] BARTIRA: Perfeito! Consegui todos os fragmentos, agora preciso voltar para Parag nas montanhas traiçoeiras. [@]\n\n" RESET);
			printf(CIANO "[~] Dê todos os fragmentos mágicos para Parag. Ele está te esperando nas montanhas traiçoeiras. [~]\n\n" RESET);
			skip();
			break;
		case 3:
			system("clear");
			printf(CIANO "[~] MISSÃO III - Entrar no Portal do Castelo de Anarok [~]\n\n" RESET);
			printf(MAGENTA "[@] BARTIRA: Parag e Açu me ajudaram a encontrar o castelo. Sei que %s ainda é novo, mas precisamos agir. [@]\n\n" RESET, dg->nome);
			printf(CIANO "[~] Aventure-se no desfiladeiro da Baía da Caveira e entre pelo Portal. [~]\n\n" RESET);
			skip();
			break;
	}
}

//8- Menu de Itens
void itens(struct Dragon *dg, struct Guardian *gd)
{
	int i,select,num;
	char itens[10][100];
	for(i=0;i<10;i++)
	{
		if(gd->mochila[i] == 0) strcpy(itens[i],"<Vazio>");
		else if(gd->mochila[i] == 1) strcpy(itens[i],"Poção de Cura (Guardiã)");
		else if(gd->mochila[i] == 2) strcpy(itens[i],"Poção de Cura (Dragão)");
		else if(gd->mochila[i] == 3) strcpy(itens[i],"Bezerro");
		else if(gd->mochila[i] == 4) strcpy(itens[i],"Fragmento Mágico");
	}
	printf(MAGENTA "Mochila:" RESET "\n\n");
	printf(MAGENTA"0.  " RESET "%s\n", itens[0]);
	printf(MAGENTA"1.  " RESET "%s\n", itens[1]);
	printf(MAGENTA"2.  " RESET "%s\n", itens[2]);
	printf(MAGENTA"3.  " RESET "%s\n", itens[3]);
	printf(MAGENTA"4.  " RESET "%s\n", itens[4]);
	printf(MAGENTA"5.  " RESET "%s\n", itens[5]);
	printf(MAGENTA"6.  " RESET "%s\n", itens[6]);
	printf(MAGENTA"7.  " RESET "%s\n", itens[7]);
	printf(MAGENTA"8.  " RESET "%s\n", itens[8]);
	printf(MAGENTA"9.  " RESET "%s\n", itens[9]);
	printf(CIANO "\n\n0-9: Usar Itens   ENTER: Voltar");
	select = getch();
	num = select - '0';
	if(num >= 0 && num <= 9 && strcmp(itens[num],"Poção de Cura (Guardiã)") == 0)
	{
		if(gd->vida <= 20)
		{
			gd->vida += 10;
			system("clear");
			printf(CIANO "[~] Bartira bebeu a poção e curou 10 de vida! [~]" RESET);
			skip();
		}
		else if(gd->vida > 20 && gd->vida < 30)
		{
			gd->vida = 30;
			system("clear");
			printf(CIANO "[~] Bartira bebeu a poção e curou 10 de vida! [~]" RESET);
			skip();
		}
		else
		{
			system("clear");
			printf(CIANO "[~] Bartira bebeu a poção... Mas já estava com a vida máxima! [~]" RESET);
			skip();
		}
		gd->mochila[num] = 0;
	}
	else if(num >= 0 && num <= 9 && strcmp(itens[num],"Poção de Cura (Dragão)") == 0)
	{
		if(dg->vida <= 5)
		{
			dg->vida += 5;
			system("clear");
			printf(CIANO "[~] %s bebeu a poção e curou 5 de vida! [~]" RESET,dg->nome);
			skip();
		}
		else if(dg->vida > 5 && dg->vida < 10)
		{
			dg->vida = 10;
			system("clear");
			printf(CIANO "[~] %s bebeu a poção e curou 5 de vida! [~]" RESET,dg->nome);
			skip();
		}
		else
		{
			system("clear");
			printf(CIANO "[~] %s bebeu a poção, mas já estava com a vida máxima! [~]" RESET,dg->nome);
			skip();
		}
		gd->mochila[num] = 0;
	}
	else if(num > 9 || num < 0)
	{
		system("clear");
	}
	else
	{
		system("clear");
		printf(CIANO "[~] Você não pode usar esse item! [~]" RESET);
		skip();	
	}	
}

//9- Chefão: Guardião Caveira (Missão III)
void boss(struct Dragon *dg, struct Guardian *gd)
{
	srand(time(NULL)); 
	int i,select,num,ataques;
	int velocidade_guardian;
	int velocidade_dragon;
	int velocidade_oponente;
	int defesa_guardian=0;
	int perder_turno_oponente = 0;
	int perder_turno_guardian = 0;
	int perder_turno_dragon = 0;
	int perder_vida_dragon = 0;
	int perder_vida_guardian = 0;
	int perder_vida_oponente = 0;
	int loop=0;
	char itens[10][100];
	
	//Anúncio da Masmorra
	system("clear");
	printf(VERMELHO "{#} CHEFÃO - GUARDIÃO CAVEIRA {#}\n\n" RESET);
	printf(CIANO "{~} GRITOS ESTRIDENTES E ATERRORIZANTES SAEM DO RUGIR DOS OSSOS DO GUARDIÃO CAVEIRA QUANDO VOCÊ SE APROXIMA. {~}\n\n" RESET);
	skip();
	system("clear");
	printf(VERMELHO "{@} GUARDIÃO CAVEIRA: C O M O   O U S A   S E   A P R O X I M A R   D E   M I M? {@}\n\n" RESET);
	skip();
	system("clear");
	printf(VERMELHO "{@} GUARDIÃO CAVEIRA: S E U   S A C R I F Í C I O   S E R Á   E M   V Ã O   A S S I M   C O M O   O S   O U T R O S {@}\n\n" RESET);
	skip();
	
	//Struct dos oponentes (Escopo)
	struct Oponentes
	{
		char nome[20];
		int vida;
	};
	struct Oponentes op = {"Guardião Esqueleto",50};
	
	//Anúncio do confronto
	system("clear");
	printf(VERMELHO "[~] %s aparece querendo batalhar! [~]" RESET,op.nome);
	skip();
	
	//Batalha
	while(1)
	{
		//Turno da guardiã
		if(defesa_guardian == 1)
		{
			defesa_guardian = 0;
		}
		if(perder_vida_guardian > 0)
		{
			gd->vida -= 3;
			perder_vida_guardian--;
			system("clear");
			printf(VERMELHO "[~] Bartira perdeu 3 de vida por condição de batalha! [~]" RESET);
			skip();	
		}
		if(gd->vida <= 0)
		{
			system("clear");
			printf(VERMELHO "[~] Bartira deu seu ultimo suspiro... (Guardiã zerou a vida)\n\n GAME OVER! [~]" RESET);
			skip();
			exit(0);
		}
		if(perder_turno_guardian == 1)
		{
			perder_turno_guardian = 0;
			system("clear");
			printf(VERMELHO "[~] Bartira é incapaz de jogar seu turno! Passou a vez! [~]" RESET);
			skip();	 
		}
		else
		{
			//Opções de combate da guardiã
			system("clear");
			printf(CIANO "[~] O que a Guardiã Bartira irá fazer? [~]\n\n" RESET);
			printf(AMARELO "1. Golpes rápidos com a Espada (5 de dano / +Velocidade)\n");
			printf("2. Golpes lentos com o Machado (15 de dano / -Velocidade)\n");
			printf("3. Disparos distantes com Arco e Flecha (x%d) (5 de dano (terrestre) / 10 de dano (voador)\n",gd->flechas);
			printf("4. Defender-se com o Escudo (Defende metade do dano)\n");
			printf("5. Usar item\n"RESET);	
			printf(MAGENTA "\n\n\n\nVIDA (GUARDIÃ): %d/%d\tVIDA (DRAGÃO): %d/%d\tVIDA(INIMIGO): %d\tFLECHAS: %d\n\n" RESET,gd->vida,gd->vida_max,dg->vida,dg->vida_max,op.vida,gd->flechas);	
			select = getch();
			switch(select)
			{
				case '1': //1. Golpes rápidos com a Espada
					velocidade_guardian = rand() % 10 + 3;
					velocidade_oponente = rand() % 10;
					if(velocidade_guardian > velocidade_oponente)
					{
						op.vida -= 5;
						if(op.vida > 0)
						{
							system("clear");
							printf("[~] %s perdeu 5 de vida! [~]",op.nome);
							skip();	
						}
						if(op.vida <= 0)
						{
							system("clear");
							printf("[~] %s foi derrotado! [~]",op.nome);
							skip();
							return;
						}
					}
					else
					{
						system("clear");
						printf("[~] Você errou o ataque! [~]");
						skip();
					}
					break;
				case '2':
					velocidade_guardian = rand() % 10 - 3;
					velocidade_oponente = rand() % 10;
					if(velocidade_guardian > velocidade_oponente)
					{
						op.vida -= 15;
						if(op.vida > 0)
						{
							system("clear");
							printf("%s perdeu 15 de vida!",op.nome);
							skip();	
						}
						if(op.vida <= 0)
						{
							system("clear");
							printf("%s foi derrotado!",op.nome);
							skip();
							return;
						}
					}
					else
					{
						system("clear");
						printf("Você errou o ataque!");
						skip();
					}
					break;
				case '3':
					if(gd->flechas > 0)
					{
						gd->flechas--;
						velocidade_guardian = rand() % 10;
						velocidade_oponente = rand() % 10;
						if(velocidade_guardian > velocidade_oponente)
						{
							op.vida -= 5;
							if(op.vida > 0)
							{
								system("clear");
								printf("%s perdeu 5 de vida!",op.nome);
								skip();	
							}
							if(op.vida <= 0)
							{
								system("clear");
								printf("%s foi derrotado!",op.nome);
								skip();
								return;
							}
						}
						else
						{
							system("clear");
							printf("Você errou a flecha!");
							skip();
						}
					}
					else
					{
						system("clear");
						printf("Ao procurar na aljava, Bartira descobriu que não tem mais flechas! Perdeu o turno!");
						skip();
					}
					break;
				case '4':
					defesa_guardian = 1;
					system("clear");
					printf("Você está em guarda!");
					skip();
					break;
				case '5':
					for(i=0;i<10;i++)
					{
						if(gd->mochila[i] == 0) strcpy(itens[i],"<Vazio>");
						else if(gd->mochila[i] == 1) strcpy(itens[i],"Poção de Cura (Guardiã)");
						else if(gd->mochila[i] == 2) strcpy(itens[i],"Poção de Cura (Dragão)");
						else if(gd->mochila[i] == 3) strcpy(itens[i],"Bezerro");
						else if(gd->mochila[i] == 4) strcpy(itens[i],"Fragmento Mágico");
					}
					system("clear");
					printf(MAGENTA "\n|==========| MOCHILA |==========|\n\n" RESET);
					printf(MAGENTA"0.  " RESET "%s\n", itens[0]);
					printf(MAGENTA"1.  " RESET "%s\n", itens[1]);
					printf(MAGENTA"2.  " RESET "%s\n", itens[2]);
					printf(MAGENTA"3.  " RESET "%s\n", itens[3]);
					printf(MAGENTA"4.  " RESET "%s\n", itens[4]);
					printf(MAGENTA"5.  " RESET "%s\n", itens[5]);
					printf(MAGENTA"6.  " RESET "%s\n", itens[6]);
					printf(MAGENTA"7.  " RESET "%s\n", itens[7]);
					printf(MAGENTA"8.  " RESET "%s\n", itens[8]);
					printf(MAGENTA"9.  " RESET "%s\n", itens[9]);
					select = getch();
					num = select - '0';
					if(num >= 0 && num <= 9 && strcmp(itens[num],"Poção de Cura (Guardiã)") == 0)
					{
						if(gd->vida <= 20)
						{
							gd->vida += 10;
							system("clear");
							printf(CIANO "[~] Bartira bebeu a poção e curou 10 de vida! [~]" RESET);
							skip();
						}
						else if(gd->vida > 20 && gd->vida < 30)
						{
							gd->vida = 30;
							system("clear");
							printf(CIANO "[~] Bartira bebeu a poção e curou 10 de vida! [~]" RESET);
							skip();
						}
						else
						{
							system("clear");
							printf(CIANO "[~] Bartira bebeu a poção... Mas já estava com a vida máxima! [~]" RESET);
							skip();
						}
						gd->mochila[num] = 0;
					}
					else if(num >= 0 && num <= 9 && strcmp(itens[num],"Poção de Cura (Dragão)") == 0)
					{
						if(dg->vida <= 5)
						{
							dg->vida += 5;
							system("clear");
							printf(CIANO "[~] %s bebeu a poção e curou 5 de vida! [~]" RESET,dg->nome);
							skip();
						}
						else if(dg->vida > 5 && dg->vida < 10)
						{
							dg->vida = 10;
							system("clear");
							printf(CIANO "[~] %s bebeu a poção e curou 5 de vida! [~]" RESET,dg->nome);
							skip();
						}
						else
						{
							system("clear");
							printf(CIANO "[~] %s bebeu a poção, mas já estava com a vida máxima! [~]" RESET,dg->nome);
							skip();
						}
						gd->mochila[num] = 0;
					}
					else
					{
						system("clear");
						printf(CIANO "[~] Você não pode usar isso agora! [~]" RESET);
						skip();
						printf(CIANO "[~] Desperdiçou seu tempo procurando algo inútil para agora... Perdeu seu turno! [~]" RESET);
						skip();
					}
					break;
				default:
					system("clear");
					printf(CIANO "[~] Bartira não teve tempo de reação! (Usuário inseriu um valor inválido) Perdeu o turno! [~]" RESET);
					skip();
					break;
			}
		}
		
		//Turno do dragão	
		if(perder_vida_dragon > 0)
		{
			dg->vida -= 3;
			perder_vida_dragon--;
			system("clear");
			printf("%s perdeu 3 de vida por condição de batalha!",dg->nome);
			skip();	
		}
		if(dg->vida <= 0)
		{
			system("clear");
			printf("%s deu seu ultimo suspiro... (Dragão zerou a vida)\n\n GAME OVER!",dg->nome);
			skip();
			exit(0);
		}
		if(perder_turno_dragon == 1)
		{
			perder_turno_dragon = 0;
			system("clear");
			printf("%s é incapaz de jogar seu turno! Passou a vez!",dg->nome);
			skip();	
		}
		else
		{
			//Opções de combate do Dragão
			system("clear");
			printf("O que %s irá fazer?\n\n",dg->nome);
			printf(AMARELO "1. Bola de fogo " VERDE "(5 de dano/60%% de chance de queimar)\n" RESET);
			printf(AMARELO "2. Descarga Elétrica " VERDE "(5 de dano/40%% de chance de paralisar)\n" RESET);
			printf(AMARELO "3. Terremoto " VERDE "(Alvos terrestres recebem 10 de dano/-Velocidade/Alvos voadores não recebem dano/50%% de chance de dobrar o dano.\n" RESET);
			printf(AMARELO "4. Raio de Gelo " VERDE "(O inimigo perde 1 turno.)\n" RESET);
			printf(MAGENTA "\n\n\n\nVIDA (GUARDIÃ): %d/%d\tVIDA (DRAGÃO): %d/%d\tVIDA(INIMIGO): %d\tFLECHAS: %d\n\n" RESET,gd->vida,gd->vida_max,dg->vida,dg->vida_max,op.vida,gd->flechas);
			select = getch();
			
			//Verificando obediencia do Dragão pela afinidade
			if(dg->afinidade < 3 && dg->afinidade >= 0 && 1 + rand() % 100 <= 30)
			{
				system("clear");
				printf("%s está rebelde! Não quis te obedecer!",dg->nome);
				skip();	
			}
			else if(dg->afinidade < 0 && 1 + rand() % 100 <= 50)
			{
				gd->vida-=3;
				system("clear");
				printf("%s é maligno! Atacou você, causando 3 de dano!",dg->nome);
				skip();	
			}
			else
			{
				switch(select)
				{
					case '1': //1. Bola de fogo
						velocidade_guardian = rand() % 10;
						velocidade_oponente = rand() % 10;
						if(velocidade_guardian > velocidade_oponente)
						{
							op.vida -= 5;
							if(op.vida > 0)
							{
								system("clear");
								printf("%s perdeu 5 de vida!",op.nome);
								skip();	
							}
							if(op.vida <= 0)
							{
								system("clear");
								printf("%s foi derrotado!",op.nome);
								skip();
								return;
							}
							if (rand() % 60 <= 60)
							{
								if(perder_vida_oponente == 0)
								{
									perder_vida_oponente = 3;
									system("clear");
									printf("%s está queimando!",op.nome);
									skip();
								}
							}
						}
						else
						{
							system("clear");
							printf("Você errou o ataque!");
							skip();
						}
						break;
					case '2': //2. Descarga Elétrica
						velocidade_guardian = rand() % 10;
						velocidade_oponente = rand() % 10;
						if(velocidade_guardian > velocidade_oponente)
						{
							op.vida -= 5;
							if(op.vida > 0)
							{
								system("clear");
								printf("%s perdeu 5 de vida!",op.nome);
								skip();	
							}
							if(op.vida <= 0)
							{
								system("clear");
								printf("%s foi derrotado!",op.nome);
								skip();
								return;
							}
							if (rand() % 40 <= 40)
							{
								if(perder_turno_oponente == 0)
								{
									perder_turno_oponente = 1;
									system("clear");
									printf("%s está paralisado!",op.nome);
									skip();
								}	
							}	
						}
						else
						{
							system("clear");
							printf("Você errou o ataque!");
							skip();
						}
						break;
					case '3': //3. Terremoto
						velocidade_guardian = rand() % 10;
						velocidade_oponente = rand() % 10;
						if(velocidade_guardian > velocidade_oponente)
						{
							if(rand() % 50 <= 50)
							{
								op.vida -= 20;
								system("clear");
								printf("%s perdeu 20 de vida! Dano crítico!",op.nome);
								skip();	
							}
							if(op.vida > 0)
							{
								op.vida -= 10;
								system("clear");
								printf("%s perdeu 10 de vida!",op.nome);
								skip();		
							}
							if(op.vida <= 0)
							{
								system("clear");
								printf("%s foi derrotado!",op.nome);
								skip();
								return;
							}
						}
						else
						{
							system("clear");
							printf("Você errou o ataque!");
							skip();
						}
						break;
					case '4': //4. Raio de Gelo
						velocidade_guardian = rand() % 10;
						velocidade_oponente = rand() % 10;
						if(velocidade_guardian > velocidade_oponente)
						{
							if(perder_turno_oponente == 0)
							{
								perder_turno_oponente = 1;
								system("clear");
								printf("%s está congelado!",op.nome);
								skip();
							}
							else
							{
								system("clear");
								printf("O oponente já está congelado! O ataque foi inútil!");
								skip();	
							}
						}
						else
						{
							system("clear");
							printf("Você errou o ataque!");
							skip();
						}
						break;
					default: 
						system("clear");
						printf("%s não teve tempo de reação! (Usuário inseriu um valor inválido) Perdeu o turno!",dg->nome);
						skip();
						break;
				}
			}
		}
		
		//Turno do oponente
		if(perder_vida_oponente > 0)
		{
			op.vida -= 3;
			perder_vida_oponente--;
			system("clear");
			printf("%s perdeu 3 de vida por condição de batalha!",op.nome);
			skip();	
		}
		if(op.vida <= 0)
		{
			system("clear");
			printf("%s foi derrotado!",op.nome);
			skip();
			return;
		}
		if(perder_turno_oponente == 1)
		{
			perder_turno_oponente = 0;
			system("clear");
			printf("%s é incapaz de jogar seu turno! Passou a vez!",op.nome);
			skip();	
		}
		else
		{
			ataques = 1 + rand() % 3;
			switch(ataques)
			{
				case 1:
					select = (rand() % 10) + 1;
					if(select > 5)
					{
						velocidade_guardian = rand() % 10;
						velocidade_oponente = rand() % 10;
						if(defesa_guardian == 1 && velocidade_oponente > velocidade_guardian)
						{
							gd->vida -= 2;
							system("clear");
							printf("Guardião Caveira jogou um feitiço em Bartira, mas ela conseguiu defender com o escudo, sofrendo menos dano!");
							skip();
							if(perder_vida_guardian == 0)
							{
								perder_vida_guardian = 3;
								system("clear");
								printf("Guardião Caveira jogou um feitiço e amaldiçoou Bartira! Ela perderá vida com o tempo.");
								skip();	
							}	
						}
						else if(velocidade_oponente > velocidade_dragon)
						{
							gd->vida -= 5;
							system("clear");
							printf("Guardião Caveira jogou um feitiço em Bartira, causando 5 de dano!");
							skip();
							if(perder_vida_guardian == 0)
							{
								perder_vida_guardian = 3;
								system("clear");
								printf("Guardião Caveira jogou um feitiço e amaldiçoou Bartira! Ela perderá vida com o tempo.");
								skip();	
							}
						}
						else
						{
							system("clear");
							printf("Guardião Caveira errou o ataque!");
							skip();	
						}
					}
					else
					{
						velocidade_dragon = rand() % 10;
						velocidade_oponente = rand() % 10;
						if(velocidade_oponente > velocidade_dragon)
						{
							dg->vida -= 2;
							system("clear");
							printf("Guardião Caveira jogou um feitiço em %s, causando 2 de dano!",dg->nome);
							skip();
							if(perder_vida_dragon == 0)
							{
								perder_vida_dragon = 3;
								system("clear");
								printf("Guardião Caveira jogou um feitiço e amaldiçoou %s! Ela perderá vida com o tempo.",dg->nome);
								skip();	
							}
						}
						else
						{
							system("clear");
							printf("Guardião Caveira errou o ataque!");
							skip();	
						}
					}
					break;
				case 2:
					loop = (rand() % 5) + 1;
					while(loop > 0)
					{
						select = (rand() % 10) + 1;
						if(select > 5)
						{
							velocidade_guardian = rand() % 10;
							velocidade_oponente = rand() % 10;
							if(defesa_guardian == 1 && velocidade_oponente > velocidade_guardian)
							{
								gd->vida -= 2;
								system("clear");
								printf("Guardião Caveira atingiu Bartira com osso, mas ela conseguiu defender com o escudo, sofrendo menos dano!");
								skip();
							}
							else if(velocidade_oponente > velocidade_guardian)
							{	
								gd->vida -= 5;
								system("clear");
								printf("Guardião Caveira arremessou um osso do seu corpo em Bartira, causando 5 de dano!");
								skip();
							}
							else
							{
								system("clear");
								printf("Guardião Caveira errou o ataque!");
								skip();	
							}
						}
						else
						{
							velocidade_dragon = rand() % 10;
							velocidade_oponente = rand() % 10;
							if(velocidade_oponente > velocidade_dragon)
							{
								dg->vida -= 2;
								system("clear");
								printf("Guardião Caveira arremessou um osso do seu corpo em %s, causando 2 de dano!",dg->nome);
								skip();
							}
							else
							{
								system("clear");
								printf("Guardião Caveira errou o ataque!");
								skip();	
							}
						}
						loop--;
					}
					break;
				case 3:
					velocidade_guardian = rand() % 10;
					velocidade_oponente = rand() % 10;
					velocidade_dragon = rand() % 10;
					if(defesa_guardian == 1 && velocidade_oponente > velocidade_guardian)
					{
						gd->vida -= 2;
						system("clear");
						printf("Guardião Caveira acertou Bartira, mas ela conseguiu defender com o escudo, sofrendo menos dano!");
						skip();
						
						perder_turno_guardian = 1;
						perder_turno_dragon = 1;
						system("clear");
						printf("Guardião Caveira deixou Bártira e %s tontos com o impacto!",dg->nome);
						skip();	
					}
					else if(velocidade_oponente > velocidade_guardian)
					{
						gd->vida -= 5;
						system("clear");
						printf("Bartira foi arremessada ao chão pela impacto do Guardião Caveira, perdendo 5 de vida!");
						skip();
						
						perder_turno_guardian = 1;
						perder_turno_dragon = 1;
						system("clear");
						printf("Guardião Caveira deixou Bártira e %s tontos com o impacto!",dg->nome);
						skip();	 
					}
					else
					{
						system("clear");
						printf("Guardião Caveira fez um impacto, mas Bártira desviou!");
						skip();	
					}
					if(velocidade_oponente > velocidade_dragon)
					{
						dg->vida -= 2;
						system("clear");
						printf("%s foi arremessado ao chão pela impacto do Guardião Caveira, perdendo 2 de vida!",dg->nome);
						skip();
						
						perder_turno_guardian = 1;
						perder_turno_dragon = 1;
						system("clear");
						printf("Guardião Caveira deixou Bártira e %s tontos com o impacto!",dg->nome);
						skip();	
					}
					else
					{
						system("clear");
						printf("Guardião Caveira fez um impacto, mas %s desviou!",dg->nome);
						skip();	
					}
					break;
			}
		}
		
		if(gd->vida <= 0)
		{
			system("clear");
			printf("Bartira deu seu ultimo suspiro... (Guardiã zerou a vida)\n\n GAME OVER!");
			exit(0);
		}
		
		if(dg->vida <= 0)
		{
			system("clear");
			printf("%s deu seu ultimo suspiro... (Dragão zerou a vida)\n\n GAME OVER!",dg->nome);
			exit(0);
		}
	}
}

//10- Recompensa
void recompensa(struct Dragon *dg, struct Guardian *gd)
{
	int i, cheio=0;
	system("clear");
	printf(CIANO "[~] Você conseguiu vencer o confronto! [~]" RESET);
	skip();
	if(1 + rand() % 80 <= 80) 
	{
		for(i=0;i<10;i++) {if(gd->mochila[i] != 0) cheio++;}
		if(cheio == 10)
		{
			system("clear");
			printf(VERMELHO "[!] Mochila cheia... Não poderá receber mais recompensas! [!]" RESET); 
			skip();
		}
		else
		{
			for(i=0;i<10;i++)
			{
				if(gd->mochila[i] == 0)
				{
					switch(dg->local_codigo)
					{
						case 1:
							gd->mochila[i] = 3;
							system("clear");
							printf(VERDE "[!] Recompensa: Bezerro [!]" RESET); 
							skip();
							break;
						case 2:
							gd->mochila[i] = 1;
							system("clear");
							printf(VERDE "[!] Recompensa: Poção de cura (Guardiã) [!]" RESET); 
							skip();
							break;
						case 3:
							gd->mochila[i] = 2;
							system("clear"); 
							printf(VERDE "[!] Recompensa: Poção de cura (Dragão) [!]" RESET); 
							skip();
							break;
						case 4:
							gd->flechas += 3;
							system("clear");
							printf(VERDE "[!] Recompensa: Flechas [!]" RESET); 
							skip();
							break;
					}
					break;
				}
			}
		}
	}	
	else
	{
		system("clear");
		printf(VERDE "[!] Não conseguiu achar nenhuma recompensa... [!]" RESET); 
		skip();
	}	
}

//11- Combate
void combate(struct Dragon *dg, struct Guardian *gd)
{
	srand(time(NULL)); 
	int i,select,num;
	int oponente = 1 + rand() % 4; 
	int velocidade_guardian;
	int velocidade_dragon;
	int velocidade_oponente;
	int defesa_guardian=0;
	int defesa_oponente=0;
	int perder_turno_oponente = 0;
	int perder_turno_guardian = 0;
	int perder_turno_dragon = 0;
	int perder_vida_dragon = 0;
	int perder_vida_guardian = 0;
	int perder_vida_oponente = 0;
	int loop=0;
	int count=0;
	char itens[10][100];
	
	struct Oponentes
	{
		char nome[20];
		int vida;
		int voador;
	}op;
	
	switch(oponente)
	{
		case 1:
			strcpy(op.nome,"Zumbi");
			op.vida = 30;
			op.voador = 0;
			break;
		case 2:
			strcpy(op.nome,"Esqueleto");
			op.vida = 30;
			op.voador = 0;
			break;
		case 3:
			strcpy(op.nome,"Harpia");
			op.vida = 20;
			op.voador = 1;
			break;
		case 4:
			strcpy(op.nome,"Gárgula");
			op.vida = 20;
			op.voador = 1;
			break;
	}
	
	system("clear");
	printf(VERMELHO "[~] %s aparece querendo batalhar! [~]" RESET,op.nome);
	skip();
	
	while(1)
	{
		if(defesa_guardian == 1)
		{
			defesa_guardian = 0;
		}
		if(perder_vida_guardian > 0)
		{
			gd->vida -= 3;
			perder_vida_guardian--;
			system("clear");
			printf(VERMELHO "[~] Bartira perdeu 3 de vida por condição de batalha! [~]" RESET);
			skip();	
		}
		if(gd->vida <= 0)
		{
			system("clear");
			printf(VERMELHO "[~] Bartira deu seu ultimo suspiro... (Guardiã zerou a vida)\n\n GAME OVER! [~]" RESET);
			skip();
			exit(0);
		}
		if(perder_turno_guardian == 1)
		{
			perder_turno_guardian = 0;
			system("clear");
			printf(VERMELHO "[~] Bartira é incapaz de jogar seu turno! Passou a vez! [~]" RESET);
			skip();	 
		}
		else
		{
			system("clear");
			printf(CIANO "[~] O que a Guardiã Bartira irá fazer? [~]\n\n" RESET);
			printf(AMARELO "1. Golpes rápidos com a Espada (5 de dano / +Velocidade)\n");
			printf("2. Golpes lentos com o Machado (15 de dano / -Velocidade)\n");
			printf("3. Disparos distantes com Arco e Flecha (x%d) (5 de dano (terrestre) / 10 de dano (voador)\n",gd->flechas);
			printf("4. Defender-se com o Escudo (Defende metade do dano)\n");
			printf("5. Usar item\n"RESET);	
			printf(MAGENTA "\n\n\n\nVIDA (GUARDIÃ): %d/%d\tVIDA (DRAGÃO): %d/%d\tVIDA(INIMIGO): %d\tFLECHAS: %d\n\n" RESET,gd->vida,gd->vida_max,dg->vida,dg->vida_max,op.vida,gd->flechas);	
			select = getch();
			switch(select)
			{
				case '1':
					if(defesa_oponente == 1)
					{
						system("clear");
						printf("[~] %s alçou voo... Está muito longe para acertar um ataque! [~]",op.nome);
						skip();	
						break;
					}
					velocidade_guardian = rand() % 10 + 3;
					velocidade_oponente = rand() % 10;
					if(velocidade_guardian > velocidade_oponente)
					{
						op.vida -= 5;
						if(op.vida > 0)
						{
							system("clear");
							printf("[~] %s perdeu 5 de vida! [~]",op.nome);
							skip();	
						}
						if(op.vida <= 0)
						{
							system("clear");
							printf("[~] %s foi derrotado! [~]",op.nome);
							skip();
							return;
						}
					}
					else
					{
						system("clear");
						printf("[~] Você errou o ataque! [~]");
						skip();
					}
					break;
				case '2':
					if(defesa_oponente == 1)
					{
						system("clear");
						printf("[~] %s alçou voo... Está muito longe para acertar um ataque! [~]",op.nome);
						skip();	
						break;
					}
					velocidade_guardian = rand() % 10 - 3;
					velocidade_oponente = rand() % 10;
					if(velocidade_guardian > velocidade_oponente)
					{
						op.vida -= 15;
						if(op.vida > 0)
						{
							system("clear");
							printf("%s perdeu 15 de vida!",op.nome);
							skip();	
						}
						if(op.vida <= 0)
						{
							system("clear");
							printf("%s foi derrotado!",op.nome);
							skip();
							return;
						}
					}
					else
					{
						system("clear");
						printf("Você errou o ataque!");
						skip();
					}
					break;
				case '3':
					if(defesa_oponente == 1)
					{
						system("clear");
						printf("[~] %s alçou voo... Está muito longe para acertar um ataque! [~]",op.nome);
						skip();	
						break;
					}
					if(gd->flechas > 0)
					{
						gd->flechas--;
						velocidade_guardian = rand() % 10;
						velocidade_oponente = rand() % 10;
						if(velocidade_guardian > velocidade_oponente)
						{
							if(op.voador == 1)
							{
								op.vida -= 10;
								if(op.vida > 0)
								{
									system("clear");
									printf("%s perdeu 10 de vida!",op.nome);
									skip();	
								}
								if(op.vida <= 0)
								{
									system("clear");
									printf("%s foi derrotado!",op.nome);
									skip();
									return;
								}
							}
							else
							{
								op.vida -= 5;
								if(op.vida > 0)
								{
									system("clear");
									printf("%s perdeu 5 de vida!",op.nome);
									skip();	
								}
								if(op.vida <= 0)
								{
									system("clear");
									printf("%s foi derrotado!",op.nome);
									skip();
									return;
								}
							}
						}
						else
						{
							system("clear");
							printf("Você errou a flecha!");
							skip();
						}
					}
					else
					{
						system("clear");
						printf("Ao procurar na aljava, Bartira descobriu que não tem mais flechas! Perdeu o turno!");
						skip();
					}
					break;
				case '4':
					defesa_guardian = 1;
					system("clear");
					printf("Você está em guarda!");
					skip();
					break;
				case '5':
					for(i=0;i<10;i++)
					{
						if(gd->mochila[i] == 0) strcpy(itens[i],"<Vazio>");
						else if(gd->mochila[i] == 1) strcpy(itens[i],"Poção de Cura (Guardiã)");
						else if(gd->mochila[i] == 2) strcpy(itens[i],"Poção de Cura (Dragão)");
						else if(gd->mochila[i] == 3) strcpy(itens[i],"Bezerro");
						else if(gd->mochila[i] == 4) strcpy(itens[i],"Fragmento Mágico");
					}
					system("clear");
					printf(MAGENTA "\n|==========| MOCHILA |==========|\n\n" RESET);
					printf(MAGENTA"0.  " RESET "%s\n", itens[0]);
					printf(MAGENTA"1.  " RESET "%s\n", itens[1]);
					printf(MAGENTA"2.  " RESET "%s\n", itens[2]);
					printf(MAGENTA"3.  " RESET "%s\n", itens[3]);
					printf(MAGENTA"4.  " RESET "%s\n", itens[4]);
					printf(MAGENTA"5.  " RESET "%s\n", itens[5]);
					printf(MAGENTA"6.  " RESET "%s\n", itens[6]);
					printf(MAGENTA"7.  " RESET "%s\n", itens[7]);
					printf(MAGENTA"8.  " RESET "%s\n", itens[8]);
					printf(MAGENTA"9.  " RESET "%s\n", itens[9]);
					select = getch();
					num = select - '0';
					if(num >= 0 && num <= 9 && strcmp(itens[num],"Poção de Cura (Guardiã)") == 0)
					{
						if(gd->vida <= 20)
						{
							gd->vida += 10;
							system("clear");
							printf(CIANO "[~] Bartira bebeu a poção e curou 10 de vida! [~]" RESET);
							skip();
						}
						else if(gd->vida > 20 && gd->vida < 30)
						{
							gd->vida = 30;
							system("clear");
							printf(CIANO "[~] Bartira bebeu a poção e curou 10 de vida! [~]" RESET);
							skip();
						}
						else
						{
							system("clear");
							printf(CIANO "[~] Bartira bebeu a poção... Mas já estava com a vida máxima! [~]" RESET);
							skip();
						}
						gd->mochila[num] = 0;
					}
					else if(num >= 0 && num <= 9 && strcmp(itens[num],"Poção de Cura (Dragão)") == 0)
					{
						if(dg->vida <= 5)
						{
							dg->vida += 5;
							system("clear");
							printf(CIANO "[~] %s bebeu a poção e curou 5 de vida! [~]" RESET,dg->nome);
							skip();
						}
						else if(dg->vida > 5 && dg->vida < 10)
						{
							dg->vida = 10;
							system("clear");
							printf(CIANO "[~] %s bebeu a poção e curou 5 de vida! [~]" RESET,dg->nome);
							skip();
						}
						else
						{
							system("clear");
							printf(CIANO "[~] %s bebeu a poção, mas já estava com a vida máxima! [~]" RESET,dg->nome);
							skip();
						}
						gd->mochila[num] = 0;
					}
					else
					{
						system("clear");
						printf(CIANO "[~] Você não pode usar isso agora! [~]" RESET);
						skip();
						printf(CIANO "[~] Desperdiçou seu tempo procurando algo inútil para agora... Perdeu seu turno! [~]" RESET);
						skip();
					}
					break;
				default:
					system("clear");
					printf(CIANO "[~] Bartira não teve tempo de reação! (Usuário inseriu um valor inválido) Perdeu o turno! [~]" RESET);
					skip();
					break;
			}
		}
		
		//Turno do dragão	
		if(perder_vida_dragon > 0)
		{
			dg->vida -= 3;
			perder_vida_dragon--;
			system("clear");
			printf("%s perdeu 3 de vida por condição de batalha!",dg->nome);
			skip();	
		}
		if(dg->vida <= 0)
		{
			system("clear");
			printf("%s deu seu ultimo suspiro... (Dragão zerou a vida)\n\n GAME OVER!",dg->nome);
			skip();
			exit(0);
		}
		if(perder_turno_dragon == 1)
		{
			perder_turno_dragon = 0;
			system("clear");
			printf("%s é incapaz de jogar seu turno! Passou a vez!",dg->nome);
			skip();	
		}
		else
		{
			system("clear");
			printf("O que %s irá fazer?\n\n",dg->nome);
			printf(AMARELO "1. Bola de fogo " VERDE "(5 de dano/60%% de chance de queimar)\n" RESET);
			printf(AMARELO "2. Descarga Elétrica " VERDE "(5 de dano/40%% de chance de paralisar)\n" RESET);
			printf(AMARELO "3. Terremoto " VERDE "(Alvos terrestres recebem 10 de dano/-Velocidade/Alvos voadores não recebem dano/50%% de chance de dobrar o dano.\n" RESET);
			printf(AMARELO "4. Raio de Gelo " VERDE "(O inimigo perde 1 turno.)\n" RESET);
			printf(MAGENTA "\n\n\n\nVIDA (GUARDIÃ): %d/%d\tVIDA (DRAGÃO): %d/%d\tVIDA(INIMIGO): %d\tFLECHAS: %d\n\n" RESET,gd->vida,gd->vida_max,dg->vida,dg->vida_max,op.vida,gd->flechas);
			select = getch();
			
			if(dg->afinidade < 3 && dg->afinidade >= 0 && 1 + rand() % 100 <= 30)
			{
				system("clear");
				printf("%s está rebelde! Não quis te obedecer!",dg->nome);
				skip();	
			}
			else if(dg->afinidade < 0 && 1 + rand() % 100 <= 50)
			{
				gd->vida-=3;
				system("clear");
				printf("%s é maligno! Atacou você, causando 3 de dano!",dg->nome);
				skip();	
			}
			else
			{
				switch(select)
				{
					case '1':
						if(defesa_oponente == 1)
						{
							system("clear");
							printf("[~] %s alçou voo... Está muito longe para acertar um ataque! [~]",op.nome);
							skip();	
							break;
						}
						velocidade_guardian = rand() % 10;
						velocidade_oponente = rand() % 10;
						if(velocidade_guardian > velocidade_oponente)
						{
							op.vida -= 5;
							if(op.vida > 0)
							{
								system("clear");
								printf("%s perdeu 5 de vida!",op.nome);
								skip();	
							}
							if(op.vida <= 0)
							{
								system("clear");
								printf("%s foi derrotado!",op.nome);
								skip();
								return;
							}
							if (rand() % 60 <= 60)
							{
								if(perder_vida_oponente == 0)
								{
									perder_vida_oponente = 3;
									system("clear");
									printf("%s está queimando!",op.nome);
									skip();
								}
							}
						}
						else
						{
							system("clear");
							printf("Você errou o ataque!");
							skip();
						}
						break;
					case '2':
						if(defesa_oponente == 1)
						{
							system("clear");
							printf("[~] %s alçou voo... Está muito longe para acertar um ataque! [~]",op.nome);
							skip();	
							break;
						}
						velocidade_guardian = rand() % 10;
						velocidade_oponente = rand() % 10;
						if(velocidade_guardian > velocidade_oponente)
						{
							op.vida -= 5;
							if(op.vida > 0)
							{
								system("clear");
								printf("%s perdeu 5 de vida!",op.nome);
								skip();	
							}
							if(op.vida <= 0)
							{
								system("clear");
								printf("%s foi derrotado!",op.nome);
								skip();
								return;
							}
							if (rand() % 40 <= 40)
							{
								if(perder_turno_oponente == 0)
								{
									perder_turno_oponente = 1;
									system("clear");
									printf("%s está paralisado!",op.nome);
									skip();
								}	
							}	
						}
						else
						{
							system("clear");
							printf("Você errou o ataque!");
							skip();
						}
						break;
					case '3':
						if(defesa_oponente == 1)
						{
							system("clear");
							printf("[~] %s alçou voo... Está muito longe para acertar um ataque! [~]",op.nome);
							skip();	
							break;
						}
						velocidade_guardian = rand() % 10;
						velocidade_oponente = rand() % 10;
						if(velocidade_guardian > velocidade_oponente)
						{
							if(op.voador == 0)
							{
								if(rand() % 50 <= 50)
								{
									op.vida -= 20;
									system("clear");
									printf("%s perdeu 20 de vida! Dano crítico!",op.nome);
									skip();	
								}
								if(op.vida > 0)
								{
									op.vida -= 10;
									system("clear");
									printf("%s perdeu 10 de vida!",op.nome);
									skip();		
								}
								if(op.vida <= 0)
								{
									system("clear");
									printf("%s foi derrotado!",op.nome);
									skip();
									return;
								}
							}
							else
							{
								system("clear");
								printf("%s é voador e não recebe dano do terremoto!",op.nome);
								skip();	
							}
						}
						else
						{
							system("clear");
							printf("Você errou o ataque!");
							skip();
						}
						break;
					case '4':
						if(defesa_oponente == 1)
						{
							system("clear");
							printf("[~] %s alçou voo... Está muito longe para acertar um ataque! [~]",op.nome);
							skip();	
							break;
						}
						velocidade_guardian = rand() % 10;
						velocidade_oponente = rand() % 10;
						if(velocidade_guardian > velocidade_oponente)
						{
							if(perder_turno_oponente == 0)
							{
								perder_turno_oponente = 1;
								system("clear");
								printf("%s está congelado!",op.nome);
								skip();
							}
							else
							{
								system("clear");
								printf("O oponente já está congelado! O ataque foi inútil!");
								skip();	
							}
						}
						else
						{
							system("clear");
							printf("Você errou o ataque!");
							skip();
						}
						break;
					default: 
						system("clear");
						printf("%s não teve tempo de reação! (Usuário inseriu um valor inválido) Perdeu o turno!",dg->nome);
						skip();
						break;
				}
			}
		}
		
		//Turno do oponente
		if(perder_vida_oponente > 0)
		{
			op.vida -= 3;
			perder_vida_oponente--;
			system("clear");
			printf("%s perdeu 3 de vida por condição de batalha!",op.nome);
			skip();	
		}
		if(op.vida <= 0)
		{
			system("clear");
			printf("%s foi derrotado!",op.nome);
			skip();
			return;
		}
		if(perder_turno_oponente == 1)
		{
			perder_turno_oponente = 0;
			system("clear");
			printf("%s é incapaz de jogar seu turno! Passou a vez!",op.nome);
			skip();	
		}
		else
		{
			switch(oponente)
			{
				case 1: //Zumbi	
					select = (rand() % 10) + 1;
					if(select > 5)
					{
						velocidade_guardian = rand() % 10;
						velocidade_oponente = rand() % 10;
						if(defesa_guardian == 1 && velocidade_oponente > velocidade_guardian)
						{
							gd->vida -= 2;
							system("clear");
							printf("Zumbi mordeu Bartira, mas ela conseguiu defender com o escudo, sofrendo menos dano!");
							skip();
							if(perder_vida_guardian == 0 && 1 + rand() % 50 >= 50)
							{
								perder_vida_guardian = 3;
								system("clear");
								printf("Zumbi contaminou Bartira com Necrose! Ela perderá vida com o tempo.");
								skip();	
							}	
						}
						else if(velocidade_oponente > velocidade_dragon)
						{
							gd->vida -= 5;
							system("clear");
							printf("Bartira foi mordida pelo zumbi, perdendo 5 de vida!");
							skip();
							if(perder_vida_guardian == 0 && 1 + rand() % 50 >= 50)
							{
								perder_vida_guardian = 3;
								system("clear");
								printf("Zumbi contaminou Bartira com Necrose! Ela perderá vida com o tempo.");
								skip();	
							}
						}
						else
						{
							system("clear");
							printf("Zumbi errou o ataque!");
							skip();	
						}
					}
					else
					{
						velocidade_dragon = rand() % 10;
						velocidade_oponente = rand() % 10;
						if(velocidade_oponente > velocidade_dragon)
						{
							dg->vida -= 2;
							system("clear");
							printf("%s foi mordido pelo zumbi, perdendo 2 de vida!",dg->nome);
							skip();
							if(perder_vida_dragon == 0 && 1 + rand() % 50 >= 50)
							{
								perder_vida_dragon = 3;
								system("clear");
								printf("Zumbi contaminou %s com Necrose! Ele perderá vida com o tempo.",dg->nome);
								skip();	
							}
						}
						else
						{
							system("clear");
							printf("Zumbi errou o ataque!");
							skip();	
						}
					}
					
					op.vida -= 1 + rand() % 5;
					system("clear");
					printf("Zumbi está se desmembrando devido a decomposição... perdeu um pouco de vida!");
					skip();
					break;
				case 2: //Esqueleto
					loop = (rand() % 3) + 1;
					count = loop;
					while(loop > 0)
					{
						select = (rand() % 10) + 1;
						if(select > 5)
						{
							velocidade_guardian = rand() % 10;
							velocidade_oponente = rand() % 10;
							if(defesa_guardian == 1 && velocidade_oponente > velocidade_guardian)
							{
								gd->vida -= 2;
								system("clear");
								printf("Esqueleto atingiu Bartira com osso, mas ela conseguiu defender com o escudo, sofrendo menos dano!");
								skip();
							}
							else if(velocidade_oponente > velocidade_guardian)
							{	
								gd->vida -= 5;
								system("clear");
								printf("O esqueleto arremessou um osso do seu corpo em Bartira, causando 5 de dano!");
								skip();
							}
							else
							{
								system("clear");
								printf("Esqueleto errou o ataque!");
								skip();	
							}
						}
						else
						{
							velocidade_dragon = rand() % 10;
							velocidade_oponente = rand() % 10;
							if(velocidade_oponente > velocidade_dragon)
							{
								dg->vida -= 2;
								system("clear");
								printf("O esqueleto arremessou um osso do seu corpo em %s, causando 2 de dano!",dg->nome);
								skip();
							}
							else
							{
								system("clear");
								printf("Esqueleto errou o ataque!");
								skip();	
							}
						}
						loop--;
					}
					
					op.vida -= (1 + rand() % 3)*count;
					system("clear");
					printf("Após tirar ossos do seu corpo, o esqueleto perdeu pontos de vida para cada vez que atacou!");
					skip();
					break;
				case 3: //Harpia
					select = (rand() % 10) + 1;
					if(select > 5)
					{
						velocidade_guardian = rand() % 10;
						velocidade_oponente = rand() % 10;
						if(defesa_guardian == 1 && velocidade_oponente > velocidade_guardian)
						{
							gd->vida -= 2;
							system("clear");
							printf("Harpia cortou Bartira, mas ela conseguiu defender com o escudo, sofrendo menos dano!");
							skip();
						}
						else if(velocidade_oponente > velocidade_guardian)
						{
							gd->vida -= 5;
							system("clear");
							printf("Bartira foi cortada pelas unhas da Harpia, perdendo 5 de vida!");
							skip();
						}
						else
						{
							system("clear");
							printf("Harpia errou o ataque!");
							skip();	
						}
					}
					else
					{
						velocidade_dragon = rand() % 10;
						velocidade_oponente = rand() % 10;
						if(velocidade_oponente > velocidade_dragon)
						{
							dg->vida -= 2;
							system("clear");
							printf("%s foi cortado pelas unhas da Harpia, perdendo 2 de vida!",dg->nome);
							skip();
						}
						else
						{
							system("clear");
							printf("Harpia errou o ataque!");
							skip();	
						}
					}
					
					if(defesa_oponente == 0)
					{
						defesa_oponente = 1;
						system("clear");
						printf("Harpia alçou voo... Está muito longe para acertar um ataque!");
						skip();
						break;
					}
					else
					{
						defesa_oponente = 0;
						system("clear");
						printf("Harpia desceu dos céus... Voltou a ser vulnerável a ataques!");
						skip();
						break;
					}
					break;
				case 4: //Gárgula
					velocidade_guardian = rand() % 10;
					velocidade_oponente = rand() % 10;
					velocidade_dragon = rand() % 10;
					if(defesa_guardian == 1 && velocidade_oponente > velocidade_guardian)
					{
						gd->vida -= 2;
						system("clear");
						printf("Gárgula acertou Bartira, mas ela conseguiu defender com o escudo, sofrendo menos dano!");
						skip();
						
						if(1 + rand() % 100 <= 60)
						{
							perder_turno_guardian = 1;
							perder_turno_dragon = 1;
							system("clear");
							printf("Os golpes petrificantes da Gárgula petrificaram Bártira e %s!",dg->nome);
							skip();	
						} 
					}
					else if(velocidade_oponente > velocidade_guardian)
					{
						gd->vida -= 5;
						system("clear");
						printf("Bartira foi arremessada ao chão pela colisão da Gárgula, perdendo 5 de vida!");
						skip();
						
						if(1 + rand() % 100 <= 60)
						{
							perder_turno_guardian = 1;
							perder_turno_dragon = 1;
							system("clear");
							printf("Os golpes petrificantes da Gárgula petrificaram Bártira e %s!",dg->nome);
							skip();	
						} 
					}
					else
					{
						system("clear");
						printf("Gárgula fez um colisão, mas Bártira desviou!");
						skip();	
					}
					if(velocidade_oponente > velocidade_dragon)
					{
						dg->vida -= 2;
						system("clear");
						printf("%s foi arremessado ao chão pela colisão da Gárgula, perdendo 2 de vida!",dg->nome);
						skip();
						
						if(1 + rand() % 100 <= 60)
						{
							perder_turno_guardian = 1;
							perder_turno_dragon = 1;
							system("clear");
							printf("Os golpes petrificantes da Gárgula petrificaram Bártira e %s!",dg->nome);
							skip();	
						} 
					}
					else
					{
						system("clear");
						printf("Gárgula fez um colisão, mas %s desviou!",dg->nome);
						skip();	
					}
					break;
			}
		}
		if(gd->vida <= 0)
		{
			system("clear");
			printf("Bartira deu seu ultimo suspiro... (Guardiã zerou a vida)\n\n GAME OVER!");
			exit(0);
		}
		if(dg->vida <= 0)
		{
			system("clear");
			printf("%s deu seu ultimo suspiro... (Dragão zerou a vida)\n\n GAME OVER!",dg->nome);
			exit(0);
		}
	}
}

//12- Masmorras (Missão II)
void dungeon(struct Dragon *dg, struct Guardian *gd)
{
	int i, cheio=0;
	
	system("clear");
	printf(VERMELHO "{#} DESAFIO DA MASMORRA {#}\n\n" RESET);
	printf(VERMELHO "~> Enfrente uma série de inimigos e ganhe a recompensa no final!" RESET);
	skip();
	combate(dg,gd);
	combate(dg,gd);
	combate(dg,gd);
	combate(dg,gd);
	combate(dg,gd);
	
	for(i=0;i<10;i++) {if(gd->mochila[i] != 0) cheio++;}
	if(cheio == 10)
	{
		for(i=0;i<10;i++)
		{
			if(gd->mochila[i] != 4)
			{
				gd->mochila[i] = 4;
				system("clear");
				printf(VERDE "[!] Recompensa: Fragmento Mágico [!]" RESET); 
				skip();
				break;
			}
		}	
		system("clear");
		printf(VERDE "[!] Mochila cheia... Mas o fragmento é importante, então um item será descartado. [!]" RESET); 
		skip();
	}
	else
	{
		for(i=0;i<10;i++)
		{
			if(gd->mochila[i] == 0)
			{
				gd->mochila[i] = 4;
				system("clear");
				printf(VERDE "[!] Recompensa: Fragmento Mágico [!]" RESET); 
				skip();
				break;
			}
		}
	}
}

//13- Salvamento de arquivo
void salvar(struct Dragon *dg, struct Guardian *gd)
{
	char nome_arq[100];
	strcpy(nome_arq,dg->nome);
	strcat(nome_arq, ".txt");
	
	FILE *arq = fopen (nome_arq,"w");
		fprintf(arq,"%s\n", dg->nome);
		fprintf(arq,"%s\n", dg->local);
		fprintf(arq,"%d\n", dg->local_codigo);
		fprintf(arq,"%d\n", dg->missao);
		fprintf(arq,"%d\n", dg->item_missao[0]);
		fprintf(arq,"%d\n", dg->item_missao[1]);
		fprintf(arq,"%d\n", dg->item_missao[2]);
		fprintf(arq,"%d\n", dg->item_missao[3]);
		fprintf(arq,"%d\n", dg->item_missao[4]);
		fprintf(arq,"%d\n", dg->dia);
		fprintf(arq,"%d\n", dg->vida);
		fprintf(arq,"%d\n", dg->vida_max);
		fprintf(arq,"%d\n", dg->afinidade);
		fprintf(arq,"%d\n", dg->saciez);
		fprintf(arq,"%d\n", dg->integridade_filhote);
		fprintf(arq,"%d\n", gd->vida);
		fprintf(arq,"%d\n", gd->vida_max);
		fprintf(arq,"%d\n", gd->flechas);
		fprintf(arq,"%d\n", gd->mochila[0]);
		fprintf(arq,"%d\n", gd->mochila[1]);
		fprintf(arq,"%d\n", gd->mochila[2]);
		fprintf(arq,"%d\n", gd->mochila[3]);
		fprintf(arq,"%d\n", gd->mochila[4]);
		fprintf(arq,"%d\n", gd->mochila[5]);
		fprintf(arq,"%d\n", gd->mochila[6]);
		fprintf(arq,"%d\n", gd->mochila[7]);
		fprintf(arq,"%d\n", gd->mochila[8]);
		fprintf(arq,"%d\n", gd->mochila[9]);
	fclose(arq);
}

//14- Carregamento de arquivo
void carregar(char *nome_dragon, struct Dragon *dg, struct Guardian *gd)
{
	char nome_arq[100];
	char temp_nome[100];
	strcpy(nome_arq,nome_dragon);
	strcat(nome_arq, ".txt");
	
	FILE *arq = fopen (nome_arq,"r");
		if (arq == NULL) 
		{
			system("clear");
        	printf("Não existe nenhum salvamento com esse nome!");
        	skip();
        	return;
    	}
		fscanf(arq,"%s", temp_nome);
		dg->nome = malloc(strlen(temp_nome) + 1);
		strcpy(dg->nome, temp_nome);
		fscanf(arq," %[^\n]", dg->local);
		fscanf(arq,"%d", &dg->local_codigo);
		fscanf(arq,"%d", &dg->missao);
		fscanf(arq,"%d", &dg->item_missao[0]);
		fscanf(arq,"%d", &dg->item_missao[1]);
		fscanf(arq,"%d", &dg->item_missao[2]);
		fscanf(arq,"%d", &dg->item_missao[3]);
		fscanf(arq,"%d", &dg->item_missao[4]);
		fscanf(arq,"%d", &dg->dia);
		fscanf(arq,"%d", &dg->vida);
		fscanf(arq,"%d", &dg->vida_max);
		fscanf(arq,"%d", &dg->afinidade);
		fscanf(arq,"%d", &dg->saciez);
		fscanf(arq,"%d", &dg->integridade_filhote);
		fscanf(arq,"%d", &gd->vida);
		fscanf(arq,"%d", &gd->vida_max);
		fscanf(arq,"%d", &gd->flechas);
		fscanf(arq,"%d", &gd->mochila[0]);
		fscanf(arq,"%d", &gd->mochila[1]);
		fscanf(arq,"%d", &gd->mochila[2]);
		fscanf(arq,"%d", &gd->mochila[3]);
		fscanf(arq,"%d", &gd->mochila[4]);
		fscanf(arq,"%d", &gd->mochila[5]);
		fscanf(arq,"%d", &gd->mochila[6]);
		fscanf(arq,"%d", &gd->mochila[7]);
		fscanf(arq,"%d", &gd->mochila[8]);
		fscanf(arq,"%d", &gd->mochila[9]);
		
	fclose(arq);
}

//15- Final do dia
void dia(int *hora, struct Dragon *dg, struct Guardian *gd)
{
	int i, select, alimentado = 0;
	if(*hora >= 24)
	{
		*hora = 1;
		dg->dia++;
		salvar(dg,gd);
		system("clear");
		printf(CIANO "[~] DIA %d COMPLETO! [~]" RESET,dg->dia);
		skip();
		printf(CIANO "[~] %s precisa se alimentar agora... Gostaria de alimentar %s hoje? [~]\n\n" RESET,dg->nome,dg->nome);
		printf(AMARELO "1. Dar bezerro para %s\n" RESET,dg->nome);
		printf(AMARELO "2. Não alimentar \n" RESET);
		select = getch();
		switch(select)
		{
			case '1':
				for(i=0;i<10;i++)
				{
					if(gd->mochila[i] == 3)
					{
						gd->mochila[i] = 0;
						alimentado = 1;
						dg->saciez++;
						system("clear");
						printf(VERDE "[!] Você alimentou %s! (+Saciez) [!]\n\n" RESET,dg->nome);
						skip();
						break;
					}
				}
				if(alimentado == 0)
				{
					dg->saciez--;
					system("clear");
					printf(VERMELHO "[~] Você não tem bezerros o suficiente! %s não foi alimentado! (-Saciez) [~]\n\n" RESET,dg->nome);
					skip();
				}
				break;
			case '2':
				dg->saciez--;
				system("clear");
				printf(VERMELHO "[~] %s não foi alimentado! (-Saciez) [~]\n\n" RESET,dg->nome);
				skip();		
		}
		if(dg->vida <= 5)
		{
			dg->integridade_filhote--;
			system("clear");
			printf(VERMELHO "[~] Você deixou %s se ferir muito! (-Integridade) [~]\n\n" RESET,dg->nome);
			skip();	
		}
		else
		{
			dg->integridade_filhote++;
			system("clear");
			printf(VERDE "[!] %s está com poucas feridas ou nenhuma! (+Integridade) [!]\n\n" RESET,dg->nome);
			skip();	
		}
		
		if(dg->afinidade > 3) dg->afinidade = 3;
		if(dg->afinidade < -3) dg->afinidade = -3;
		if(dg->saciez > 3) dg->saciez = 3;
		if(dg->saciez < 0) dg->saciez = 0;
		if(dg->integridade_filhote > 3) dg->integridade_filhote = 3;
		if(dg->integridade_filhote < 0) dg->integridade_filhote = 0;
		
		if(dg->saciez == 3)
		{
			dg->afinidade++;
		}
		else
		{
			dg->afinidade--;
		}
		if(dg->integridade_filhote == 3)
		{
			dg->afinidade++;
		}
		else
		{
			dg->afinidade--;
		}
		
		if(dg->afinidade == 3)
		{
			system("clear");
			printf(VERDE "[~] %s gosta muito de você! Ele é fiel a ti. [~]\n\n" RESET,dg->nome);
			skip();	
		}
		else if(dg->afinidade < 3 && dg->afinidade >= 0)
		{
			system("clear");
			printf(AMARELO "[~] %s está rebelde. Irá te desobedecer! [~]\n\n" RESET,dg->nome);
			skip();	
		}
		else
		{
			system("clear");
			printf(VERMELHO "[~] %s é maligno. Ele está muito rebelde e perigoso! [~]\n\n" RESET,dg->nome);
			skip();	
		}
	}
}

//16- Localização e Mapa
void Local(int *hora, struct Dragon *dg, struct Guardian *gd)  
{
	srand(time(NULL)); 
	int select;
	char p1,p2,p3,p4;
	if(dg->local_codigo == 1) {strcpy(dg->local,"Planície do Sol Nascente"); p1 = 'X';} else{p1 = ' ';}
	if(dg->local_codigo == 2) {strcpy(dg->local,"Montanhas Traiçoeiras"); p2 = 'X';} else{p2 = ' ';}
	if(dg->local_codigo == 3) {strcpy(dg->local,"Lagoa Sombria"); p3 = 'X';} else{p3 = ' ';}
	if(dg->local_codigo == 4) {strcpy(dg->local,"Baía da Caveira"); p4 = 'X';} else{p4 = ' ';}
	system("clear");
    
    switch(dg->missao)
    {
    	case 1:
    		p2 = '!';
    		break;
    	case 2:
    		if(dg->item_missao[0]==0) p1 = '!';
			if(dg->item_missao[1]==0) p3 = '!';
			if(dg->item_missao[2]==0) p4 = '!';
    		break;
    	case 21:
    		if(dg->item_missao[3]==0) p2 = '!';
    		break;
    	case 3:
    		if(dg->item_missao[4]==0) p4 = '!';
    		break;
	}
	
    while(1)
	{
		printf(MAGENTA "\n |==========| DIA: %d |==========| HORA: %02d:00 |==========|\n\n" RESET,dg->dia,*hora);
		
		// Linha 1
		printf("               +-------------+-----------+\n");
		printf("  " VERDE "       " RESET "      ¦ " AMARELO "    [%c]  " RESET "   ¦" VERMELHO "    [%c]  " RESET "  ¦\n",p3,p4);
		printf("               ¦    Lagoa    ¦  Baía da  ¦\n");
		printf("               ¦   Sombria   ¦  Caveira  ¦\n");
		printf("+--------------+-------------+-----------+\n");
		
		// Linha 2
		printf("¦ " CIANO "    [%c]  " RESET "    ¦ " MAGENTA "    [%c]  " RESET "   ¦ " VERDE "       " RESET " \n",p1,p2);
		printf("¦ Planície do  ¦  Montanhas  ¦          \n");
		printf("¦ Sol Nascente ¦ Traiçoeiras ¦\n");
		printf("+--------------+-------------+\n");
		
		printf(VERDE "~> Localização atual:" VERMELHO " %s.\n\n",dg->local);
		printf(CIANO "O que deseja fazer? \n");
	    switch(dg->local_codigo)
	    {
	    	case 1:
			    printf(AMARELO "1. Ir para a Montanhas Traiçoeiras \n");
			    printf(AMARELO "2. Estado da Guardiã \n");
			    printf(AMARELO "3. Estado do Dragão \n");
			    printf(AMARELO "4. Ver Missão \n");
			    printf(AMARELO "5. Ver/Usar Itens \n");
			    select = getch();
			    system("clear");
			    switch(select)
			    {
			    	case '1':
			    		*hora += 1 + rand() % 4;
			    		dia(hora,dg,gd);
			    		dg->local_codigo = 2;
			    		return;
			    	case '2':
			    		estado_guardian(gd);
			    		break;
			    	case '3':
			    		estado_dragon(dg);
			    		break;
			    	case '4':
			    		missao(dg);
			    		break;
			    	case '5':
			    		itens(dg,gd);
			    		break;	
				}
			    break;
			case 2:
				printf(AMARELO "1. Voltar para a Planície do Sol Nascente \n");
			    printf(AMARELO "2. Ir para o Lagoa Sombria \n");
			    printf(AMARELO "3. Estado da Guardiã \n");
			    printf(AMARELO "4. Estado do Dragão \n");
			    printf(AMARELO "5. Ver Missão \n");
			    printf(AMARELO "6. Ver/Usar Itens \n");
			    select = getch();
			    system("clear");
			    switch(select)
			    {
			    	case '1':
			    		*hora += 1 + rand() % 4;
			    		dia(hora,dg,gd);
			    		dg->local_codigo = 1;
			    		return;
			    	case '2':
			    		*hora += 1 + rand() % 4;
			    		dia(hora,dg,gd);
			    		dg->local_codigo = 3;	
			    		return;
		    		case '3':
		    			estado_guardian(gd);
			    		break;
			    	case '4':
			    		estado_dragon(dg);
			    		break;
			    	case '5':
			    		missao(dg);
			    		break;
			    	case '6':
			    		itens(dg,gd);
			    		break;	
				}
			    break;
			case 3:
				printf(AMARELO "1. Voltar para a Montanhas Traiçoeiras \n");
			    printf(AMARELO "2. Ir para a Baía da Caveira \n");
			    printf(AMARELO "3. Estado da Guardiã \n");
			    printf(AMARELO "4. Estado do Dragão \n");
			    printf(AMARELO "5. Ver Missão \n");
			    printf(AMARELO "6. Ver/Usar Itens \n");
			    select = getch();
			    system("clear");
			    switch(select)
			    {
			    	case '1':
			    		*hora += 1 + rand() % 4;
			    		dia(hora,dg,gd);
			    		dg->local_codigo = 2;
			    		return;
			    	case '2':
			    		*hora += 1 + rand() % 4;
			    		dia(hora,dg,gd);
			    		dg->local_codigo = 4;	
			    		return;
		    		case '3':
		    			estado_guardian(gd);
		    			break;
			    	case '4':
			    		estado_dragon(dg);
			    		break;
			    	case '5':
			    		missao(dg);
			    		break;
			    	case '6':
			    		itens(dg,gd);
			    		break;	
				}
			    break;
			case 4:
				printf(AMARELO "1. Voltar para Lagoa Sombria \n");
			    printf(AMARELO "2. Estado da Guardiã \n");
			    printf(AMARELO "3. Estado do Dragão \n");
			    printf(AMARELO "4. Ver Missão \n");
			    printf(AMARELO "5. Ver/Usar Itens \n");
			    select = getch();
			    system("clear");
			    switch(select)
			    {
			    	case '1':
			    		*hora += 1 + rand() % 4;
			    		dia(hora,dg,gd);
			    		dg->local_codigo = 3;
			    		return;
		    		case '2':
		    			estado_guardian(gd);
						break;
					case '3':
						estado_dragon(dg);
						break;
					case '4':
			    		missao(dg);
			    		break;
			    	case '5':
			    		itens(dg,gd);
			    		break;
				}
			    break;
		}
	}
}

//17- Desenvolvimento do Jogo
void Game (struct Dragon *dg,struct Guardian *gd) 
{
	int i,hora=1,select;
	int dialogo = 0, fragmento = 0;
	if(dg->dia == 1)
	{
		hora=1;
		system("clear");
		printf(CIANO "[~] Imperador Anarok te exilou para as terras indesejadas. Explore os ambientes para coletar recursos e sobreviva enquanto cuida do seu dragão filhote. [~]\n");
		skip();
		printf(MAGENTA "[@] Bártira: Posso estar ficando louca... Mas vi uma estrela cadente cair naquelas montanhas... [@]\n\n" RESET);
		printf(VERDE "[!] MISSÃO NOVA RECEBIDA: Achar a estrela cadente: Vá para as Montanhas traiçoeiras [!]\n\n" RESET);
		dg->missao = 1;
		skip();
	}
	
    while(1)
    {
		Local(&hora,dg,gd);
		combate(dg,gd);
		recompensa(dg,gd);
		
		//Ao chegar no ponto da Missão I
		if(dg->local_codigo == 2 && dg->missao == 1)
		{
			system("clear");
			printf(MAGENTA "[@] BARTIRA: Que escalada hein, %s! Estou morta de cansada... Queria tanto que você fosse adulto para me carregar voando... [@]\n",dg->nome);
			skip();
			system("clear");
			printf(VERDE "[@] %s: Rrrr... [@]\n",dg->nome);
			skip();
			system("clear");
			printf(MAGENTA "[@] BARTIRA: Ei! Que barulho é esse? Acho que está vindo dessa cratera. [@]\n");
			skip();
			system("clear");
			printf(CIANO "[~] Ao checar o barulho na cratera, Bartira acha uma criatura deveras estranha... Tinha pelos vermelhos e grandes pernas. [~]\n");
			skip();
			system("clear");
			printf(VERMELHO "[@] ???: Estrela cadente? Sei que sou incrível, mas essa foi uma comparação deveras incomum... [@]\n");
			skip();
			system("clear");
			printf(CIANO "[~] Bartira aponta sua espada em direção a criatura, com uma postura ofensiva e desconfiada [~]\n");
			skip();
			system("clear");
			printf(MAGENTA "[@] BARTIRA: Afinal, que tipo de monstro é você? Foi você que caiu do céu? [@]\n");
			skip();
			system("clear");
			printf(VERMELHO "[@] ???: Que decadência... De um rico, famoso e lindo, para um 'monstro' sendo subjulgado por um instrumento métalico arcaico... [@]\n");
			skip();
			system("clear");
			printf(VERMELHO "[@] ???: Permita me apresentar, ser primitivo... Me chamo Parag, o Mercador Espacial. Visito planeta em planeta para vender minhas bugigangas, por um preço altíssimo. [@]\n");
			skip();
			system("clear");
			printf(CIANO "[~] Um pouco mais atrás, Bartira vê uma espécie de 'cachorro' com um olho e duas bocas. Parecia está urinando na bolsa do mercador. [~]\n");
			skip();
			system("clear");
			printf(VERMELHO "[@] Parag: AÇU! O QUE PENSA QUE ESTA FAZENDO! VAI ACABAR DESTRUINDO MINHA MERCADORIA! [@]\n");
			skip();
			system("clear");
			printf(MAGENTA "[@] BARTIRA: Deixe-me advinhar, deve ser seu fiel escudeiro na qual você divide o mesmo e único neurônio? [@]\n");
			skip();
			system("clear");
			printf(VERMELHO "[@] Parag: Um pouco mais de respeito, espécie da era barroca! Este é um alienigena de altíssima perícia, capaz de rastrear objetos mágicos de alto valor. [@]\n");
			skip();
			system("clear");
			printf(MAGENTA "[@] BARTIRA: Não se ofenda, Parag. Também tenho um grande companheiro... Ele se chama %s! [@]\n",dg->nome);
			skip();
			system("clear");
			printf(VERDE "[@] %s: Krrrk! [@]\n",dg->nome);
			skip();
			system("clear");
			printf(VERMELHO "[@] Parag: Vejo que também tens um excepcional ser mítico... [@]\n");
			skip();
			system("clear");
			printf(CIANO "[~] Parag fica um pouco em silêncio, como se estivesse avaliando e refletindo profundamente. [~]\n");
			skip();
			system("clear");
			printf(VERMELHO "[@] Parag: Já me decidi, ser troglodita... Você me será útil. [@]\n");
			skip();
			system("clear");
			printf(MAGENTA "[@] BARTIRA: Do que é que você está falando? E pare de me chamar dessas coisas... Meu nome é Bartira! A guardiã do último Dragão! A quem vai derrotar Anarok e seu exército maléfico! [@]\n");
			skip();
			system("clear");
			printf(VERMELHO "[@] Parag: Ah! Perfeito, já temos até uma moeda de troca... [@]\n");
			skip();
			system("clear");
			printf(MAGENTA "[@] BARTIRA: Você está me estressando perna-de-pau! Fala logo o que você quer! [@]\n");
			skip();
			system("clear");
			printf(VERMELHO "[@] Parag: Açu me revelou os locais exatos de 3 fragmentos mágicos que se escondem nesse mundo. Eles possuem um valor grande para meus negócios... [@]\n");
			skip();
			system("clear");
			printf(VERMELHO "[@] Parag: Apesar de ser uma criatura superior e intelectual, não possuo nem um pouco de bravura e nem de força, diferente do que você e seu dragão demonstram... [@]\n");
			skip();
			system("clear");
			printf(VERMELHO "[@] Parag: Se me trouxer esses 3 fragmentos, lhe darei a localização exata do portal para o castelo de Anarok. [@]\n");
			skip();
			system("clear");
			printf(MAGENTA "[@] BARTIRA: Então você conhece Anarok? [@]\n");
			skip();
			system("clear");
			printf(VERMELHO "[@] Parag: Oh, minha cara! Sou um homem de negócios... A pergunta certa seria quem eu não conheço... [@]\n");
			skip();
			system("clear");
			printf(VERMELHO "[@] Parag: Cheguei a vender algumas coisas para ele, mas não faço amizades, apenas me posiciono quando o assunto é me favorecer, claro... [@]\n");
			skip();
			system("clear");
			printf(VERMELHO "[@] Parag: Então, negócio fechado? [@]\n");
			skip();
			system("clear");
			printf(MAGENTA "[@] BARTIRA: Fui exilada para essas terras, então não tenho muita escolha... Estou perdida e preciso de uma orientação. [@]\n");
			skip();
			system("clear");
			printf(MAGENTA "[@] BARTIRA: Trato feito, Parag. [@]\n");
			skip();
			system("clear");
			printf(VERDE "[!] MISSÃO NOVA RECEBIDA: Coletar todos os 3 fragmentos mágicos [!]\n\n" RESET);
			dg->missao = 2;
			salvar(dg,gd);
			skip();
		}
		
		//Ao chegar na masmorra da Planície do Sol Nascente
		else if(dg->local_codigo == 1 && dg->missao == 2 && dg->item_missao[0] == 0)
		{
			system("clear");
			printf(CIANO "[~] Gostaria de entrar na masmorra para procurar pelo fragmento? [~]\n" VERMELHO "(ATENÇÃO: LOCAL DE ALTO RISCO. MULTIPLOS INIMIGOS. ENTRE APENAS SE ESTIVER REALMENTE PREPARADO.)\n\n" RESET);
			printf(AMARELO"1. Entrar na masmorra\n");
			printf("2. Ir embora"RESET);
			select = getch();
			if (select == '1') {dungeon(dg,gd); hora += 5;}; 
			dg->item_missao[0] = 1;
		}	
		
		//Ao chegar na masmorra da Lagoa Sombria
		else if(dg->local_codigo == 3 && dg->missao == 2 && dg->item_missao[1] == 0)
		{
			system("clear");
			printf(CIANO "[~]Gostaria de entrar na masmorra para procurar pelo fragmento? [~]\n" VERMELHO "(ATENÇÃO: LOCAL DE ALTO RISCO. MULTIPLOS INIMIGOS. ENTRE APENAS SE ESTIVER REALMENTE PREPARADO.)\n\n" RESET);
			printf(AMARELO"1. Entrar na masmorra\n");
			printf("2. Ir embora"RESET);
			select = getch();
			if (select == '1') {dungeon(dg,gd); hora += 5;};
			dg->item_missao[1] = 1;
		}
		
		//Ao chegar na masmorra da Baía da Caveira
		else if(dg->local_codigo == 4 && dg->missao == 2 && dg->item_missao[2] == 0)
		{
			system("clear");
			printf(CIANO "[~] Gostaria de entrar na masmorra para procurar pelo fragmento? [~]\n" VERMELHO "(ATENÇÃO: LOCAL DE ALTO RISCO. MULTIPLOS INIMIGOS. ENTRE APENAS SE ESTIVER REALMENTE PREPARADO.)\n\n" RESET);
			printf(AMARELO"1. Entrar na masmorra\n");
			printf("2. Ir embora"RESET);
			select = getch();
			if (select == '1') {dungeon(dg,gd); hora += 5;};
			dg->item_missao[2] = 1;
		}
		
		//Ao coletar todos os fragmentos
		if(dg->item_missao[0] == 1 && dg->item_missao[1] == 1 && dg->item_missao[2] == 1 && dialogo == 0)
		{
			dialogo = 1;
			dg->missao = 21;
			salvar(dg,gd);
			system("clear");
			printf(MAGENTA "[@] BARTIRA: Perfeito! Consegui todos os fragmentos, agora preciso voltar para Parag nas montanhas traiçoeiras. [@]" RESET);
			skip();
		}
		
		//Ao entregar os fragmentos para Parag
		if(dg->local_codigo == 2 && dg->missao == 21 && dg->item_missao[3] == 0)
		{
			for(i=0;i<10;i++)
			{
				if(gd->mochila[i] == 4 && fragmento <= 2)
				{
					gd->mochila[i] = 0;
					system("clear");
					fragmento++;
				}
			}
			system("clear");
			printf(MAGENTA "[@] BARTIRA: Aqui está, Parag. [@]" RESET);
			skip();
			system("clear");
			printf(VERMELHO "[@] PARAG: Incrível! Você realmente conseguiu! Fascinante! [@]" RESET);
			skip();
			system("clear");
			printf(MAGENTA "[@] BARTIRA: Deixe de enrolação Parag. Agora cumpra sua parte do acordo. [@]" RESET);
			skip();
			system("clear");
			printf(VERMELHO "[@] PARAG: Sou uma criatura interesseira? Talvez. Odiada? Bastante. Mas sou honesto, não se preocupe. [@]" RESET);
			skip();
			system("clear");
			printf(VERMELHO "[@] PARAG: No final do desfiladeiro da Baía da Caveira, lá está o portal que te leva direto para o castelo, mas cuidado... [@]" RESET);
			skip();
			system("clear");
			printf(VERMELHO "[@] PARAG: Um rapaz bem grande vigia esse local dia e noite... E lá você saberá o porquê desse local se chamar de 'Baía da Caveira'. [@]" RESET);
			skip();
			system("clear");
			printf(VERMELHO "[@] PARAG: Mas como você é dessas que não tem muito amor a vida, vá em frente, só não acho que vai muito longe... Sem querer gorar. [@]" RESET);
			skip();
			system("clear");
			printf(VERMELHO "[@] PARAG: Açu mais uma vez vai marcar a localização exata no seu mapa, já que o portal é mágico, obviamente. [@]" RESET);
			skip();
			system("clear");
			printf(CIANO "[~] Açu está de cócoras encostado a parede prestes a fazer suas necessidades, quando escuta seu dono chamando seu nome, e automaticamente levanta suas seis orelhas. [~]" RESET);
			skip();
			system("clear");
			printf(VERMELHO "[@] PARAG: É... Ele fará isso, assim que terminar o que começou... [@]" RESET);
			skip();
			system("clear");
			printf(CIANO "[~] Passam-se algumas horas. Parag arruma suas coisas e se despede de Bartira [~]" RESET);
			skip();
			system("clear");
			printf(VERMELHO "[@] PARAG: Bom, foi um prazer te conhecer, Bartoloméia. Mas agora com os fragmentos preciso partir para vender o mais rápido possível... [@]" RESET);
			skip();
			system("clear");
			printf(MAGENTA "[@] BARTIRA: Bartoloméia? Ah, enfim... [@]" RESET);
			skip();
			system("clear");
			printf(VERMELHO "[@] PARAG: Ainda voltarei para te recompensar melhor... Assim que tiver algum tempo... Recomendo não se iludir tanto, pois eu nunca tenho tempo. Adeus! [@]" RESET);
			skip();
			system("clear");
			printf(CIANO "[~] Em um súbito impulso luminoso, Açu se transforma em uma luz laranja que envolve Parag, e dispara em direção ao céu, sumindo diante dos seus olhos. [~]" RESET);
			skip();
			system("clear");
			printf(MAGENTA "[@] BARTIRA: Bem, acho que de 'Troglodita' para 'Bartoloméia' já é uma evolução... Quem sabe possamos ser bons amigos no futuro. [@]" RESET);
			skip();
			salvar(dg,gd);
			system("clear");
			printf(VERDE "[!] MISSÃO NOVA RECEBIDA: Entrar no Portal para o Castelo de Anarok [!]\n\n" RESET);
			dg->missao = 3;
			dg->item_missao[3] = 1;
			skip();
		}
		
		//Ao entrar no desfiladeiro para o portal (FINAL)
		if(dg->local_codigo == 4 && dg->missao == 3 && dg->item_missao[4] == 0)
		{
			printf(VERMELHO "~> Bem no final do desfiladeiro, você vê uma gigantesca criatura esquelética. As placas a metros de distância denunciam: 'NÃO SE APROXIME! O GUARDIÃO CAVEIRA MATA TODOS QUE OUSAM SE APROXIMAR.' Deseja se aproximar?" RESET);
			printf(AMARELO "\n\n1. Sim\n2. Ainda não...\n" RESET);
			select = getch();
			if (select == '1') boss(dg,gd);
			dg->item_missao[4] = 1;
			system("clear");
			printf(CIANO "{~} O Gigante esquelético desmorona na frente dos seus olhos, dando passagem para o portal. {~}\n\n" RESET);
			skip();
			system("clear");
			printf(CIANO "{~} Ao atravessar o portal, você encontra um acampamento com uma bandeira conhecida. Você retornou ao seu clã. {~}\n\n" RESET);
			skip();
			system("clear");
			printf(CIANO "{@} BARTIRA: Não posso acreditar... É o meu povo... E eles resistem como nunca... [@]\n\n" RESET);
			skip();
			system("clear");
			printf(CIANO "{~} Após a ditadura do imperador Anarok, pequenas e numéricas bases de resistência foram espalhadas ao redor do castelo. {~}\n\n" RESET);
			skip();
			system("clear");
			printf(CIANO "{~} Todos eles estavam te esperando. A exilada prometida. A que trará esperança com as chamas dracônicas... {~}\n\n" RESET);
			skip();
			system("clear");
			printf(CIANO "{~} A Guardiã do Dragão. {~}\n\n" RESET);
			skip();
			system("clear");
			printf(CIANO "{~} Criado por: Jean Marota da Silva {~}\n\n" RESET);
			skip();
			system("clear");
			printf(CIANO "{~} PARABÉNS! VOCÊ CONCLUIU A VERSÃO DEMO EM %d DIAS! {~}\n\n" RESET,dg->dia);
			exit(0);
		}
	}
}

//18- Introdução
void Intro(struct Dragon *dg,struct Guardian *gd) 
{
	setlocale(LC_ALL, "");
    int i;
    char temp[100];
    system("clear");
    
    printf(CIANO "[~] Você é Bartira, a guardiã do último dragão. Proteja-o  \n");
	printf(CIANO "contra as forças maléficas de Anarok em uma terra infestada \n");
	printf(CIANO "pelo mal. [~]\n");
    skip();
    printf(CIANO "[~] Seu dragão ainda é um filhote. Que nome você gostaria de dar a ele? [~]\n\n" RESET);
	printf(AMARELO "Nome: " RESET);
	
	scanf(" %[^\n]", temp);
	getchar(); // Limpa o '\n' deixado pelo scanf
	for (i = 0; temp[i] != '\0'; i++) 
	{
		temp[i] = toupper(temp[i]);
	}
	dg->nome = malloc(strlen(temp) + 1);
	strcpy(dg->nome, temp);
	
	strcpy(dg->local,"NULL");
	dg->local_codigo = 1;
	dg->missao = 1;
	dg->item_missao[0] = 0;
	dg->item_missao[1] = 0;
	dg->item_missao[2] = 0;
	dg->item_missao[3] = 0;
	dg->item_missao[4] = 0;
	dg->dia = 1;
	dg->vida = 10;
	dg->vida_max = 10;
	dg->saciez = 0;   
	dg->integridade_filhote = 0;   
	dg->afinidade = 3;
	
	gd->vida = 30;
	gd->vida_max = 30;
	gd->flechas= 0;
	gd->mochila[0]= 0;
	gd->mochila[1]= 0;
	gd->mochila[2]= 0;
	gd->mochila[3]= 0;
	gd->mochila[4]= 0;
	gd->mochila[5]= 0;
	gd->mochila[6]= 0;
	gd->mochila[7]= 0;
	gd->mochila[8]= 0;
	gd->mochila[9]= 0;
	
	salvar(dg,gd); 
	Game(dg,gd); 
}

//19- Menu inicial
void Menu(struct Dragon *dg,struct Guardian *gd) 
{
    setlocale(LC_ALL, "");
    int select,i;
    char nome_dragon[50];
    
    while(1)
    {
    	system("clear");
	    printf("\n\n");
	    printf(CIANO "+----------------------------------------------+\n");
	    printf("¦                                              ¦\n");
	    printf("¦      " MAGENTA "  D R A G O N   G U A R D I A N   " CIANO "      ¦\n");
	    printf("¦                                              ¦\n");
	    printf("+----------------------------------------------+\n" RESET);
	    printf("\n");
	
	    printf(AMARELO "               [1] Novo Jogo\n");
	    printf("               [2] Carregar Jogo\n");
	    printf("               [3] Tutorial\n");
	    printf("               [0] Sair\n" RESET);
	    select = getch(); 
	    switch(select)
	    {
	    	case '1':
	    		Intro(dg,gd); 
	    		break;
	    	case '2':
	    		system("clear");
	    		printf("Qual o nome do seu dragão?\n\nNome: ");
	    		scanf(" %[^\n]",nome_dragon);
	    		getchar();
	    		for (i = 0; nome_dragon[i] != '\0'; i++) 
				{
	        		nome_dragon[i] = toupper(nome_dragon[i]);
	    		}
	    		carregar(nome_dragon,dg,gd); 
	    		if(dg->dia == 0)
	    		{
	    			break;
				}
				else
				{
					Game(dg,gd); 
				}
	    		break;
	    	case '3':
	    		system("clear");
	    		printf(AMARELO "[~] Explore os ambientes e colete recursos. Cada local te recompensa com um item diferente." RESET);
	    		skip();
	    		system("clear");
	    		printf(AMARELO "[~] Cuide do seu dragão. Sua afinidade decide o quão obediente ele é a você." RESET);
	    		skip();
	    		system("clear");
	    		printf(AMARELO "[~] Para aumentar a afinidade, deixe os índices de integridade e saciez sempre em 3." RESET);
	    		skip();
	    		system("clear");
	    		printf(AMARELO "[~] Saciez aumenta alimentando ele com bezerros, integridade com a vida acima de 50% ao final de cada dia." RESET);
	    		skip();
	    		system("clear");
	    		printf(AMARELO "[~] Passar de um lugar para outro consome tempo (1~4 horas)." RESET);
	    		skip();
	    		system("clear");
	    		printf(AMARELO "[~] Faça os objetivos, colete recursos, poções e se prepare para as masmorras!" RESET);
	    		skip();
	    		break;
	    	case '0':
	    		exit(0);
		}
	}
}

//20- Main
int main()
{
    setlocale(LC_ALL, "");
	struct Dragon dg = {0};
	struct Guardian gd = {0};
	Menu(&dg,&gd);
    if (dg.nome != NULL)
	{
		free(dg.nome);	
	}
    return 0;
}
