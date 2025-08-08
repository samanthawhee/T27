#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>
#include <time.h>


#define ALPHA 27
#define MAXSTR 50
#define TABLE_SIZE 100000


typedef struct hash {
    // The word in lowercase
    char* word;
    // Frequency of the word
    int freq;
    // Pointer to the next collistion
    struct hash* next;
} hash;

typedef struct dict {
    // Array of pointers to dict node
    hash* table[TABLE_SIZE];
} dict;

dict* dict_init(void);

bool dict_addword(dict* p, const char* wd);

//int dict_nodecount(const dict* p);

int dict_wordcount(const dict* p);

dict* dict_spell(const dict* p, const char* str);

void dict_free(dict** p);

int dict_mostcommon(const dict* p);

void test(void);
