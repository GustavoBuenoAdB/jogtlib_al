#include "sprite.h"
#include "../defs.h"
#include "../id/id.h"
#include <stdio.h>
#include <stdlib.h>

ArvID* ids_Spr = PTR_NULO;

Sprite* cria_Sprite(char* nome)
{
	Sprite* spr = (Sprite*) malloc(sizeof(Sprite));

	if (!spr)
		return (PTR_NULO);

	int tam_str = 0;
	while ( nome[tam_str] != '\0')
		tam_str++;
	
	(spr -> nome) = (char*) malloc(sizeof(char) * tam_str);

	if (!(spr -> nome))
	{
		free(spr);
		return (PTR_NULO);
	}

	if (ids_Spr == PTR_NULO)
		ids_Spr = cria_ArvID();
	adiciona_ArvID(ids_Spr, nome, ((void*)spr));

	for (int i = 0 ; i < tam_str ; i++)
		(spr -> nome)[i] = nome[i];
	
	(spr -> img) = PTR_NULO;
	(spr -> alt) = 0;
	(spr -> lar) = 0;

	return (spr);
}
void carrega_Sprite(Sprite* spr, char* nome_arq)
{
	FILE* arq = fopen(nome_arq, "r");
	if (!arq)
	{
		// erro ao abrir o .spr
		return;	
	}
	int lar, alt;
	char fnd;

	fscanf(arq, "%d%c%d", &lar, &fnd, &alt);
	
	// Alocando memoria para a imagem da Sprite
	(spr -> img) = (char**) malloc((sizeof(char*)) * (alt));

	if (!(spr -> img))
	{
		// erro (falha ao tentar alocar memoria para dados da sprite)
		return;
	}
	for (int i = 0 ; i < alt ; i++)
	{
		(spr -> img)[i] = (char*) malloc((sizeof(char)) * (lar));
		if (!((spr -> img)[i]))
		{
			// erro (falha ao tentar alocar memoria para dados da sprite)
			for (int j = (i - 1) ; j > 0 ; j--)
				free((spr -> img)[j]);
			return;
		}
	}

	(spr -> lar) = lar;
	(spr -> alt) = alt;
	(spr -> fnd) = fnd;

	// Preenchendo a memória alocada
	for(int y = 0 ; y < alt ; y++)
	{
		fgetc(arq); //pegando o \n
		for (int x = 0 ; x < lar ; x++)
			(spr -> img)[y][x] = fgetc(arq);
		
	}
}
void destroi_Sprite(Sprite* spr)
{
	if (!spr || !(spr -> img))
	return;

	for (int i = 0 ; i < (spr -> alt) ; i++)
	{
		for (int j = 0 ; j < (spr -> lar) ; j++)
		{
			free (spr -> img);
			(spr -> img) = PTR_NULO;
		}
	}
	free (spr);
	spr = PTR_NULO;
}

Sprite* encontra_Sprite(char* nome)
{
	return ((Sprite*) procura_ArvID(ids_Spr, nome));
}

void txt_p_spr(char* nome_arq)
{
	FILE* arq = fopen(nome_arq, "r");
	if (!arq)
	{
		// erro ao abrir o .txt
		return;	
	}
	
	FILE* arq_spr = fopen("nova_sprite.spr", "w");
	if (!arq_spr)
	{	
		// erro ao criar o arquivo do novo sprite
		return;
	}

	char c = fgetc(arq);

	// descobre o tamanho da primeira linha
	int alt, lar;
	for (lar = 0 ; c != '\n' ; lar++)
		c = fgetc(arq);
	
	// descobre o tamanho total do arquivo
	fseek(arq, 0, SEEK_END);
	int tam_t = ftell(arq);
	rewind(arq);
	
	alt = (tam_t / lar);
	
	char fundo = FND_PADRAO_SPR;

	fprintf(arq_spr, "%d%c%d\n", lar, fundo, alt);
	for (lar = 0 ; c != EOF ; lar++)
	{
		c = fgetc(arq);
		fprintf(arq_spr, "%c", c);
	}

	fclose(arq);
	fclose(arq_spr);
}