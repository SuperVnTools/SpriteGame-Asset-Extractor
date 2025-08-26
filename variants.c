#include"variants.h"
#include<string.h>


struct games BuildGame(char* game) {

	struct games Aokana;
	Aokana.gk[0] = 7391;
	Aokana.gk[1] = 42828;
	Aokana.gk[2] = 17;
	Aokana.gk[3] = 56;
	Aokana.gk[4] = 239;
	Aokana.gk[5] = 1;
	Aokana.dd[0] = 253;
	Aokana.dd[1] = 3;
	Aokana.dd[2] = 89;
	Aokana.dd[3] = 153;
	Aokana.header = 4;

	struct games Aokana2;
	Aokana2.gk[0] = 4892;
	Aokana2.gk[1] = 42816;
	Aokana2.gk[2] = 7;
	Aokana2.gk[3] = 156;
	Aokana2.gk[4] = 206;
	Aokana2.gk[5] = 3;
	Aokana2.dd[0] = 179;
	Aokana2.dd[1] = 3;
	Aokana2.dd[2] = 89;
	Aokana2.dd[3] = 119;
	Aokana2.header = 3;

	struct games KoiChoco;
	KoiChoco.gk[0] = 5892U;
	KoiChoco.gk[1] = 41280U;
	KoiChoco.gk[2] = 7;
	KoiChoco.gk[3] = 341U;
	KoiChoco.gk[4] = 220U;
	KoiChoco.gk[5] = 2;
	KoiChoco.dd[0] = 235;
	KoiChoco.dd[1] = 31;
	KoiChoco.dd[2] = 87;
	KoiChoco.dd[3] = 165;
	KoiChoco.header = 3;


	if (strcmp(game, "Aokana") == 0) return Aokana;
	if (strcmp(game, "Aokana2") == 0) return Aokana2;
	if (strcmp(game, "KoiChoco") == 0) return KoiChoco;

	return Aokana;
}

