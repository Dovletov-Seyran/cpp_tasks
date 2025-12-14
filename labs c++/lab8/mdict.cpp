#include "mdict.hpp"
#include <iostream>
#include <fstream>

static int my_strlen(const char* s) {
    int len = 0;
    if (!s) return 0;
    while (s[len] != '\0') ++len;
    return len;
}

static char* my_strdup(const char* s) {
    int len = my_strlen(s);
    char* out = new char[len + 1];
    for (int i = 0; i < len; ++i) out[i] = s[i];
    out[len] = '\0';
    return out;
}

static int my_strcmp(const char* a, const char* b) {
    if (a == b) return 0;
    if (!a) return -1;
    if (!b) return 1;
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) return (unsigned char)a[i] - (unsigned char)b[i];
        ++i;
    }
    return (unsigned char)a[i] - (unsigned char)b[i];
}

static void free_entry(Dictionary& e) {
    delete[] e.engl;
    delete[] e.rus;
    e.engl = nullptr;
    e.rus  = nullptr;
}

static void ensure_capacity(Dictionary*& dict, int& cap, int need) {
    if (cap >= need) return;

    int newCap = (cap == 0 ? 1 : cap);
    while (newCap < need) newCap *= 2;

    Dictionary* nd = new Dictionary[newCap];
    for (int i = 0; i < newCap; ++i) {
        nd[i].engl = nullptr;
        nd[i].rus  = nullptr;
    }

    for (int i = 0; i < need && dict != nullptr && i < cap; ++i) {
        nd[i] = dict[i];
    }

    delete[] dict;
    dict = nd;
    cap = newCap;
}

void dict_init(Dictionary*& dict, int& n, int& cap) {
    dict = nullptr;
    n = 0;
    cap = 0;

    const char* en[10] = {"apple","book","cat","day","dog","house","milk","sun","tree","water"};
    const char* ru[10] = {"yabloko","kniga","kot","den","sobaka","dom","moloko","solnce","derevo","voda"};

    ensure_capacity(dict, cap, 10);
    for (int i = 0; i < 10; ++i) {
        dict[i].engl = my_strdup(en[i]);
        dict[i].rus  = my_strdup(ru[i]);
    }
    n = 10;
}

void dict_free(Dictionary*& dict, int& n, int& cap) {
    if (!dict) { n = 0; cap = 0; return; }
    for (int i = 0; i < n; ++i) free_entry(dict[i]);
    delete[] dict;
    dict = nullptr;
    n = 0;
    cap = 0;
}

void dict_print(const Dictionary* dict, int n) {
    std::cout << "----- СЛОВАРЬ (всего записей: " << n << ", сортировка по EN) -----\n";
    for (int i = 0; i < n; ++i) {
        std::cout << (i + 1) << ") " << dict[i].engl << " — " << dict[i].rus << "\n";
    }
    std::cout << "---------------------------------------------------------------\n";
}

int dict_lower_bound_en(const Dictionary* dict, int n, const char* engl) {
    int l = 0, r = n; // [l, r)
    while (l < r) {
        int m = l + (r - l) / 2;
        if (my_strcmp(dict[m].engl, engl) < 0) l = m + 1;
        else r = m;
    }
    return l;
}

int dict_find_en_bin(const Dictionary* dict, int n, const char* engl) {
    int pos = dict_lower_bound_en(dict, n, engl);
    if (pos < n && my_strcmp(dict[pos].engl, engl) == 0) return pos;
    return -1;
}

void dict_add(Dictionary*& dict, int& n, int& cap, const char* engl, const char* rus) {
    if (!engl || !rus) return;

    int idx = dict_find_en_bin(dict, n, engl);
    if (idx != -1) {
        delete[] dict[idx].rus;
        dict[idx].rus = my_strdup(rus);
        return;
    }

    ensure_capacity(dict, cap, n + 1);

    int pos = dict_lower_bound_en(dict, n, engl);

    for (int i = n; i > pos; --i) {
        dict[i] = dict[i - 1];
    }

    dict[pos].engl = my_strdup(engl);
    dict[pos].rus  = my_strdup(rus);
    ++n;
}

bool dict_remove_by_engl(Dictionary*& dict, int& n, const char* engl) {
    if (!dict || n <= 0 || !engl) return false;

    int idx = dict_find_en_bin(dict, n, engl);
    if (idx == -1) return false;

    free_entry(dict[idx]);

    for (int i = idx; i < n - 1; ++i) {
        dict[i] = dict[i + 1];
    }

    dict[n - 1].engl = nullptr;
    dict[n - 1].rus  = nullptr;

    --n;
    return true;
}

const char* dict_translate_en_ru(const Dictionary* dict, int n, const char* engl) {
    int idx = dict_find_en_bin(dict, n, engl);
    if (idx == -1) return nullptr;
    return dict[idx].rus;
}

const char* dict_translate_ru_en(const Dictionary* dict, int n, const char* rus) {
    if (!dict || !rus) return nullptr;
    for (int i = 0; i < n; ++i) {
        if (my_strcmp(dict[i].rus, rus) == 0) return dict[i].engl;
    }
    return nullptr;
}

bool dict_save_to_file(const Dictionary* dict, int n, const char* filename) {
    if (!filename) return false;

    std::ofstream out(filename, std::ios::binary);
    if (!out) return false;

    for (int i = 0; i < n; ++i) {
        int le = my_strlen(dict[i].engl);
        int lr = my_strlen(dict[i].rus);

        out.write(dict[i].engl, le + 1); 
        out.put('\n');
        out.write(dict[i].rus, lr + 1); 
        out.put('\n');
    }
    return true;
}
