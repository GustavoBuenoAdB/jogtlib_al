#ifndef ID_H
#define ID_H

// usar [32 - 127]
#define BASE 32
#define N_FILHOS 96 

typedef struct ArvID {
	char c;
	struct ArvID** filhos; // usar só do 32 até o 127
	int n_filhos;
	int fim;
	void* dados;
} ArvID;

/**
 * @brief 
 */
ArvID* cria_ArvID();
void adiciona_ArvID(ArvID* arv, char* nome, void* dados);
void* procura_ArvID(ArvID* arv, char* nome);
void atualiza_ArvID(ArvID* arv, char* nome, void* dados);
void remove_ArvID(ArvID* arv, char* nome);
void destroi_ArvID(ArvID* arv);

int filho_ArvID(ArvID* arv, char c);

#endif