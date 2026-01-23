#include "spr/sprite.h"
#include <stdio.h>

int main()
{
	txt_p_spr("teste.txt");

	Sprite* spr_t = cria_Sprite("teste");
	carrega_Sprite(spr_t, "nova_sprite.spr");
	
	printf("a: %p\n", spr_t);
	//AQUI V
	spr_t = encontra_Sprite("teste");
	printf("b: %p\n", spr_t);

	printf("alt: %d\n", spr_t -> alt);
	printf("lar: %d\n", spr_t -> lar);
	printf("fnd: %c\n", spr_t -> fnd);

	for (int i = 0 ; i < spr_t -> alt ; i++)
	{
		for (int j = 0 ; j < spr_t -> lar ; j++)
		{
			printf("%c", ((spr_t -> img)[i][j]));
		}
		printf("\n");
	}
	return 0;
}

/**ArvID* a = cria_ArvID();
	int p = 3;
	adiciona_ArvID(a, "ataque", &p);
	adiciona_ArvID(a, "defesa", &p);
	adiciona_ArvID(a, "defasagem", &p);
	adiciona_ArvID(a, "atirar", &p);

	remove_ArvID(a, "ataque");
	remove_ArvID(a, "atirar");

	printf("%d", (*((int*)procura_ArvID(a, "defesa"))));
	//printf("%d", procura_ArvID(a, "def"));

	destroi_ArvID(a);

	return (0); */