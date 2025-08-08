// dict_init : create a new dictionary
    // returns the new dictionary
// dict_addword : add a word onto the dictionary
    // returns false if the dictionary is NULL
    // returns false if the string is NULL
    // returns false if the string is existed in the dictionary
    // returns true otherwise
// dict_nodecount : count the total number of the nodes in the dictionary
    // returns the number
// dict_wordcount : Count the number of inputs has been fed into the dictionary (sum of freq count of all terminals.)
    // returns the number
// dict_spell : check if the word is existed in the dictionary
    // returns the pointer of the terminal node if the word is existed
    // returns NULL if the terminal is not existed in the dicitonary
// char2indx : transfer the letter to index
    // returns the index if it is a letter or'
    // returns -1 if it is not 
// dict_free : free all memory used by the dictionary (Sets the original pointer back to NULL)
// dict_mostcommon : find the most common word (which has the biggest freq in the dictionary) 
    // returns the number of of freq of the most common word
// dict_cmp : calculate the step to traverse back to the root from the terminal pointer to the other terminal from the other word
    // returns unsigned numbers
// dict_autocomplete
    // list all the words started from wd
    // check which word holds the most common frequency
        // Pick the first one alphabetically if then have the same frenquenct number
    // take the rest letter of the word (except of twd) into the string ret

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>


#define ALPHA 27
#define MAXSTR 50


struct dict {
   // 'Down' pointers next letter of word a-z or '
   struct dict* dwn[ALPHA];
   /* The parent pointer, useful for
      traversing back up the tree */
   struct dict* up; 
   // Is this node the end of a word?
   bool terminal;
   // Store occurences of the *same* word
   // Only used in terminal nodes
   int freq;
};
typedef struct dict dict;

dict* dict_init(void);
int char2indx(char c);
dict* dict_spell(const dict* p, const char* str);
bool dict_addword(dict* p, const char* wd);
int dict_nodecount(const dict* p);
int dict_wordcount(const dict* p);
int dict_mostcommon(const dict* p);
void dict_free(dict** d);
dict* letter2node(dict* p, const char* str);
unsigned dict_cmp(dict* p1, dict* p2);
void test(void);
/*
void dict_autocomplete(const dict* p, const char* wd, char* ret);
void store_ret(const dict* ancestor, int most_frenq_num, char* ret);
void count_frenq_words(const dict* node, int most_frenq_num, int* count);
char* one_frenq_word(const dict* ancestor, char* ret);
char* multi_frenq_word(const dict* ancestor, char* ret);
void collect_words(const dict* node, char** words, int* idx, int maxstr);
int compare_strings(const void* a, const void* b);
void traverse2word(const dict* node, char* ret, int depth);
char indx2char(int index);
*/

bool test_init(void);
bool test_spell(void);
bool test_addword(void);
bool test_nodecount(void);
bool test_wordcount(void);
bool test_mostcommon(void);
bool test_free(void);
bool test_cmp(void);



int main(void)
{
    test();
    return 0;
}       

dict* dict_init(void)
{
    // Allocate memory for the new root node
    dict* new_node = malloc(sizeof(dict));

    if(new_node == NULL){
        printf("failed to initialize dictionary node\n");
        return NULL;
    }

    // Initialize the 'dwn' array to NULL (no cheildren initially)
    for(int elemeent = 0; elemeent < ALPHA; elemeent ++){
       new_node->dwn[elemeent] = NULL;
    }

    // Initialize others
    new_node->up = NULL;
    new_node->terminal = false;
    new_node->freq = 0;

    return new_node;
}


bool dict_addword(dict* p, const char* wd)
{
    const char* original_word = wd;
    // Check if the passed values format correctly
    if(p == NULL || wd == NULL){
        printf("Invalid input\n");
        return false;
    }
    dict* last_node = dict_spell(p, wd);
    if(last_node != NULL){
        last_node->freq ++;
        printf("[%s] add the frenquency to : [%d]\n", original_word, last_node->freq);
        return false;
    }
    // Create and assign the node
    while(*wd !='\0'){
        int index = char2indx(*wd);
        if (index == -1){
            printf("The word includes non-alphabet character : [%c]\n", *wd);
            return false;
        }
        
        if(p->dwn[index] == NULL){
            p->dwn[index] = dict_init();
            p->dwn[index]->up = p;            
        }

        p = p->dwn[index];
        wd ++;
    }
    p->terminal = true;
    p->freq ++;
    printf("[%s] frenquency : [%d]\n", original_word, p->freq);

    return true;
}

dict* dict_spell(const dict* p, const char* str)
{
    if(*str == '\0' || p == NULL){
        return NULL;
    }

    const char* original_str = str;

    while(*str !='\0'){
        int index = char2indx(*str);
        if(index == -1){
            printf("The word includes non-alphabet character : [%c]\n", *str);
            return NULL;
        }

        if (p->dwn[index] == NULL){
            printf("[%s] does not exist\n", original_str);
            return NULL;
        }

        p = p->dwn[index];
        str ++;
    }

    if(!p->terminal){
        printf("[%s] does not\n", original_str);
        return NULL;
    }
    printf("[%s] does exist\n", original_str);
    return (dict*)p;
} 

int char2indx(char c)
{
    if(c == '\''){
        return 26;
    }

    if(c >= 'a' && c <= 'z'){
        return c - 'a';
    }

    return -1; 
}

int dict_nodecount(const dict* p)
{
    if(p == NULL){
        return 0;
    }
    int node_count = 1;
    for(int elemeent = 0; elemeent < ALPHA; elemeent ++){
        node_count += dict_nodecount(p->dwn[elemeent]);
    }
    return node_count;
}


int dict_wordcount(const dict* p)
{
    if(p == NULL){
        return 0;
    }
    int word_count = 0;
    if(p->terminal){
        word_count += p->freq;
    }

    for(int elemeent = 0; elemeent < ALPHA; elemeent ++){
        word_count += dict_wordcount(p->dwn[elemeent]);
    }

    return word_count;
}

int dict_mostcommon(const dict* p)
{
    if(p == NULL){
        return 0;
    }
    int most_common = 0;
    if(p->terminal){
        most_common = p->freq;
    }

    for(int elemeent = 0; elemeent < ALPHA; elemeent ++){
        int next_node = dict_mostcommon(p->dwn[elemeent]);
        if(next_node > most_common){
        most_common = next_node;
        }
    }

    return most_common;
}

void dict_free(dict** d)
{
    if(d == NULL || *d == NULL){
        return;
    }

    for(int elemeent = 0; elemeent < ALPHA; elemeent ++){
    dict_free(&(*d)->dwn[elemeent]);
    }

    free(*d);
    *d = NULL;
}


unsigned dict_cmp(dict* p1, dict* p2)
{ 
    if(p1 == NULL || p2 == NULL){
        return 0;
    }

    unsigned steps1 = 0, steps2 = 0;
    dict* temp1 = p1;
    dict* temp2 = p2;
    unsigned distance = 0;
    // Count the steps to root for two words
    
    while(temp1 != NULL){
        temp1 = temp1->up;
        steps1 ++;
    }

    while(temp2 != NULL){
        temp2 = temp2->up;
        steps2 ++;
    }
    // Go up and increment the distance
    while(steps1 > steps2){
        p1 = p1->up;
        steps1 --;
        distance ++;
    }

    while(steps2 > steps1){
        p2 = p2->up;
        steps2 --;
        distance ++;
    }

    while(p1 != p2){
        p1 = p1->up;
        p2 = p2->up;
        distance += 2;
    }
    
    return distance;
}

dict* letter2node(dict* p, const char* str)
{
    if(p == NULL || str == NULL || *str == '\0'){
        return NULL;
    }

    while(*str !='\0'){
        int index = char2indx(*str);
        if(index == -1 || p->dwn[index] == NULL){
            return NULL;
        }

        p = p->dwn[index];
        str ++;
    }
    return p;
}
/*
void dict_autocomplete(const dict* p, const char* wd, char* ret)
{
    // Check if inputs are valid
    if(p == NULL || wd == NULL || ret == NULL){
        return;
    }

    // Find the ancestor node for the following part of words        
    while(*wd != '\0'){
        int index = char2indx(*wd);
        if(index == -1 || p->dwn[index] == NULL){
            ret[0] = '\0';
            return;
        }
        p = p->dwn[index];
        wd ++;
    }
    const dict* ancestor = p;
    int most_frenq_num = dict_mostcommon(ancestor);
    store_ret(ancestor, most_frenq_num, ret);
}

void store_ret(const dict* ancestor, int most_frenq_num, char* ret)
{   
    int frenq_word_count = 0;
    count_frenq_words(ancestor, most_frenq_num, &frenq_word_count);

    if(frenq_word_count == 1){
        one_frenq_word(ancestor, ret);
    }else{
        multi_frenq_word(ancestor, ret);
    }
}

void count_frenq_words(const dict* node, int most_frenq_num, int* count)
{
    if(node == NULL){
        return;
    }
    if(node->freq == most_frenq_num && node->terminal){
        (*count) ++;
    }

    for(int element = 0; element < ALPHA; element ++){
        count_frenq_words(node->dwn[element], most_frenq_num, count);
    }
}

char* one_frenq_word(const dict* ancestor, char* ret)
{
    traverse2word(ancestor, ret, 0);
    return ret;
}

char* multi_frenq_word(const dict* ancestor, char* ret)
{
    int word_count = dict_wordcount(ancestor);
    if(word_count == 0){
        ret[0] = '\0';
        return ret;
    }

    char** words = malloc(word_count * sizeof(char*));
    if(!words){
        return ret;
    }
    for(int element = 0; element < word_count; element ++){
        words[element] = malloc((MAXSTR + 1) * sizeof(char));
        if(!words[element]){
            for(int element2 = 0; element2 < element; element2 ++){
                free(words[element2]);
            }
            free(words);
            return ret;
        }
    }
    int idx = 0;
    collect_words(ancestor, words, &idx, MAXSTR);
    qsort(words, word_count, sizeof(char*), compare_strings);
    strcpy(ret, words[0]);
    for(int element = 0; element < word_count; element ++){
        free(words[element]);
    }
    free(words);
    return ret;
}

void collect_words(const dict* node, char** words, int* idx, int maxstr)
{
    char* tem = malloc(maxstr * sizeof(char));
    if(tem == NULL){
        return;
    }

    static int depth = 0;

    if(!node){
        free(tem);
        return;
    }
    if(node->terminal){
        tem[depth] = '\0';
        strcpy(words[*idx], tem);
        (*idx) ++;
    }
    
    for(int element = 0; element < ALPHA; element ++){
        if(node->dwn[element]){
            tem[depth] = indx2char(element);
            depth ++;
            collect_words(node->dwn[element], words, idx, maxstr);
            depth --;
        }
    }
    free(tem);
}

int compare_strings(const void* a, const void* b)
{
    const char* str1 = (const char*)a;
    const char* str2 = (const char*)b;
    return strcmp(str1, str2);
}


void traverse2word(const dict* node, char* ret, int depth)
{
    if(node == NULL || node->terminal){
        ret[depth] = '\0';
        return;
    }
    for(int element = 0; element < ALPHA; element ++){
        if(node->dwn[element]){
            ret[depth] = indx2char(element);
            traverse2word(node->dwn[element], ret, depth + 1);
            return;
        }
    }
}
*/

char indx2char(int index)
{
    if(index >= 0 && index < 26){
        return 'a' + index;
    }else if(index == 26){
        return'\'';
    }else{
        return '\0';
    }
}

void test(void)
{
    printf("test_init -------------------\n");
    assert(test_init() == true);
    printf("test_spell ------------------\n");
    assert(test_spell() == true);
    printf("test_addword ----------------\n");
    assert(test_addword() == true);
    printf("test_nodecount --------------\n");
    assert(test_nodecount() == true);
    printf("test_wordcount --------------\n");
    assert(test_wordcount() == true);
    printf("test_mostcommon -------------\n");
    assert(test_mostcommon() == true);
    printf("test_free -------------------\n");
    assert(test_free() == true);
    printf("test_cmp --------------------\n");
    assert(test_cmp() == true);
}


bool test_init(void)
{
    const dict* test0 = dict_init();
    if(!test0){
        return false; 
    }
    for(int elemeent = 0; elemeent < ALPHA; elemeent ++){
        if(test0->dwn[elemeent] != NULL){
            return false;
        }
    }
    if(test0->up != NULL){
        return false;
    }
    if(test0->terminal){
        return false;
    }
    if(test0->freq != 0){
        return false;
    }
    dict_free((dict**)&test0);
    return true;
}

bool test_spell(void){
    // The word doesn't exist
    const dict* test0 = dict_init();
    const char* str0 = "car";
    if(dict_spell(test0, str0) != NULL){
        return false;
    }
    // Empty node
    const dict* test1 = NULL;
    const char* str1 = "car";
    if(dict_spell(test1, str1) != NULL){
        return false;
    }
    // Incorrect formatted string
    const dict* test2 = dict_init();
    const char* str2 = "!@#$^&*()_=";
    if(dict_spell(test1, str2) != NULL){
        return false;
    }
    dict_free((dict**)&test0);
    dict_free((dict**)&test2);
    return true;
}

bool test_addword(void)
{
    // Invalid node
    const dict* test0 = NULL;
    const char* str0 = "car";
    if(dict_addword((dict*)test0, str0)){
        return false;
    }
    // Invalid string : empty string
    const dict* test1 = dict_init();
    const char* str1 = NULL;
    if(dict_addword((dict*)test1, str1)){
        return false;
    }
    // Invalid string : incorrect formatted string
    const dict* test2 = dict_init();
    const char* str2 = "!@#$^&*()_=";
    if(dict_addword((dict*)test2, str2)){
        return false;
    }
    // Create the word successfully
    const dict* test3 = dict_init();
    const char* str3 = "car";
    dict_addword((dict*)test3, str3);
    if(!dict_spell(test3,str3)->terminal){
        return false;
    }
    // The words is existed
    if(dict_addword((dict*)test3, str3)){
        return false;
    }
    dict_free((dict**)&test1);
    dict_free((dict**)&test2);
    dict_free((dict**)&test3);
    return true;
}
bool test_nodecount(void)
{
    // The root node is empty
    const dict* test0 = NULL;
    if(dict_nodecount(test0) != 0){
        return false;
    }
    // The return number is incorrect
    const dict* test1 = dict_init();
    const char* str1_0 = "car";
    const char* str1_1 = "cat";
    const char* str1_2 = "carry";
    const char* str1_3 = "cargo";
    dict_addword((dict*)test1, str1_0);
    dict_addword((dict*)test1, str1_1);
    dict_addword((dict*)test1, str1_2);
    dict_addword((dict*)test1, str1_3);
    if(dict_nodecount(test1) != 9){
        return false;
    }
    dict_free((dict**)&test1);
    return true;
}

bool test_wordcount(void)
{
    // The root node is empty
    const dict* test0 = NULL;
    if(dict_nodecount(test0) != 0){
        return false;
    }
    // The return number is incorrect
    const dict* test1 = dict_init();
    const char* str1_0 = "car";
    const char* str1_1 = "cat";
    const char* str1_2 = "carry";
    const char* str1_3 = "cargo";
    dict_addword((dict*)test1, str1_0);
    dict_addword((dict*)test1, str1_1);
    dict_addword((dict*)test1, str1_2);
    dict_addword((dict*)test1, str1_3);
    dict_addword((dict*)test1, str1_3);
    dict_addword((dict*)test1, str1_3);
    if(dict_wordcount(test1) != 6){
        return false;
    }
    dict_free((dict**)&test1);
    return true;
}

bool test_mostcommon(void)
{
    // The root node is empty
    const dict* test0 = NULL;
    if(dict_nodecount(test0) != 0){
        return false;
    }
    // The return number is incorrect
    const dict* test1 = dict_init();
    const char* str1_0 = "car";
    const char* str1_1 = "cat";
    const char* str1_2 = "carry";
    const char* str1_3 = "cargo";
    dict_addword((dict*)test1, str1_0);
    dict_addword((dict*)test1, str1_1);
    dict_addword((dict*)test1, str1_2);
    dict_addword((dict*)test1, str1_3);
    dict_addword((dict*)test1, str1_3);
    dict_addword((dict*)test1, str1_3);
    if(dict_mostcommon(test1) != 3){
        return false;
    }
    dict_free((dict**)&test1);
    return true;
}
bool test_free(void)
{
    // The node is not freed
    const dict* test0 = dict_init();
    const char* str1_0 = "car";
    const char* str1_1 = "cat";
    dict_addword((dict*)test0, str1_0);
    dict_addword((dict*)test0, str1_1);
    dict_free((dict**)&test0);
    if(test0 != NULL){
        return false;
    }
    return true;
}

bool test_cmp(void)
{
    // The number is incorrect
    const dict* test0 = dict_init();
    const char* str0_0 = "car";
    const char* str0_1 = "cat";
    const char* str0_2 = "carry";
    const char* str0_3 = "cargo";
    dict_addword((dict*)test0, str0_0);
    dict_addword((dict*)test0, str0_1);
    dict_addword((dict*)test0, str0_2);
    dict_addword((dict*)test0, str0_3);
    dict* p1 = letter2node((dict*) test0, str0_0);
    dict* p2 = letter2node((dict*) test0, str0_1);
    if(dict_cmp(p1, p2) != 2){
        return false;
    }
    dict_free((dict**)&test0);
    return true;
}

