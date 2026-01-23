#include "id.h"
#include "../defs.h"
#include <stdlib.h>

ArvID* cria_ArvID()
{
	ArvID* arv = (ArvID*) malloc(sizeof(ArvID));
	if (!arv)
		return PTR_NULO;
	(arv -> c) = '\0';
	(arv -> fim) = 0;
	(arv -> n_filhos) = 0;
	// só aceita se conseguir alocar os filhos
	(arv -> filhos) = (ArvID**) malloc(sizeof(ArvID*) * N_FILHOS);
	if (!(arv -> filhos))
	{
		free(arv);
		return PTR_NULO;
	}
	// inicializa tudo em PTR_NULO
	for (int i = 0 ; i < N_FILHOS ; i++)
		(arv -> filhos)[i] = PTR_NULO;
	return arv;
}
void adiciona_ArvID(ArvID* arv, char* nome, void* dados)
{
	// procura pra ver se ja não esta adicionada
	if (procura_ArvID(arv, nome) != PTR_NULO)
		return;

	int i;
	int n;
	for (i = 0 ; nome[i] != '\0' ; i++)
	{
		n = filho_ArvID(arv, nome[i]);
		if (n == -1)
		{
			// Erro (string com caracter invalido em i)
			return;
		}
		if ((arv->filhos)[i] == PTR_NULO)
		{
			(arv->filhos)[i] = cria_ArvID();
			if ((arv->filhos)[i] == PTR_NULO)
			{
				// Erro (Malloc de arvore filha falhou)
				return;
			}
			((arv->filhos)[i] -> c) = nome[i];
		}
		// aumenta o numero de filhos e vai pra proxima
		(arv -> n_filhos)++;
		arv = (arv->filhos)[i];
	}
	// define como fim de uma entrada
	(arv -> fim) = 1;
	(arv -> dados) = dados;
}
void* procura_ArvID(ArvID* arv, char* nome)
{
	int i;
	int n;
	for (i = 0 ; nome[i] != '\0' ; i++)
	{
		n = filho_ArvID(arv, nome[i]);
		if (n == -1)
		{
			// Erro (string com caracter invalido em i)
			return PTR_NULO;
		}
		// se não tem mais caminho retorna falso
		if ((arv->filhos)[i] == PTR_NULO)
			return PTR_NULO;

		arv = (arv->filhos)[i];
	}
	// confere se é o fim de uma entrada
	if ((arv -> fim) == 1)
		return (arv -> dados);
	return PTR_NULO;
}
void atualiza_ArvID(ArvID* arv, char* nome, void* dados)
{
	if ((procura_ArvID(arv, nome)) == PTR_NULO)
	{
		// Erro (tentativa de atualizar valor não existente)
		return;
	}

	int i;
	int n;
	for (i = 0 ; nome[i] != '\0' ; i++)
	{
		n = filho_ArvID(arv, nome[i]);
		if (n == -1)
		{
			// Erro (string com caracter invalido em i)
			return;
		}
		// se não tem mais caminho retorna falso
		if ((arv->filhos)[i] == PTR_NULO)
			return;

		arv = (arv->filhos)[i];
	}
	// confere se é o fim de uma entrada
	if ((arv -> fim) == 1)
		(arv -> dados) = dados;
}
void remove_ArvID(ArvID* arv, char* nome)
{
	if ((procura_ArvID(arv, nome)) != PTR_NULO)
		return;

	int i;
	int n;
	for (i = 0 ; nome[i] != '\0' ; i++)
	{
		n = filho_ArvID(arv, nome[i]);
		if (n == -1)
		{
			// Erro (string com caracter invalido em i)
			return;
		}
		(arv -> n_filhos)--;
		// se os filhos chegarem a 0 remove o galho da arvore
		if ((arv -> n_filhos) <= 0)
		{
			destroi_ArvID((arv->filhos)[i]);
			return;
		}
		arv = (arv->filhos)[i];
	}
	// retira a definição de fim de uma entrada
	(arv -> fim) = 0;
}
void destroi_ArvID(ArvID* arv)
{
	for (int i = 0 ; i < N_FILHOS ; i++)
		if ((arv -> filhos)[i] != PTR_NULO)
			destroi_ArvID((arv -> filhos)[i]);
	free(arv -> filhos);
	free(arv);
	arv = PTR_NULO;
}

int filho_ArvID(ArvID* arv, char c)
{
	int n = ((int)c) - BASE;
	if (n < 0 || n > N_FILHOS)
		return -1;
	return n;
}