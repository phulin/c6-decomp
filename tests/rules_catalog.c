// Read-only calls on the collections of the initialized XP2 game.
#include <dlfcn.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define DEFINITION "_ZNK8GameCore10Definition"
typedef const void *Ptr;
typedef unsigned (*Index)(Ptr);
typedef Ptr (*Lookup)(Ptr, unsigned);
typedef Ptr (*ByName)(Ptr, const char *);

static void *getter(void *module, const char *type, const char *method)
{
    char symbol[192];
    snprintf(symbol, sizeof symbol, DEFINITION "%zu%s%zu%sEv", strlen(type), type, strlen(method), method);
    return dlsym(module, symbol);
}

static void *lookup(void *module, const char *type, const char *suffix)
{
    char symbol[192];
    snprintf(symbol, sizeof symbol, DEFINITION "33DefinitionCollectionWithTypeIndexINS0_%zu%sEE%s",
             strlen(type), type, suffix);
    return dlsym(module, symbol);
}

static int properties(void *module, FILE *out, Ptr row, unsigned (*hash)(const char *))
{
    Lookup find = dlsym(module, DEFINITION "11IProperties12FindPropertyEj");
    Lookup get = dlsym(module, DEFINITION "11IProperties11GetPropertyEj");
    int16_t (*kind)(Ptr) = dlsym(module, "_ZNK4Data12TypedVariant7GetTypeEv");
    const char *(*string)(Ptr) = dlsym(module, "_ZNK4Data12TypedVariantcvPKcEv");
    if (!find || !get || !kind || !string) return 210;
    const unsigned keys[] = {hash("CityStateCategory"), hash("CityStateCategor"), 0, UINT32_MAX};
    for (unsigned i = 0; i < 4; ++i) {
        Ptr found = find(row, keys[i]), value = get(row, keys[i]);
        const char *text = string(value);
        fprintf(out, " %d %d %d %s", found != NULL, found == value, kind(value), text ? text : "-");
    }
    return 0;
}

static int index_of(Index index, Ptr row)
{
    return row ? (int)index(row) : -1;
}

static int collection(void *module, FILE *out, const char *type, bool names)
{
    char symbol[128];
    snprintf(symbol, sizeof symbol, "_ZN8GameCore11Definitions%zuGet%sDefinitionsEv", strlen(type) + 14, type);
    Ptr (*definitions)(void) = dlsym(module, symbol);
    unsigned (*hash)(const char *) = dlsym(module, "_ZN8GameCore9Utilities8MakeHashEPKc");
    Index count = lookup(module, type, "8GetCountEv");
    Lookup at = lookup(module, type, "2AtEj");
    Ptr (*at_row)(Ptr, int) = lookup(module, type, "5AtRowEi");
    Lookup find = lookup(module, type, "4FindEj");
    Index index = getter(module, type, "GetCollectionIndex");
    int (*id)(Ptr) = getter(module, type, "GetDatabaseRowId");
    Index key = getter(module, type, "GetTypeHash");
    const char *(*name)(Ptr) = getter(module, type, "GetTypeName");
    ByName by_name = lookup(module, type, "4FindEPKc");
    int (*name_index)(Ptr, const char *) = lookup(module, type, "9FindIndexEPKc");
    int (*find_index)(Ptr, unsigned) = lookup(module, type, "9FindIndexEj");
    if (!definitions || !hash || !count || !at || !at_row || !find || !index || !id || !key ||
        !name || (names && (!by_name || !name_index || !find_index))) return 211;
    Ptr rows = definitions();
    if (!rows) return 212;
    unsigned size = count(rows);
    fprintf(out, "%s %u", type, size);
    const unsigned probes[] = {0, size, size + 1, 0x80000000u, UINT32_MAX};
    for (unsigned i = 0; i < 5; ++i) {
        unsigned n = probes[i];
        fprintf(out, " %d %d %d", index_of(index, at(rows, n)), index_of(index, at_row(rows, (int)n)),
                index_of(index, find(rows, n)));
        if (names) fprintf(out, " %d", find_index(rows, n));
    }
    fputc('\n', out);
    for (unsigned i = 0; i < size; ++i) {
        Ptr row = at(rows, i);
        if (!row || !name(row)) return 213;
        const char *text = name(row);
        fprintf(out, "%s %s %u %d %u %u %d %d %d", type, text, index(row), id(row), key(row),
                hash(text), at_row(rows, id(row)) == row, find(rows, i) == row, find(rows, key(row)) == row);
        if (names) {
            char truncated[256], lower[256];
            if (!*text || strlen(text) >= sizeof truncated) return 214;
            strcpy(truncated, text);
            truncated[strlen(text) - 1] = 0;
            strcpy(lower, text);
            if (*lower >= 'A' && *lower <= 'Z') *lower += 'a' - 'A';
            const char *queries[] = {text, truncated, lower, "", "C6_MISSING"};
            fprintf(out, " %d %d", find_index(rows, i), find_index(rows, key(row)));
            for (unsigned j = 0; j < 5; ++j)
                fprintf(out, " %u %d %d", hash(queries[j]), index_of(index, by_name(rows, queries[j])),
                        name_index(rows, queries[j]));
        }
#define COLLECTION(Type, Names, Fields) if (!strcmp(type, #Type)) { Fields }
#define VALUE(Field) { \
    int (*read_value)(Ptr) = getter(module, type, "Get" #Field); \
    if (!read_value) return 215; \
    fprintf(out, " %d", read_value(row)); \
}
#define LINK(Field, Target) { \
    Ptr (*read_link)(Ptr) = getter(module, type, "Get" #Field "Reference"); \
    Index target_index = getter(module, #Target, "GetCollectionIndex"); \
    if (!read_link || !target_index) return 216; \
    fprintf(out, " %d", index_of(target_index, read_link(row))); \
}
#define PROPERTIES() if (properties(module, out, row, hash)) return 210;
#include "rules_catalog.inc"
#undef COLLECTION
#undef VALUE
#undef LINK
#undef PROPERTIES
        fputc('\n', out);
    }
    return 0;
}

int compare_catalog(void *module, FILE *out)
{
#define COLLECTION(Type, Names, Fields) { \
    int result = collection(module, out, #Type, Names); \
    if (result) { fprintf(stderr, "catalog %s failed (%d)\n", #Type, result); return result; } \
}
#include "rules_catalog.inc"
#undef COLLECTION
    return 0;
}
