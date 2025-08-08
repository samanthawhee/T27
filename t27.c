#include "t27.h"
// Convertion
dict* dict_init(void);
int char2indx(char c);
char indx2char(int index);
dict* letter2node(dict* p, const char* str);
char node2letter(const dict* p);
// Main functions
dict* dict_spell(const dict* p, const char* str);
bool dict_addword(dict* p, const char* wd);
int dict_nodecount(const dict* p);
int dict_wordcount(const dict* p);
int dict_mostcommon(const dict* p);
void dict_free(dict** d);
unsigned dict_cmp(dict* p1, dict* p2);
void dict_autocomplete(const dict* p, const char* wd, char* ret);
void test(void);

// Sub functions for autocomplete
const dict* find_ancestor(const dict* p, const char* wd);
void find_most_store(const dict* ancestor, const dict* travel, char* ret);
void travel_and_store(const dict* ancestor, const dict* travel, int* found, int common_number, char* ret);
void store_word(const dict* ancestor, const dict* travel, char* ret, int word_indx);
void reverse_ret(char* ret);

// Test functions
bool test_init(void);
bool test_spell(void);
bool test_addword(void);
bool test_nodecount(void);
bool test_wordcount(void);
bool test_mostcommon(void);
bool test_free(void);
bool test_cmp(void);
bool test_autocomplete(void);
void test_insert_time(void);
void test_search_time(void);
unsigned int dict_memory(const dict* p);

dict* dict_init(void)
{
    // Allocate memory for the new root node
    dict* new_node = malloc(sizeof(dict));

    if(new_node == NULL){
        //printf("failed to initialize dictionary node\n");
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
    //const char* original_word = wd;
    // Check if the passed values format correctly
    if(p == NULL || wd == NULL){
        //printf("Invalid input\n");
        return false;
    }

    char *modi_word = (char*)malloc(strlen(wd) + 1);
    if(modi_word == NULL){
        return false;
    }
    strcpy(modi_word,wd);
    char* modi_word_ptr = modi_word;

    // Lowercase
    for(int element = 0; modi_word[element] != '\0'; element ++){
        modi_word[element] = tolower(modi_word[element]);
    }
    dict* last_node = dict_spell(p, modi_word);
    if(last_node != NULL){
        last_node->freq ++;
        //printf("[%s] add the frenquency to : [%d]\n", original_word, last_node->freq);
        free(modi_word_ptr);
        return false;
    }
    // Create and assign the node
    while(*modi_word !='\0'){
        int index = char2indx(*modi_word);
        if (index == -1){
            //printf("The word includes non-alphabet character : [%c]\n", *modi_word);
            free(modi_word_ptr);
            return false;
        }
        
        if(p->dwn[index] == NULL){
            p->dwn[index] = dict_init();
            p->dwn[index]->up = p;            
        }

        p = p->dwn[index];
        modi_word ++;
    }
    p->terminal = true;
    p->freq ++;
    //printf("[%s] frenquency : [%d]\n", original_word, p->freq);
    free(modi_word_ptr);

    return true;
}

dict* dict_spell(const dict* p, const char* str)
{
    if(str == NULL || p == NULL){
        return NULL;
    }

    //const char* original_str = str;

    char *modi_word = (char*)malloc(strlen(str) + 1);
    if(modi_word == NULL){
        return false;
    }

    strcpy(modi_word,str);

    // Lowercase
    for(int element = 0; modi_word[element] != '\0'; element ++){
        modi_word[element] = tolower(modi_word[element]);
    }

    char* modi_word_ptr = modi_word;

    while(*modi_word !='\0'){
        int index = char2indx(*modi_word);
        if(index == -1){
            //printf("The word includes non-alphabet character : [%c]\n", *modi_word);
            free(modi_word_ptr);
            return NULL;
        }

        if (p->dwn[index] == NULL){
            //printf("[%s] does not exist\n", original_str);
            free(modi_word_ptr);
            return NULL;
        }

        p = p->dwn[index];
        modi_word ++;
    }

    if(!p->terminal){
        //printf("[%s] does not exist\n", original_str);
        free(modi_word_ptr);
        return NULL;
    }
    //printf("[%s] does exist\n", original_str);
    free(modi_word_ptr);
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

char node2letter(const dict* p){
    if(p == NULL || p->up == NULL){
        return '\0';
    }

    for(int element = 0; element < ALPHA; element ++){
        if(p == p->up->dwn[element] && p->up->dwn[element] != NULL){
            return 'a' + element;
        }
    }

    return '\0';
}

void dict_autocomplete(const dict* p, const char* wd, char* ret)
{
    if(p == NULL || *wd == '\0'){
        return;
    }
    const dict* ancestor = find_ancestor(p, wd);
    if(ancestor == NULL){
        return;
    }
    const dict* travel = ancestor;
    find_most_store(ancestor, travel, ret);
}

const dict* find_ancestor(const dict* p, const char* wd)
{
    if(*wd == '\0' || p == NULL){
        return NULL;
    }

    while(*wd !='\0'){
        int index = char2indx(*wd);
        if(index == -1){
            return NULL;
        }

        if (p->dwn[index] == NULL){
            return NULL;
        }

        p = p->dwn[index];
        //char current_letter = node2letter(p);
        //printf("find_ancestor : [%c]\n",current_letter);
        wd ++;
    }
    return p;
}


void find_most_store(const dict* ancestor, const dict* travel, char* ret)
{
    if(ancestor == NULL || travel == NULL){
        return;
    }
    int common_number = dict_mostcommon(ancestor);
    //printf("Common_number : [%d]\n", common_number);
    int found = 0;
    travel_and_store(ancestor, travel, &found, common_number, ret);
    reverse_ret(ret);
    //printf("Ret : [%s]\n", ret);
}


void travel_and_store(const dict* ancestor, const dict* travel, int* found, int common_number, char* ret){
    if(ancestor == NULL || travel == NULL || common_number == 0 || *found){
        if(ancestor == NULL){
            //printf("ancestor == NULL\n");
        }
        if(travel == NULL){
            //printf("ancestor == NULL\n");
        }
        return;
    }
    int word_indx = 0;
    if(travel->terminal && travel->freq == common_number && ancestor != travel){
        store_word(ancestor, travel, ret, word_indx);
        //printf("Ret : [%s]\n", ret);
        *found = 1;
        return;
    }
    for(int element = 0; element < ALPHA; element ++){
        if(travel->dwn[element] != NULL){
            travel_and_store(ancestor, travel->dwn[element], found, common_number, ret);
            if(*found){
                return;
            }
        }
    }
}
void store_word(const dict* ancestor, const dict* travel, char* ret, int word_indx){
    if(ancestor == NULL || travel == NULL){
        if(ancestor == NULL){
            //printf("ancestor == NULL\n");
        }
        if(travel == NULL){
            //printf("ancestor == NULL\n");
        }
        return;
    }
    if(travel == ancestor){
        ret[word_indx] = '\0';
        return;
    }
    char new_letter = node2letter(travel);
    //printf("new_letter : [%c]\n", new_letter);
    ret[word_indx] = new_letter;
    //printf("ret[%d] : [%c]\n", word_indx, ret[word_indx]);
    word_indx ++;
    store_word(ancestor, travel->up, ret, word_indx);
}
void reverse_ret(char* ret){
    int len = strlen(ret);
    for(int element = 0; element < len / 2; element ++){
        char tem = ret[element];
        ret[element] = ret[len - element - 1];
        ret[len - element - 1] = tem;
    }
}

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
    assert(test_init() == true);
    assert(test_spell() == true);
    assert(test_addword() == true);
    assert(test_nodecount() == true);
    assert(test_wordcount() == true);
    assert(test_mostcommon() == true);
    assert(test_free() == true);
    assert(test_cmp() == true);
    assert(test_autocomplete() == true);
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

bool test_autocomplete(void)
{   
    
    const dict* test0 = dict_init();
    const char* str0_0 = "car";
    const char* str0_1 = "cat";
    const char* str0_2 = "carry";
    const char* str0_3 = "cargo";
    int MAXSTR = 100;
    const char* wd = "ca";
    char* ret = (char*) malloc (MAXSTR * sizeof(char));
    if(ret == NULL){
        return false;
    }
    ret[0] = '\0';
    dict_addword((dict*)test0, str0_0);
    dict_addword((dict*)test0, str0_1);
    dict_addword((dict*)test0, str0_2);
    dict_addword((dict*)test0, str0_2);
    dict_addword((dict*)test0, str0_2);
    dict_addword((dict*)test0, str0_3);
    dict_addword((dict*)test0, str0_3);
    dict_addword((dict*)test0, str0_3);
    dict_autocomplete(test0, wd, ret);
    if(strcmp(ret, "rgo") != 0){
        free(ret);
        return false;
    }
    free(ret);
    dict_free((dict**)&test0);
    return true;
}

/*
void test_insert_time(void)
{
    const dict* test0 = dict_init();
    int MAXSTR01 = 50;
    char str01[MAXSTR01];
    str01[0] = '\0';
    //int wd_count = 0;

    // Open the file
    FILE* fp = fopen("english_65197.txt", "rt");
    if(!fp){
        exit(EXIT_FAILURE);
    }
    // Set the start clock
    //clock_t start_time = clock();

    while(fgets(str01, MAXSTR01, fp) != NULL){
        char str02[MAXSTR01];
        sscanf(str01, "%s", str02);
        dict_addword((dict*)test0, str02);
        assert(dict_spell(test0, str02));
        //wd_count ++;
    }
    // Set the end clock
    //clock_t end_time = clock();

    fclose(fp);

    //double time_taken = ((double)(end_time - start_time)) / CLOCKS_PER_SEC;
    //printf("Insert [ english_65197.txt ] : [%f]\n",time_taken);
    //printf("Word count : [%d]\n", wd_count);

    // Calculate the memory usage
    //long long int memory_usage = dict_memory(test0);
    
    //printf("Memory usage [%lld]\n", memory_usage);

    dict_free((dict**)&test0);
}

void test_search_time(void)
{
   const dict* test0 = dict_init();
    int MAXSTR01 = 50;
    char str[MAXSTR01];
    str[0] = '\0';
    //int wd_count = 0;

    // Open the file
    FILE* fp = fopen("p-and-p-words.txt", "rt");
    if(!fp){
        exit(EXIT_FAILURE);
    }
    // Set the start clock
    //clock_t start_time = clock();

    while(fgets(str, MAXSTR01, fp) != NULL){
        char str2[MAXSTR01];
        sscanf(str, "%s", str2);
        dict_spell(test0,str2);
        //wd_count ++;
    }
    // Set the end clock
    //clock_t end_time = clock();

    fclose(fp);

    //double time_taken = ((double)(end_time - start_time)) / CLOCKS_PER_SEC;
    //printf("Search [ p-and-p-words.txt ] : [%f]\n",time_taken);
    //printf("Word count : [%d]\n", wd_count);

    dict_free((dict**)&test0); 
}
unsigned int dict_memory(const dict* p)
{
    if(p == NULL){
        return 0;
    }
    unsigned long memory_usage = 0;
    memory_usage += sizeof(*p);

    for(int elemeent = 0; elemeent < ALPHA; elemeent ++){
        if(p->dwn[elemeent] != NULL){
            memory_usage += dict_memory(p->dwn[elemeent]);
        }
    }

    if(p->freq){
        memory_usage += sizeof(p->freq);
    }

    if(p->terminal){
        memory_usage += sizeof(p->terminal);
    }

   if(p->up != NULL){
        memory_usage += sizeof(*p->up);
    }
    return memory_usage;
}
*/