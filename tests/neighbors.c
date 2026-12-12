#define _GNU_SOURCE

#include <ctype.h>
#include <dlfcn.h>
#include <errno.h>
#include <inttypes.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

typedef struct {
    int32_t x;
    int32_t y;
} Coord;

_Static_assert(sizeof(Coord) == 8 && offsetof(Coord, y) == 4,
               "Unexpected PlotCoord layout");

typedef void (*ConstructCoord)(Coord *, int32_t, int32_t);
/* Both overloads receive their result storage as the first ABI argument. */
typedef Coord *(*AdjacentByXY)(Coord *, int32_t, int32_t, int32_t,
                              int32_t, int32_t, bool, bool);
typedef Coord *(*AdjacentByCoord)(Coord *, const Coord *, int32_t,
                                 int32_t, int32_t, bool, bool);

enum Field {
    PROTOCOL,
    WIDTH,
    HEIGHT,
    WRAP_X,
    WRAP_Y,
    X,
    Y,
    DIRECTION,
    FIELD_COUNT
};

static _Noreturn void fail(const char *message, const char *detail)
{
    if (detail != NULL) {
        fprintf(stderr, "neighbors: %s: %s\n", message, detail);
    } else {
        fprintf(stderr, "neighbors: %s\n", message);
    }
    fflush(stdout);
    _exit(EXIT_FAILURE);
}

static void *load_symbol(void *handle, const char *name, uintptr_t offset)
{
    void *symbol = dlsym(handle, name);
    if (symbol == NULL) {
        fail("could not resolve symbol", name);
    }

    Dl_info info;
    if (dladdr(symbol, &info) == 0 || info.dli_fbase == NULL ||
        (uintptr_t)symbol < (uintptr_t)info.dli_fbase ||
        (uintptr_t)symbol - (uintptr_t)info.dli_fbase != offset) {
        fail("unexpected symbol offset", name);
    }
    return symbol;
}

static bool parse_fields(const char *line, int32_t fields[FIELD_COUNT])
{
    for (size_t index = 0; index < FIELD_COUNT; ++index) {
        char *end;
        errno = 0;
        const intmax_t value = strtoimax(line, &end, 10);
        if (end == line || errno == ERANGE || value < INT32_MIN ||
            value > INT32_MAX || (*end != '\0' && !isspace((unsigned char)*end))) {
            return false;
        }
        fields[index] = (int32_t)value;
        line = end;
    }
    while (isspace((unsigned char)*line)) {
        ++line;
    }
    return *line == '\0';
}

static int run_fixture(int argc, char **argv, char **envp)
{
    (void)argc;
    (void)argv;
    (void)envp;

    const char *path = getenv("C6_NEIGHBORS_GAMECORE");
    if (path == NULL || *path != '/') {
        fail("C6_NEIGHBORS_GAMECORE must be an absolute path", NULL);
    }
    void *gamecore = dlopen(path, RTLD_NOW | RTLD_LOCAL);
    if (gamecore == NULL) {
        fail("could not load GameCore", dlerror());
    }
    const ConstructCoord construct = (ConstructCoord)load_symbol(
        gamecore, "_ZN8GameCore9PlotCoordC2Eii", 0x1fe6b30);
    const AdjacentByXY adjacent_xy = (AdjacentByXY)load_symbol(
        gamecore, "_ZN8GameCore3Map20GetAdjacentPlotCoordEiiNS_14DirectionTypesEiibb",
        0x2bbc630);
    const AdjacentByCoord adjacent_coord = (AdjacentByCoord)load_symbol(
        gamecore, "_ZN8GameCore3Map20GetAdjacentPlotCoordERKNS_9PlotCoordENS_14DirectionTypesEiibb",
        0x2c48160);

    char *line = NULL;
    size_t capacity = 0;
    ssize_t length;
    while ((length = getline(&line, &capacity, stdin)) >= 0) {
        int32_t fields[FIELD_COUNT];
        if (memchr(line, '\0', (size_t)length) != NULL || !parse_fields(line, fields) ||
            fields[PROTOCOL] != 2 || fields[WIDTH] <= 0 || fields[HEIGHT] <= 0 ||
            fields[WRAP_X] < 0 || fields[WRAP_X] > 1 ||
            fields[WRAP_Y] < 0 || fields[WRAP_Y] > 1 ||
            fields[X] < 0 || fields[X] >= fields[WIDTH] ||
            fields[Y] < 0 || fields[Y] >= fields[HEIGHT] ||
            fields[DIRECTION] < -1 || fields[DIRECTION] > 5) {
            fail("invalid input row", NULL);
        }

        const bool wrap_x = fields[WRAP_X] != 0;
        const bool wrap_y = fields[WRAP_Y] != 0;
        Coord input;
        Coord xy_result;
        Coord coord_result;
        construct(&input, fields[X], fields[Y]);
        construct(&xy_result, INT32_MIN, INT32_MIN);
        construct(&coord_result, INT32_MAX, INT32_MAX);

        const Coord *xy_return = adjacent_xy(
            &xy_result, fields[X], fields[Y], fields[DIRECTION],
            fields[WIDTH], fields[HEIGHT], wrap_x, wrap_y);
        const Coord *coord_return = adjacent_coord(
            &coord_result, &input, fields[DIRECTION],
            fields[WIDTH], fields[HEIGHT], wrap_x, wrap_y);
        if (xy_return != &xy_result || coord_return != &coord_result) {
            fail("native overload returned unexpected result storage", NULL);
        }
        if (input.x != fields[X] || input.y != fields[Y]) {
            fail("native coordinate input changed", NULL);
        }
        if (xy_result.x != coord_result.x || xy_result.y != coord_result.y) {
            fail("native overloads disagree", NULL);
        }
        if (printf("%" PRId32 " %" PRId32 "\n", xy_result.x, xy_result.y) < 0) {
            fail("could not write result", NULL);
        }
    }
    free(line);
    if (ferror(stdin) || !feof(stdin)) {
        fail("could not read input", NULL);
    }
    if (fflush(stdout) == EOF) {
        fail("could not flush results", NULL);
    }
    _exit(EXIT_SUCCESS);
}

typedef int (*Main)(int, char **, char **);
typedef void (*Callback)(void);
typedef int (*StartMain)(Main, int, char **, Callback, Callback, Callback, void *);

int __libc_start_main(Main application_main, int argc, char **argv,
                      Callback init, Callback fini, Callback rtld_fini,
                      void *stack_end)
{
    (void)application_main;
    const StartMain start_main = (StartMain)dlsym(RTLD_NEXT, "__libc_start_main");
    if (start_main == NULL) {
        fail("could not resolve __libc_start_main", dlerror());
    }
    return start_main(run_fixture, argc, argv, init, fini, rtld_fini, stack_end);
}
