#ifndef MDICT_H
#define MDICT_H

struct Dictionary {
    char* engl; 
    char* rus;  
};

void dict_init(Dictionary*& dict, int& n, int& cap);

void dict_free(Dictionary*& dict, int& n, int& cap);

void dict_print(const Dictionary* dict, int n);

void dict_add(Dictionary*& dict, int& n, int& cap, const char* engl, const char* rus);

bool dict_remove_by_engl(Dictionary*& dict, int& n, const char* engl);

const char* dict_translate_en_ru(const Dictionary* dict, int n, const char* engl);

const char* dict_translate_ru_en(const Dictionary* dict, int n, const char* rus);

bool dict_save_to_file(const Dictionary* dict, int n, const char* filename);

int dict_find_en_bin(const Dictionary* dict, int n, const char* engl);

int dict_lower_bound_en(const Dictionary* dict, int n, const char* engl);

#endif
