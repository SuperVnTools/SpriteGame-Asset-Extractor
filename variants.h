#pragma once
struct games {
	unsigned int gk[6];
	unsigned int dd[4];
	unsigned int header;
};

struct games BuildGame(char* game);