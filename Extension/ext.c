#include "ext.h"

// Hash function
unsigned int word2hash(const char* str);
hash* new_hash(dict* p, char* modi_word, int indx);

// Main functions
dict* dict_init(void);
dict* dict_spell(const dict* p, const char* str);
bool dict_addword(dict* p, const char* wd);
int dict_wordcount(const dict* p);
void dict_free(dict** p);
int dict_mostcommon(const dict* p);
void test(void);


// Test functions
bool test_init(void);
bool test_spell(void);
bool test_addword(void);
bool test_wordcount(void);
bool test_mostcommon(void);
bool test_free(void);
void test_insert_time(void);
void test_search_time(void);


unsigned int word2hash(const char* str)
{
    unsigned int hash_value = 0;
    for(int element = 0; str[element] != '\0'; element ++){
        hash_value = (hash_value * 31) + tolower(str[element]);
    }
    return hash_value % TABLE_SIZE;
}

dict* dict_init(void)
{
    dict* hashtable = (dict*) malloc (sizeof(dict));

    if(hashtable == NULL){
        return NULL;
    }

    for(int element = 0; element < TABLE_SIZE; element ++){
        hashtable->table[element] = NULL;
    }

    return hashtable;   
}

dict* dict_spell(const dict* p, const char* str)
{
    if(str == NULL || p == NULL){
        return NULL;
    }

    char* modi_word = (char*)malloc(strlen(str) + 1);
    if(modi_word == NULL){
        return NULL;
    }
    strcpy(modi_word, str);

    for(int element = 0; modi_word[element] != '\0'; element ++){
        if(!isalpha(str[element]) && modi_word[element] != '\''){
            free(modi_word);
            return NULL;
        }
        modi_word[element] = tolower(modi_word[element]);
    }

    unsigned int indx = word2hash(modi_word);
    hash* current = p->table[indx];

    while(current != NULL){
        if(strcmp(current->word, modi_word) == 0){
            free(modi_word);
            return (dict*)p;
        }
        current = current->next;
    }
    free(modi_word);
    return NULL;

}

bool dict_addword(dict* p, const char* wd)
{
    if(p == NULL || wd == NULL){
        return false;
    }
    for(int element = 0; wd[element] != '\0'; element ++){
        if(!isalpha(wd[element]) && wd[element] != '\''){
            return false;
        }
    }

    // Allocate memory for the word
    char* modi_word = (char*)malloc(strlen(wd) + 1);
    if(modi_word == NULL){
        return false;
    }

    strcpy(modi_word, wd);
    // Lowercase
    for(int element = 0; modi_word[element] != '\0'; element ++){
        modi_word[element] = tolower(modi_word[element]);
    }

    // word to hash
    unsigned int indx = word2hash(modi_word);
    if(indx >= TABLE_SIZE){
        free(modi_word);
        return false;
    }
    hash* current = p->table[indx];

    while(current != NULL){
        if(strcmp(current->word, modi_word) == 0){
            current->freq ++;
            free(modi_word);
            return false;
        }
        current = current->next;
    }
    hash* new_node = new_hash(p, modi_word, indx);
    if(new_node == NULL){
        free(modi_word);
        return false;
    }

    return true;
}

hash* new_hash(dict* p, char* modi_word, int indx)
{
    if(p == NULL || modi_word == NULL || indx >= TABLE_SIZE){
        return NULL;
    }
    hash* new_node = (hash*)malloc(sizeof(hash));

    if(new_node == NULL){
        return NULL;
    }

    new_node->word = modi_word;
    new_node->freq = 1;
    new_node->next = p->table[indx];
    p->table[indx] = new_node; 

    return new_node;  
}

int dict_wordcount(const dict* p)
{
    if(p == NULL){
        return 0;
    }

    int word_count = 0;

    for(int element = 0; element < TABLE_SIZE; element ++){
        hash* current = p->table[element];
        while(current != NULL){
            word_count += current->freq;
            current = current->next;
        }
    }

    return word_count;
}

void dict_free(dict** d)
{

    if(d == NULL || *d == NULL){
        return;
    }

    for(int element = 0; element < TABLE_SIZE; element ++){
        hash* current = (*d)->table[element];
        while(current != NULL){
            hash* temp = current;
            current = current->next;
            free(temp->word);
            free(temp);
        }
    }
    free(*d);
    *d = NULL;
}


int dict_mostcommon(const dict* p)
{
    if(p == NULL){
        return 0;
    }

    int most_common = 0;

    for(int element = 0; element < TABLE_SIZE; element ++){
        hash* current = p->table[element];
        while(current != NULL){
            if(current->freq > most_common){
                most_common = current->freq;
            }
            current = current->next;
        }
    }
    return most_common;

}

void test(void)
{
    assert(test_init() == true);
    assert(test_spell() == true);
    assert(test_addword() == true);
    assert(test_wordcount() == true);
    assert(test_mostcommon() == true);
    assert(test_free() == true);
    test_insert_time();
    test_search_time();

}


bool test_init(void)
{
    const dict* test0 = dict_init();
    if(!test0){
        return false; 
    }
    for(int elemeent = 0; elemeent < ALPHA; elemeent ++){
        if(test0->table[elemeent] != NULL){
            return false;
        }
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
    // Empty table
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
    if(!dict_addword((dict*)test3, str3)){
        return false;
    }
    if(dict_spell(test3,str3) == NULL){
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

bool test_wordcount(void)
{
    // The root node is empty
    const dict* test0 = NULL;
    if(dict_wordcount(test0) != 0){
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
    if(dict_mostcommon(test0) != 0){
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
void test_insert_time(void)
{
    const dict* test0 = dict_init();

    char str[MAXSTR];
    str[0] = '\0';
    //int wd_count = 0;

    // Open the file
    FILE* fp = fopen("english_65197.txt", "rt");
    if(!fp){
        exit(EXIT_FAILURE);
    }
    // Set the start clock
    //clock_t start_time = clock();

    while(fgets(str, MAXSTR, fp) != NULL){
        char str2[MAXSTR];
        sscanf(str, "%s", str2);
        dict_addword((dict*)test0, str2);
        assert(dict_spell(test0, str2));
        //wd_count ++;
    }
    // Set the end clock
    //clock_t end_time = clock();

    fclose(fp);

    //double time_taken = ((double)(end_time - start_time)) / CLOCKS_PER_SEC;
    //printf("Insert [ english_65197.txt ] : [%f]\n",time_taken);
    
    // Calculate the memory usage
    long long int memory_usage = 0;
    for(int element = 0; element < TABLE_SIZE; element ++){
        hash* current = test0->table[element];
        while(current != NULL){
            memory_usage += sizeof(current->word);
            current = current->next;
        }
    }

    dict_free((dict**)&test0);
}

void test_search_time(void)
{
   const dict* test0 = dict_init();

    char str[MAXSTR];
    str[0] = '\0';
    int wd_count = 0;

    // Open the file
    FILE* fp = fopen("p-and-p-words.txt", "rt");
    if(!fp){
        exit(EXIT_FAILURE);
    }
    // Set the start clock
    //clock_t start_time = clock();

    while(fgets(str, MAXSTR, fp) != NULL){
        char str2[MAXSTR];
        sscanf(str, "%s", str2);
        dict_spell(test0,str2);
        wd_count ++;
    }
    // Set the end clock
    //clock_t end_time = clock();

    fclose(fp);

    //double time_taken = ((double)(end_time - start_time)) / CLOCKS_PER_SEC;
    //printf("Search [ english_65197.txt ] : [%f]\n",time_taken);

    dict_free((dict**)&test0); 
}
