#include<stdio.h>
#include<direct.h>
#include<string.h>
#include<io.h>
#include<stdlib.h>
#include<ctype.h>
#include"variants.h"

#define IN 0b1
#define OUT 0b10
#define VERSION 0b100
#define HELP 0b1000
#define GAME 0b10000
#define TI_BUFFER 10000

int parse_arg(char* argument);
int long_form(char* word);
int compare(char* word1, char* word2);
void gk(unsigned char b[], unsigned int k0);
void dd(unsigned char b[], int L, unsigned int k);
void Init(FILE* f);
void Init2(unsigned char rtoc[], unsigned char rpaths[], int numfiles, int rpathsLen);
unsigned int touint32(unsigned char* start);
int toint32(unsigned char* start);
void Data(FILE* fs, struct data fe);
void more_dir(char* path, int index);

void print_help() {
	char* help_message = "\nExample usage: AssetExtractor.exe -i file.dat -o output/ -g Aokana\nThe output folder must end in /\n-i selects the input file, -o selects the output folder, default \"output\"\n-g selects the game. available options \"Aokana\" for aokana and extra 1, \"Aokana2\" for extra 2 and \"KoiChoco\" for koichoco";
	printf("%s\n", help_message);
}

struct data {
	unsigned char* key;
	unsigned int p;
	unsigned int l;
	unsigned int k;
};

struct games CurrentGame;
struct data ti[TI_BUFFER] = { NULL };
int ti_index = 0;
char* out = "out/";

int main(int argc, char* argv[]) {
	CurrentGame = BuildGame("a");
	char* inn = NULL;
	char* version = "1";
	int parsed = 0;
	int increment = 0;
	if (argc < 2) {
		print_help();
		return 0;
	}
	for (int i = 1; i < argc; i++) {
		parsed = parse_arg(argv[i]);
		if (parsed == -1) {
			printf("invalid arguments\n");
			return 1;
		}
		if (parsed & IN) {
			if (i + 1 < argc) {
				inn = argv[i + 1];
				increment += 1;
			}
		}
		if (parsed & OUT) {
			if (i + 1 < argc) {
				out = argv[i + 1];
				increment += 1;
			}
		}
		if (parsed & VERSION) {
			if (i + 1 < argc) {
				version = argv[i + 1];
				increment += 1;
			}
		}
		if (parsed & HELP) {
			print_help();
			return 0;
		}
		if (parsed & GAME) {
			if (i + 1 < argc) {
				CurrentGame = BuildGame(argv[i + 1]);
			}
			increment += 1;
		}
		if (increment > 0) {
			i += increment;
			increment = 0;
		}
	}
	if (inn == NULL) {
		printf("no input file given\n");
		return 1;
	}
	FILE* wow = fopen(inn, "rb");
	Init(wow);
	int a = _mkdir(out);
	for (int i = 0; i < ti_index; i++) {
		printf("%d %s\n", i, ti[i].key);
		Data(wow, ti[i]);
		free(ti[i].key);
	}
	fclose(wow);
	return 1;
}

int parse_arg(char* argument) {
	int counter = 1;
	int output = 0;
	int valid = 0;
	if (argument[0] == '-') {
		if (argument[1] == '-') {
			return long_form(argument + 2);
		}
		//while (argument[counter] != '\0') {
		switch (argument[counter]) {
			case 'i':
				output = output | IN;
				break;
			case 'o':
				output = output | OUT;
				break;
			case 'v':
				output = output | VERSION;
				break;
			case 'h':
				output = output | HELP;
				break;
			case 'g':
				output = output | GAME;
				break;
			default:
				valid = -1;
				break;
		}
			//counter += 1;
	}
	if (valid == -1) {
		return -1;
	}
	return output;
}

int long_form(char* word) {
	int index = 0;
	int output = 0;
	if (word[index] == '\0') return 0;
	if (strcmp(word, "in") == 0) return IN;
	if (strcmp(word, "out") == 0) return OUT;
	if (strcmp(word, "version") == 0) return VERSION;
	if (strcmp(word, "help") == 0) return HELP;
	if (strcmp(word, "game") == 0) return GAME;
	return 0;
}
int compare(char* word1, char* word2) {
	int index = 0;
	while (word1[index] != '\0') {
		if (word1[index] != word2[index]) {
			return 0;
		}
	}
	return 1;
}


void gk(unsigned char b[], unsigned int k0) {
	unsigned int num = k0 * CurrentGame.gk[0] + CurrentGame.gk[1];
	unsigned int num2 = num << CurrentGame.gk[2] ^ num;
	for (int i = 0; i < 256; i++)
	{
		num -= k0;
		num += num2;
		num2 = num + CurrentGame.gk[3];
		num *= (num2 & CurrentGame.gk[4]);
		b[i] = (unsigned char)num;
		num >>= CurrentGame.gk[5];
	}
	return;
}

void dd(unsigned char b[], int L, unsigned int k) {
	unsigned char array[256];
	gk(array, k);
	for (int i = 0; i < L; i++)
	{
		unsigned char b2 = b[i];
		b2 = b2 ^ array[i % CurrentGame.dd[0]];
		b2 += CurrentGame.dd[1];
		b2 += array[i % CurrentGame.dd[2]];
		b2 = b2 ^ CurrentGame.dd[3];
		b[i] = b2;

	}
	return;
}

void Init(FILE* f) {
	unsigned char array[1024] = { 0 };
	fread(array, 1, 1024, f);
	int num = 0;
	for (int i = CurrentGame.header; i < 255; i++) {
		num += toint32(array + i * 4);
	}
	unsigned char* array2 = (unsigned char*)malloc(16 * num);
	for (int i = 0; i < 16 * num; i++) {
		array2[i] = 0;
	}
	fread(array2, 1, 16 * num, f);
	dd(array2, 16 * num, touint32(&array[212]));
	int num2 = toint32(&array2[12]);
	int num3 = num2 - (1024 + 16 * num);
	unsigned char* array3 = (unsigned char*)malloc(num3);
	fread(array3, 1, num3, f);
	dd(array3, num3, touint32(&array[92]));
	Init2(array2, array3, num, num3);
	free(array2);
	free(array3);
	return;
}

void Init2(unsigned char rtoc[], unsigned char rpaths[], int numfiles, int rpathsLen) {
	int num = 0;
	for (int i = 0; i < numfiles; i++) {
		int num2 = 16 * i;
		unsigned int l = touint32(rtoc + num2);
		int num3 = toint32(rtoc + num2 + 4);
		unsigned int k = touint32(rtoc + num2 + 8);
		unsigned int p = touint32(rtoc + num2 + 12);
		int j;
		for (j = num3; j < rpathsLen; j++) {
			if (rpaths[j] == 0) {
				break;
			}
		}
		unsigned char* key = (unsigned char*)malloc(j - num + 1);
		for (int i = 0; i < j - num; i++) {
			key[i] = tolower(rpaths[num + i]);
		}
		key[j - num] = '\0';

		ti[ti_index].key = key;
		ti[ti_index].p = p;
		ti[ti_index].l = l;
		ti[ti_index].k = k;
		ti_index += 1;
		num = j + 1;
		//free(key);
	}
	return;
}
void Data(FILE* fs, struct data fe) {
	fseek(fs, fe.p, SEEK_SET);
	unsigned char* array = (unsigned char*)malloc(fe.l);
	fread(array, 1, fe.l, fs);
	dd(array, fe.l, fe.k);
	int index = 0;
	int cool_index = 0;

	char* filepath = (char*)malloc(strlen(out) + strlen(fe.key) + 1);
	for (int i = 0; i < strlen(out); i++) {
		filepath[i] = out[i];
	}
	
	int temp = 0;
	temp=strlen(out);
	for (int i = 0; i < strlen(fe.key); i++) {
		filepath[i + temp] = fe.key[i];
	}
	filepath[strlen(out) + strlen(fe.key)] = '\0';

	while (filepath[index] != '.') {
		if (filepath[index] == '/') {
			cool_index = index;
		}
		index += 1;
	}
	
	char* dirname = (char*)malloc(cool_index + 2);
	for (int i = 0; i < cool_index + 1; i++) {
		dirname[i] = filepath[i];
	}
	
	dirname[cool_index + 1] = '\0';
	more_dir(dirname, cool_index);
	printf("%d %s\n", _access(dirname, 00), dirname);
	FILE* ne = fopen(filepath, "wb");
	printf("%d\n", fe.l);
	fwrite(array, 1, fe.l, ne);
	fclose(ne);
	free(array);
	free(dirname);
	free(filepath);
	return;
}

unsigned int touint32(unsigned char* start) {
	unsigned int num = 0;
	num |= ((unsigned int)start[0]) << 0;
	num |= ((unsigned int)start[1]) << 8;
	num |= ((unsigned int)start[2]) << 16;
	num |= (unsigned int)((unsigned int)start[3]) << 24;
	num &= 0b11111111111111111111111111111111;
	return num;
}
int toint32(unsigned char* start) {
	unsigned int num = 0;
	num |= ((unsigned int)start[0]) << 0;
	num |= ((unsigned int)start[1]) << 8;
	num |= ((unsigned int)start[2]) << 16;
	num |= ((unsigned int)start[3]) << 24;
	num &= 0b11111111111111111111111111111111;
	return (int)num;
}
void more_dir(char* path,int index) {
	index -= 1;
	while ((index >= 1) & (path[index] != '/')) {
		index -= 1;
	}
	if (index < 1) {
		return;
	}
	char* newpath = (char*)malloc(strlen(path)+1);
	
	if (newpath != NULL) {
		strcpy_s(newpath, strlen(path) + 1, path);
		newpath[index + 1] = '\0';
		more_dir(newpath, index);
		
		if (_access(path, 00) == -1) {
			_mkdir(path);
		}
		free(newpath);
	}
	return;
}