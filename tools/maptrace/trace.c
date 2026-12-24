/* Records what a map script does to the stock libGameCore_XP2.so.
 *
 * Loaded through LD_AUDIT. The Lua bindings call GameCore through the PLT,
 * so la_symbind64 can put a recorder in front of each call that draws a
 * random number or changes the map. Recording runs only inside
 * Map::Generator::GenerateRandomMap, on its thread, and ends with a dump of
 * every plot.
 *
 * When generation starts, the process forks one child for each case in
 * <output>.config, so every case begins from the same state. A child writes
 * its trace to <output>.<case name> and exits. The process itself then exits
 * without generating a map. The config has one "name value" pair a line:
 *   port PATH      the library with c6_generate_map and c6_set_map_option
 *   mapsize HASH   replaces the map size the game asks for
 *   case NAME      starts a case; the lines below apply to it
 *   native 1       generate with c6_generate_map, not Lua
 *   seed N         reset the map's random numbers to this seed first
 *   map HASH N     set an integer map option, by the hash of its name
 *
 * This library has its own libc, so it makes raw system calls and uses
 * nothing that needs setting up. */
#define _GNU_SOURCE
#include <dlfcn.h>
#include <elf.h>
#include <fcntl.h>
#include <link.h>
#include <signal.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/syscall.h>
#include <ucontext.h>

typedef long (*function)(long, long, long, long, long, long, long, long, long);

static long raw(long number, long a, long b, long c) {
    long result;
    __asm__ volatile("syscall" : "=a"(result) : "a"(number), "D"(a), "S"(b), "d"(c) : "rcx", "r11", "memory");
    return result;
}

static int output = -1;
static char output_path[4096];
static char buffer[1 << 16];
static size_t used;

static void flush(void) {
    size_t at = 0;
    while (at < used) {
        long wrote = raw(SYS_write, output, (long)(buffer + at), (long)(used - at));
        if (wrote == -4) continue;
        if (wrote <= 0) raw(SYS_exit_group, 97, 0, 0);
        at += (size_t)wrote;
    }
    used = 0;
}

static void line(const char *format, ...) {
    if (used + 1024 > sizeof buffer) flush();
    va_list arguments;
    va_start(arguments, format);
    int count = vsnprintf(buffer + used, 1024, format, arguments);
    va_end(arguments);
    if (count < 0 || count >= 1024) {
        used += (size_t)snprintf(buffer + used, 1024, "error: a line was too long\n");
        return;
    }
    used += (size_t)count;
}

static void fail(const char *reason, const char *detail) {
    line("error: %s %s\n", reason, detail ? detail : "");
    flush();
    raw(SYS_exit_group, 98, 0, 0);
    __builtin_unreachable();
}

/* The thread that generates the map, by its thread pointer, or 0. */
static uintptr_t generating;
static uintptr_t thread_pointer(void) {
    uintptr_t self;
    __asm__("mov %%fs:0, %0" : "=r"(self));
    return self;
}
static int recording(void) { return generating && generating == thread_pointer(); }

static struct link_map *core, *host_libc;
static void *(*host_dlsym)(void *, const char *);
static char *(*host_dlerror)(void);

/* A symbol a loaded library defines, without asking this library's own
 * loader. */
static void *library_symbol(const struct link_map *library, const char *name) {
    const Elf64_Sym *symbols = NULL;
    const char *strings = NULL;
    const uint32_t *hash = NULL;
    for (const Elf64_Dyn *entry = library->l_ld; entry->d_tag != DT_NULL; ++entry) {
        if (entry->d_tag == DT_SYMTAB) symbols = (const void *)entry->d_un.d_ptr;
        if (entry->d_tag == DT_STRTAB) strings = (const void *)entry->d_un.d_ptr;
        if (entry->d_tag == DT_GNU_HASH) hash = (const void *)entry->d_un.d_ptr;
    }
    if (!symbols || !strings || !hash) fail("no symbol tables in", library->l_name);
    uint32_t value = 5381;
    for (const char *c = name; *c; ++c) value = value * 33 + (unsigned char)*c;
    const uint32_t bucket_count = hash[0], first = hash[1], bloom = hash[2];
    const uint32_t *buckets = hash + 4 + bloom * 2;
    const uint32_t *chain = buckets + bucket_count;
    uint32_t index = buckets[value % bucket_count];
    if (index >= first) {
        for (;; ++index) {
            uint32_t entry = chain[index - first];
            if ((entry | 1) == (value | 1) && symbols[index].st_shndx != SHN_UNDEF
                && !strcmp(strings + symbols[index].st_name, name))
                return (void *)(library->l_addr + symbols[index].st_value);
            if (entry & 1) break;
        }
    }
    fail("a library does not define", name);
    return NULL;
}
static void *core_symbol(const char *name) { return library_symbol(core, name); }

/* Plot coordinates are the two shorts GetX (0x20f31b0) and GetY read. */
static int plot_x(long plot) { return plot ? *(const int16_t *)(plot + 0x28) : -1; }
static int plot_y(long plot) { return plot ? *(const int16_t *)(plot + 0x2a) : -1; }

/* Each argument is recorded by one letter: i an int, b a bool, h an unsigned
 * short, s a string, p a plot, f a feature and direction in one register,
 * v a vector of ints, c a coordinate, o whether a pointer is set, and - for
 * an argument to leave out. The result uses the same
 * letters, or 0 for none. */
struct call {
    const char *name;
    const char *symbol;
    const char *arguments;
    char result;
    function original;
};

#define TERRAIN "_ZN8GameCore3Map7Terrain7Builder"
#define STARTS "_ZN8GameCore3Map15StartPositioner"
#define PLOT "EPNS0_4Plot8InstanceE"
#define CALLS(X) \
    X(0, "Random", "_ZN8GameCore6Random3GetEtPKc", "-hs", 'h') \
    X(1, "SetTerrain", TERRAIN "14SetTerrainType" "EPNS0_4Plot8InstanceENS_12TerrainTypesE", "-pi", 0) \
    X(2, "SetFeature", TERRAIN "14SetFeatureType" "EPNS0_4Plot8InstanceENS_12FeatureTypesENS_14DirectionTypesE", "-pii", 'b') \
    X(3, "SetMultiTiledFeature", TERRAIN "24SetMultiTiledFeatureTypeERKN5eastl6vectorIiNS3_9allocatorEEENS2_12FeatureParamE", "-vf", 'b') \
    X(4, "SetContinent", TERRAIN "16SetContinentTypeEPNS0_4Plot8InstanceENS_14ContinentTypesE", "-pi", 0) \
    X(5, "SetNEOfRiver", TERRAIN "12SetNEOfRiverEPNS0_4Plot8InstanceEbNS_18FlowDirectionTypesE", "-pbi", 0) \
    X(6, "SetWOfRiver", TERRAIN "11SetWOfRiverEPNS0_4Plot8InstanceEbNS_18FlowDirectionTypesE", "-pbi", 0) \
    X(7, "SetNWOfRiver", TERRAIN "12SetNWOfRiverEPNS0_4Plot8InstanceEbNS_18FlowDirectionTypesE", "-pbi", 0) \
    X(8, "SetNEOfCliff", TERRAIN "12SetNEOfCliffEPNS0_4Plot8InstanceEb", "-pb", 0) \
    X(9, "SetWOfCliff", TERRAIN "11SetWOfCliffEPNS0_4Plot8InstanceEb", "-pb", 0) \
    X(10, "SetNWOfCliff", TERRAIN "12SetNWOfCliffEPNS0_4Plot8InstanceEb", "-pb", 0) \
    X(11, "AnalyzeChokepoints", TERRAIN "18AnalyzeChokepointsEv", "-", 0) \
    X(12, "StampContinents", TERRAIN "15StampContinentsEv", "-", 0) \
    X(13, "AddRiver", "_ZN8GameCore3Map5River7Manager8AddRiverEi", "-i", 'o') \
    X(14, "AddRiverEdge", "_ZN8GameCore3Map5River7Manager12AddRiverEdgeEiNS_14DirectionTypesEi", "-iii", 0) \
    X(15, "GenerateFloodplains", "_ZN8GameCore3Map5River7Manager19GenerateFloodplainsEbiiPN5eastl6vectorIiNS3_9allocatorEEE", "-biio", 0) \
    X(16, "AddIce", "_ZN8GameCore3Map7Feature7Manager6AddIceEiNS_16RandomEventTypesE", "-ii", 0) \
    X(17, "AddCoastalLowland", "_ZN8GameCore3Map7Terrain25CoastalLowlandDataHandler17AddCoastalLowlandEiNS_19CoastalLowlandTypesE", "-ii", 0) \
    X(18, "SetResource", "_ZN8GameCore3Map8Resource7Builder15SetResourceTypeEPNS0_4Plot8InstanceENS_13ResourceTypesEi", "-pii", 'b') \
    X(19, "SetImprovement", "_ZN8GameCore3Map11Improvement7Builder18SetImprovementTypeEPNS0_4Plot8InstanceENS_16ImprovementTypesENS_11PlayerTypesENS_14DirectionTypesEb", "-piiib", 0) \
    X(20, "RecalculateAreas", "_ZN8GameCore3Map4Area7Builder11RecalculateEv", "-", 0) \
    X(21, "Fractal", "_ZN8GameCore7Fractal8Instance10InitializeEiiiRNS_6RandomEiPS1_ii", "-iii-ioii", 0) \
    X(22, "BuildRidges", "_ZN8GameCore7Fractal8Instance12RidgeBuilderERNS_6RandomEiiii", "--iiii", 0) \
    X(23, "DivideIntoMajorRegions", STARTS "25DivideMapIntoMajorRegionsEijjb", "-iiib", 0) \
    X(24, "DivideIntoMinorRegions", STARTS "25DivideMapIntoMinorRegionsEi", "-i", 0) \
    X(25, "MarkMajorRegionUsed", STARTS "19MarkMajorRegionUsedEi", "-i", 0) \
    X(26, "PlaceOceanStarts", STARTS "19PlaceOceanStartCivsEbiRN5eastl6vectorIiNS2_9allocatorEEE", "-biv", 'i') \
    X(27, "SetStartLocation", "_ZN8GameCore6Player14StartingValues11SetLocationERNS0_8InstanceERKNS_9PlotCoordE", "--c", 0)

#define ENTRY(index, name, symbol, arguments, result) {name, symbol, arguments, result, 0},
static struct call calls[] = {CALLS(ENTRY)};
enum { call_count = sizeof calls / sizeof *calls };
static unsigned depth;

static long record(struct call *call, const long *a) {
    if (!recording()) return call->original(a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8]);
    char text[900];
    size_t at = 0;
    for (unsigned i = 0; call->arguments[i]; ++i) {
        const size_t room = sizeof text - at;
        const char kind = call->arguments[i];
        int count = 0;
        if (kind == 'i') count = snprintf(text + at, room, " %d", (int)a[i]);
        if (kind == 'b') count = snprintf(text + at, room, " %d", (unsigned char)a[i] != 0);
        if (kind == 'h') count = snprintf(text + at, room, " %u", (unsigned)(uint16_t)a[i]);
        if (kind == 's') count = snprintf(text + at, room, " \"%.200s\"", a[i] ? (const char *)a[i] : "(null)");
        if (kind == 'p') count = snprintf(text + at, room, " (%d,%d)", plot_x(a[i]), plot_y(a[i]));
        if (kind == 'f') count = snprintf(text + at, room, " %d %d", (int)a[i], (int)(a[i] >> 32));
        if (kind == 'o') count = snprintf(text + at, room, " %d", a[i] != 0);
        if (kind == 'c') count = snprintf(text + at, room, " (%d,%d)", ((const int *)a[i])[0], ((const int *)a[i])[1]);
        if (kind == 'v') {
            const int *begin = ((const int *const *)a[i])[0], *end = ((const int *const *)a[i])[1];
            for (; begin != end && at + 16 < sizeof text; ++begin)
                at += (size_t)snprintf(text + at, sizeof text - at, " #%d", *begin);
        }
        if (count < 0 || (size_t)count >= room) fail("arguments too long for", call->name);
        at += (size_t)count;
    }
    text[at] = 0;
    /* A call with others inside is written before them. */
    const unsigned level = depth++;
    if (!call->result) line("%*s%s%s\n", (int)level * 2, "", call->name, text);
    const long result = call->original(a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8]);
    if (call->result) {
        const int value = call->result == 'o' ? result != 0
            : call->result == 'b' ? (unsigned char)result != 0
            : call->result == 'h' ? (int)(uint16_t)result : (int)result;
        line("%*s%s%s = %d\n", (int)level * 2, "", call->name, text, value);
    }
    /* A crash then loses nothing but the call it happened in. */
    if (--depth == 0) flush();
    return result;
}

/* Every traced function takes integers and pointers, at most nine. */
#define WRAPPER(index, name, symbol, arguments, result) \
    static long call_##index(long a, long b, long c, long d, long e, long f, long g, long h, long i) { \
        const long all[] = {a, b, c, d, e, f, g, h, i}; \
        return record(&calls[index], all); \
    }
CALLS(WRAPPER)
#define REFERENCE(index, name, symbol, arguments, result) call_##index,
static const function wrappers[] = {CALLS(REFERENCE)};

struct map_case {
    char name[64];
    int native;
    int has_seed;
    unsigned seed;
    struct {
        unsigned hash;
        int value;
    } options[8];
    unsigned option_count;
};
static struct map_case cases[256];
static unsigned case_count;
static char port_path[4096];
static unsigned map_size;

static void read_config(void) {
    static char text[1 << 16];
    char path[4200];
    snprintf(path, sizeof path, "%s.config", output_path);
    const long file = raw(SYS_open, (long)path, O_RDONLY, 0);
    if (file < 0) fail("no trace config", path);
    const long size = raw(SYS_read, file, (long)text, sizeof text - 1);
    raw(SYS_close, file, 0, 0);
    if (size < 0 || size == sizeof text - 1) fail("the trace config cannot be read", path);
    struct map_case *current = NULL;
    for (char *row = text; *row;) {
        char *end = strchr(row, '\n');
        if (!end) fail("the trace config ends inside a line", path);
        *end = 0;
        if (!strncmp(row, "port ", 5)) {
            strncpy(port_path, row + 5, sizeof port_path - 1);
        } else if (!strncmp(row, "mapsize ", 8)) {
            map_size = (unsigned)strtoul(row + 8, NULL, 10);
        } else if (!strncmp(row, "case ", 5) && case_count < sizeof cases / sizeof *cases) {
            current = &cases[case_count++];
            strncpy(current->name, row + 5, sizeof current->name - 1);
        } else if (current && !strncmp(row, "native ", 7)) {
            current->native = row[7] == '1';
        } else if (current && !strncmp(row, "seed ", 5)) {
            current->has_seed = 1;
            current->seed = (unsigned)strtoul(row + 5, NULL, 10);
        } else if (current && !strncmp(row, "map ", 4) && current->option_count < 8) {
            char *rest;
            current->options[current->option_count].hash = (unsigned)strtoul(row + 4, &rest, 10);
            current->options[current->option_count++].value = (int)strtol(rest, NULL, 10);
        } else {
            fail("unknown trace config line", row);
        }
        row = end + 1;
    }
}

static void *random_numbers(void) { return core_symbol("_ZN8GameCore3Map9Generator10ms_kRandomE"); }

/* The seed and call count follow the vtable pointer in Random. */
static void line_random(const char *when) {
    const unsigned *random = random_numbers();
    line("%s: random seed %u, %u calls\n", when, random[2], random[3]);
}

static void dump_map(void) {
#define PLOT_GETTER "_ZNK8GameCore3Map4Plot8Instance"
    static const struct {
        const char *name;
        const char *symbol;
        int is_bool;
    } values[] = {
        {"terrain", PLOT_GETTER "14GetTerrainTypeEv", 0},
        {"feature", PLOT_GETTER "14GetFeatureTypeEv", 0},
        {"continent", PLOT_GETTER "16GetContinentTypeEv", 0},
        {"resource", PLOT_GETTER "15GetResourceTypeEv", 0},
        {"count", PLOT_GETTER "16GetResourceCountEv", 0},
        {"improvement", PLOT_GETTER "18GetImprovementTypeEv", 0},
        {"river-ne", PLOT_GETTER "11IsNEOfRiverEv", 1},
        {"river-w", PLOT_GETTER "10IsWOfRiverEv", 1},
        {"river-nw", PLOT_GETTER "11IsNWOfRiverEv", 1},
        {"cliff-ne", PLOT_GETTER "11IsNEOfCliffEv", 1},
        {"cliff-w", PLOT_GETTER "10IsWOfCliffEv", 1},
        {"cliff-nw", PLOT_GETTER "11IsNWOfCliffEv", 1},
        {"start", PLOT_GETTER "14IsStartingPlotEv", 1},
    };
    enum { value_count = sizeof values / sizeof *values };
    int (*getters[value_count])(void *);
    for (unsigned i = 0; i < value_count; ++i) *(void **)&getters[i] = core_symbol(values[i].symbol);
    void *(*get_map)(void);
    int (*get_count)(void *);
    void *(*get_plot)(void *, int);
    *(void **)&get_map = core_symbol("_ZN8GameCore7Context7Globals6GetMapEv");
    *(void **)&get_count = core_symbol("_ZNK8GameCore3Map9IInstance12GetPlotCountEv");
    *(void **)&get_plot = core_symbol("_ZNK8GameCore3Map8Instance7GetPlotEi");
    void *map = get_map();
    const int count = get_count(map);
    for (int i = 0; i < count; ++i) {
        void *plot = get_plot(map, i);
        char text[600];
        size_t at = 0;
        for (unsigned v = 0; v < value_count; ++v) {
            int value = getters[v](plot);
            if (values[v].is_bool) value = (unsigned char)value != 0;
            at += (size_t)snprintf(text + at, sizeof text - at, " %s=%d", values[v].name, value);
        }
        line("plot (%d,%d)%s\n", plot_x((long)plot), plot_y((long)plot), text);
    }
}

static int (*lua_generate)(void *);
static void (*set_map_size)(void *, unsigned);

static void replace_map_size(void *configuration, unsigned size) {
    set_map_size(configuration, map_size ? map_size : size);
}

static struct link_map *port;

/* Writes the crash address and the stack's likely return addresses, as
 * offsets into the game library and the port. */
static void report_crash(int signal, siginfo_t *info, void *context) {
    const greg_t *registers = ((const ucontext_t *)context)->uc_mcontext.gregs;
    line("error: signal %d at address %p\n", signal, info->si_addr);
    const uintptr_t *stack = (const uintptr_t *)registers[REG_RSP];
    for (int i = -1, found = 0; i < 400 && found < 24; ++i) {
        const uintptr_t address = i < 0 ? (uintptr_t)registers[REG_RIP] : stack[i];
        const uintptr_t in_port = port ? address - port->l_addr : ~0ul;
        const uintptr_t in_core = address - core->l_addr;
        if (in_port < 0x200000) line("  port.so+0x%lx\n", in_port), ++found;
        else if (in_core < 0x3b00000) line("  libGameCore_XP2.so+0x%lx\n", in_core), ++found;
        else if (i < 0) line("  0x%lx\n", address);
    }
    flush();
    raw(SYS_exit_group, 96, 0, 0);
}

static void *port_symbol(const char *name) {
    if (!port) {
        if (!host_libc || !host_dlsym) fail("the game never looked up a symbol", NULL);
        /* dlopen would use this library's namespace, not the game's. */
        void *(*open)(Lmid_t, const char *, int);
        *(void **)&open = library_symbol(host_libc, "dlmopen");
        /* Let the port's undefined symbols find the loaded game library. */
        if (!open(LM_ID_BASE, core->l_name, RTLD_LAZY | RTLD_NOLOAD | RTLD_GLOBAL))
            fail("the game library cannot be made global:", host_dlerror ? host_dlerror() : NULL);
        port = open(LM_ID_BASE, port_path, RTLD_NOW);
        if (!port) fail("the port did not load:", host_dlerror ? host_dlerror() : NULL);
    }
    void *symbol = host_dlsym(port, name);
    if (!symbol) fail("the port does not define", name);
    return symbol;
}

static void run_case(void *generator, const struct map_case *map_case) {
    int (*set_handler)(int, const struct sigaction *, struct sigaction *);
    *(void **)&set_handler = library_symbol(host_libc, "sigaction");
    struct sigaction handler;
    memset(&handler, 0, sizeof handler);
    handler.sa_sigaction = report_crash;
    handler.sa_flags = SA_SIGINFO | SA_RESETHAND;
    set_handler(SIGSEGV, &handler, NULL);
    set_handler(SIGABRT, &handler, NULL);
    void (*reset)(void *, unsigned);
    int (*set_option)(unsigned, int);
    int (*native)(void);
    *(void **)&reset = core_symbol("_ZN8GameCore6Random5ResetEj");
    *(void **)&set_option = port_symbol("c6_set_map_option");
    *(void **)&native = port_symbol("c6_generate_map");
    for (unsigned i = 0; i < map_case->option_count; ++i)
        if (!set_option(map_case->options[i].hash, map_case->options[i].value))
            fail("a map option is not in the configuration", NULL);
    if (map_case->has_seed) reset(random_numbers(), map_case->seed);

    line_random("begin");
    generating = thread_pointer();
    const int result = map_case->native ? native() : lua_generate(generator);
    generating = 0;
    line("result %d\n", (unsigned char)result != 0);
    line_random("end");
    dump_map();
    line("complete\n");
    flush();
}

static int generate(void *generator) {
    /* The parent writes one line per case with the child's wait status. */
    for (unsigned i = 0; i < case_count; ++i) {
        flush();
        const long child = raw(SYS_fork, 0, 0, 0);
        if (child < 0) fail("cannot fork for", cases[i].name);
        if (child == 0) {
            char path[sizeof output_path + sizeof cases->name + 1];
            snprintf(path, sizeof path, "%.4095s.%.63s", output_path, cases[i].name);
            output = (int)raw(SYS_open, (long)path, O_WRONLY | O_CREAT | O_EXCL, 0600);
            if (output < 0) raw(SYS_exit_group, 99, 0, 0);
            raw(SYS_alarm, 60, 0, 0);
            run_case(generator, &cases[i]);
            raw(SYS_exit_group, 0, 0, 0);
        }
        int status = -1;
        register long usage __asm__("r10") = 0;
        long waited;
        do {
            __asm__ volatile("syscall" : "=a"(waited)
                             : "a"(SYS_wait4), "D"(child), "S"(&status), "d"(0), "r"(usage)
                             : "rcx", "r11", "memory");
        } while (waited == -4);
        line("case %s status %d\n", cases[i].name, waited == child ? status : -1);
    }
    line("complete\n");
    flush();
    raw(SYS_exit_group, 0, 0, 0);
    __builtin_unreachable();
}

unsigned int la_version(unsigned int version) {
    return version < LAV_CURRENT ? version : LAV_CURRENT;
}

static int ends_with(const char *text, const char *end) {
    const size_t length = strlen(text), end_length = strlen(end);
    return length >= end_length && !strcmp(text + length - end_length, end);
}

unsigned int la_objopen(struct link_map *map, Lmid_t space, uintptr_t *cookie) {
    *cookie = (uintptr_t)map;
    if (space != LM_ID_BASE) return 0;
    if (!map->l_name[0]) {
        char program[4096] = {0};
        raw(SYS_readlink, (long)"/proc/self/exe", (long)program, sizeof program - 1);
        if (!ends_with(program, "/Civ6")) return 0;
        static char environment[1 << 17];
        const long file = raw(SYS_open, (long)"/proc/self/environ", O_RDONLY, 0);
        size_t size = 0;
        for (long got; (got = raw(SYS_read, file, (long)(environment + size), (long)(sizeof environment - 1 - size))) > 0;)
            size += (size_t)got;
        raw(SYS_close, file, 0, 0);
        for (size_t i = 0; i < size; i += strlen(environment + i) + 1)
            if (!strncmp(environment + i, "C6_LUA_TRACE_OUTPUT=", 20))
                strncpy(output_path, environment + i + 20, sizeof output_path - 1);
        if (!output_path[0]) return 0;
        output = (int)raw(SYS_open, (long)output_path, O_WRONLY | O_CREAT | O_EXCL, 0600);
        if (output < 0) raw(SYS_exit_group, 99, 0, 0);
        read_config();
    }
    if (output < 0) return 0;
    if (ends_with(map->l_name, "libGameCore_XP2.so")) core = map;
    if (ends_with(map->l_name, "/libc.so.6")) host_libc = map;
    return LA_FLG_BINDTO | LA_FLG_BINDFROM;
}

uintptr_t la_symbind64(Elf64_Sym *symbol, unsigned int index, uintptr_t *from, uintptr_t *to,
                       unsigned int *flags, const char *name) {
    (void)index, (void)from, (void)flags;
    if (output < 0) return symbol->st_value;
    if (!strcmp(name, "dlsym")) *(void **)&host_dlsym = (void *)symbol->st_value;
    if (!strcmp(name, "dlerror")) *(void **)&host_dlerror = (void *)symbol->st_value;
    if (!strcmp(name, "_ZN8GameCore3App13Configuration3Map8Instance10SetMapSizeENS_12MapSizeTypesE")) {
        *(void **)&set_map_size = (void *)symbol->st_value;
        return (uintptr_t)replace_map_size;
    }
    if (!core || *to != (uintptr_t)core) return symbol->st_value;
    if (!strcmp(name, "_ZN8GameCore3Map9Generator17GenerateRandomMapEv")) {
        *(void **)&lua_generate = (void *)symbol->st_value;
        return (uintptr_t)generate;
    }
    for (unsigned i = 0; i < call_count; ++i) {
        if (strcmp(name, calls[i].symbol)) continue;
        *(void **)&calls[i].original = (void *)symbol->st_value;
        return (uintptr_t)wrappers[i];
    }
    return symbol->st_value;
}
