#ifndef SPRITE_H
#define SPRITE_H

// definindo a abstração de um .spr
enum bits_spr {
	ini_lar = 0,
	byt_lar = 4,
	
	ini_alt = 4,
	byt_alt = 4,
	
	ini_fnd = 8,
	byt_fnd = 1,
	
	ini_img = 9
};

typedef struct Sprite {
	char* nome;
	char** img;
	int alt;
	int lar;
	char fnd;
}Sprite;

/**
 * @brief Aloca dinamicamente um sprite e incializa suas variaveis
 * 
 * @return Retorna ponteiro para sprite ou PTR_NULO em caso de falha
 */ 
Sprite* cria_Sprite();
void carrega_Sprite(Sprite* spr, char* nome_arq);
/**
 * @brief Desaloca o sprite recebido
 */ 
void destroi_Sprite(Sprite* spr);


void txt_p_spr(char* nome_arq);

#endif