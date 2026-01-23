#ifndef OBJETO_H
#define OBJETO_H

#include "../spr/sprite.h"
#include "../id/id.h"

typedef struct Objeto {

	char* nome;
	Sprite* spr;
	int x;
	int y;
	ArvID* vars;

	void (*fnc_inicializa)(Objeto* obj);
	void (*fnc_atualiza)(Objeto* obj);
	void (*fnc_desenha)(Objeto* obj);
	void (*fnc_destroi)(Objeto* obj);

}Objeto;

Objeto* cria_Objeto(char* nome);
void at_Sprite_Objeto(Objeto* obj, Sprite* spr);
void at_pos_Objeto(Objeto* obj, int x, int y);
void at_fnc_inicializa_Objeto(Objeto* obj, void (*fnc_inicializa)(Objeto* obj));
void at_fnc_atualiza_Objeto(Objeto* obj, void (*fnc_atualiza)(Objeto* obj));
void at_fnc_desenha_Objeto(Objeto* obj, void (*fnc_desenha)(Objeto* obj));
void at_fnc_destroi_Objeto(Objeto* obj, void (*fnc_destroi)(Objeto* obj));

void fnc_pdr_inicializa_Objeto(Objeto* obj);
void fnc_pdr_atualiza_Objeto(Objeto* obj);
void fnc_pdr_desenha_Objeto(Objeto* obj);
void fnc_pdr_destroi_Objeto(Objeto* obj);

void cria_var_Objeto(Objeto* obj, char* nome, void* dado);
void atualiza_var_Objeto(Objeto* obj, char* nome, void* dado);
void* acessa_var_Objeto(Objeto* obj, char* nome);
void destroi_var_Objeto(Objeto* obj, char* nome);


#endif