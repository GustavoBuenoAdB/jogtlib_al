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
 * @brief Cria um sprite e incializa suas variaveis
 * 
 * @return Ponteiro para sprite ou PTR_NULO em caso de falha
 */ 
Sprite* cria_Sprite(char* nome);

/**
 * @brief Transforma um arquivo .spr em um sprite
 */ 
void carrega_Sprite(Sprite* spr, char* nome_arq);

/**
 * @brief Destroi o sprite recebido
 */ 
void destroi_Sprite(Sprite* spr);

/**
 * @brief Procura um sprite pelo nome definido em sua criação
 *
 * @return Ponteiro para o Sprite ou PTR_NULO em caso de falha
 */ 
Sprite* encontra_Sprite(char* nome);

/**
 * @brief Transforma um arquivo .txt em um .spr
 */ 
void txt_p_spr(char* nome_arq);

#endif