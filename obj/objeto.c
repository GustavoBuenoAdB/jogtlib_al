#include "../spr/sprite.h"
#include "../id/id.h"
#include "objeto.h"
#include "../defs.h"

ArvID* ids_Obj = PTR_NULO;

Objeto* cria_Objeto(char* nome)
{
	Objeto* obj = (Objeto*) malloc(sizeof(Objeto));

	if (!obj)
		return (PTR_NULO);

	int tam_str = 0;
	while (nome[tam_str] != '\0')
		tam_str++;
	
	(obj -> nome) = (char*) malloc(sizeof(char) * tam_str);

	if (!(obj -> nome))
	{
		free(obj);
		return (PTR_NULO);
	}

	if (ids_Obj == PTR_NULO)
		ids_Obj = cria_ArvID();
	adiciona_ArvID(ids_Obj, nome, ((void*)obj));

	for (int i = 0 ; i < tam_str ; i++)
		(obj -> nome)[i] = nome[i];
	
	(obj -> spr) = PTR_NULO;
	(obj -> x) = 0;
	(obj -> y) = 0;
	(obj -> vars) = cria_ArvID();
	if (!(obj -> vars))
	{
		free(obj -> nome);
		free(obj);
		destroi_ArvID(ids_Obj);
		return (PTR_NULO);
	}

	// TODO: AJEITAR FUNCOES PADRAO
	(obj -> fnc_inicializa) = fnc_pdr_inicializa_Objeto;
	(obj -> fnc_atualiza) = fnc_pdr_atualiza_Objeto;
	(obj -> fnc_desenha) = fnc_pdr_desenha_Objeto;
	(obj -> fnc_destroi) = at_fnc_destroi_Objeto;

	return (obj);
}
void at_Sprite_Objeto(Objeto* obj, Sprite* spr)
{
	(obj -> spr) = spr;
}
void at_pos_Objeto(Objeto* obj, int x, int y)
{
    (obj -> x) = x;
    (obj -> y) = y;
}
void at_fnc_inicializa_Objeto(Objeto* obj, void (*fnc_inicializa)(Objeto* obj))
{
	(obj -> fnc_inicializa) = fnc_inicializa;
}
void at_fnc_atualiza_Objeto(Objeto* obj, void (*fnc_atualiza)(Objeto* obj))
{
	(obj -> fnc_atualiza) = fnc_atualiza;
}
void at_fnc_desenha_Objeto(Objeto* obj, void (*fnc_desenha)(Objeto* obj))
{
	(obj -> fnc_desenha) = fnc_desenha;
}
void at_fnc_destroi_Objeto(Objeto* obj, void (*fnc_destroi)(Objeto* obj))
{
	(obj -> fnc_destroi) = fnc_destroi;
}
void fnc_pdr_inicializa_Objeto(Objeto* obj)
{
	//nada
}
void fnc_pdr_atualiza_Objeto(Objeto* obj)
{
	// nada tbm
}
void fnc_pdr_desenha_Objeto(Objeto* obj)
{
	// n sei como fazer isso ainda
}
void fnc_pdr_destroi_Objeto(Objeto* obj)
{
	remove_ArvID(ids_Obj, (obj -> nome));
	free(obj -> nome);
	destroi_ArvID(obj -> vars);
	free(obj);
	return (PTR_NULO);
}

void cria_var_Objeto(Objeto* obj, char* nome, void* dado)
{
	adiciona_ArvID((obj -> vars), nome, dado);
}
void atualiza_var_Objeto(Objeto* obj, char* nome, void* dado)
{
	atualiza_ArvID((obj -> vars), nome, dado);
}
void* acessa_var_Objeto(Objeto* obj, char* nome)
{
	return (procura_ArvID((obj -> vars), nome));
}
void destroi_var_Objeto(Objeto* obj, char* nome)
{
	remove_ArvID((obj -> vars), nome);
}