/* Records what a game does in the stock libGameCore_XP2.so.
 *
 * Loaded through LD_AUDIT. Nothing changes until the game first calls
 * Exports::Context::StartupGame, after the harness has placed its own hooks.
 * Then the lines of <output>.config take effect:
 *   core PATH       the stock library's file, to find code the harness changed
 *   coverage PLAN   put a breakpoint on each listed stock function that
 *                   the harness has not changed. The first call removes it and is recorded.
 *   record 1        log every random draw and every Exports::Game::Update
 *   content ID      also turn on this package of the game's content, such as an
 *                   expansion or leader pack. ID is from its .modinfo file.
 *                   The runner itself only turns on Gathering Storm.
 *   player SLOT CIVILIZATION LEADER   who plays, such as
 *                   player 0 CIVILIZATION_ROME LEADER_TRAJAN
 *   speed TYPE      the game speed, such as GAMESPEED_ONLINE
 *   era TYPE        the starting era, such as ERA_ATOMIC
 *   turnlimit COUNT  end the game after this many turns
 *   policies NAMES  which policies in harness/policies play, split by commas.
 *                   "random" gives harness/play's RandomPolicy.
 * <output> is a text log. <output>.setup has the settings of the new game.
 * <output>.seen has a 32-bit number for each function in the plan: its place in
 * the order of first calls, or 0.
 *
 * This library has its own libc, so it makes raw system calls and uses
 * nothing that needs setting up. */
#define _GNU_SOURCE
#include <elf.h>
#include <errno.h>
#include <fcntl.h>
#include <link.h>
#include <signal.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/syscall.h>
#include <ucontext.h>
#include <unistd.h>

static long raw(long number, long a, long b, long c) {
    long result;
    __asm__ volatile("syscall" : "=a"(result) : "a"(number), "D"(a), "S"(b), "d"(c) : "rcx", "r11", "memory");
    return result;
}

static char output_path[4096], core_path[4096], plan_path[4096];
static int output = -1, record;
static struct link_map *core, *program;

/* The log is written from any thread. */
static char buffer[1 << 16];
static size_t used;
static int lock;
static void take(void) { while (__atomic_exchange_n(&lock, 1, __ATOMIC_ACQUIRE)) __builtin_ia32_pause(); }
static void release(void) { __atomic_store_n(&lock, 0, __ATOMIC_RELEASE); }

static void write_all(int file, const void *data, size_t size) {
    for (size_t at = 0; at < size;) {
        const long wrote = raw(SYS_write, file, (long)data + (long)at, (long)(size - at));
        if (wrote == -EINTR) continue;
        if (wrote <= 0) raw(SYS_exit_group, 97, 0, 0);
        at += (size_t)wrote;
    }
}
static void flush(void) { write_all(output, buffer, used), used = 0; }

static void line(const char *format, ...) {
    if (used + 1024 > sizeof buffer) flush();
    va_list arguments;
    va_start(arguments, format);
    const int count = vsnprintf(buffer + used, 1024, format, arguments);
    va_end(arguments);
    used += count < 1024 ? (size_t)count : 1023;
}

static void fail(const char *reason, const char *detail) {
    line("error: %s %s\n", reason, detail ? detail : "");
    flush();
    raw(SYS_exit_group, 98, 0, 0);
    __builtin_unreachable();
}

/* A symbol a loaded library defines, or 0, without asking this library's loader. */
static uintptr_t find(const struct link_map *library, const char *name) {
    const Elf64_Sym *symbols = NULL;
    const char *strings = NULL;
    const uint32_t *hash = NULL;
    for (const Elf64_Dyn *entry = library->l_ld; entry->d_tag != DT_NULL; ++entry) {
        if (entry->d_tag == DT_SYMTAB) symbols = (const void *)entry->d_un.d_ptr;
        if (entry->d_tag == DT_STRTAB) strings = (const void *)entry->d_un.d_ptr;
        if (entry->d_tag == DT_GNU_HASH) hash = (const void *)entry->d_un.d_ptr;
    }
    if (!symbols || !strings || !hash) return 0;
    /* The loader adds the library's address to these only later. */
    if ((uintptr_t)symbols < library->l_addr) symbols = (const void *)((uintptr_t)symbols + library->l_addr);
    if ((uintptr_t)strings < library->l_addr) strings += library->l_addr;
    if ((uintptr_t)hash < library->l_addr) hash = (const void *)((uintptr_t)hash + library->l_addr);
    uint32_t value = 5381;
    for (const char *c = name; *c; ++c) value = value * 33 + (unsigned char)*c;
    const uint32_t bucket_count = hash[0], first = hash[1];
    const uint32_t *buckets = hash + 4 + hash[2] * 2, *chain = buckets + bucket_count;
    uint32_t index = buckets[value % bucket_count];
    if (index >= first) {
        for (;; ++index) {
            const uint32_t entry = chain[index - first];
            if ((entry | 1) == (value | 1) && symbols[index].st_shndx != SHN_UNDEF
                && !strcmp(strings + symbols[index].st_name, name))
                return library->l_addr + symbols[index].st_value;
            if (entry & 1) break;
        }
    }
    return 0;
}

static uintptr_t symbol(const struct link_map *library, const char *name) {
    const uintptr_t address = find(library, name);
    if (!address) fail("a library does not define", name);
    return address;
}

static void *map_file(const char *path, size_t *size) {
    const int file = open(path, O_RDONLY);
    struct stat information;
    if (file < 0 || fstat(file, &information) || !information.st_size) fail("cannot read", path);
    *size = (size_t)information.st_size;
    void *data = mmap(NULL, *size, PROT_READ, MAP_PRIVATE, file, 0);
    close(file);
    if (data == MAP_FAILED) fail("cannot map", path);
    return data;
}

static void make_writable(uintptr_t start, size_t size) {
    const uintptr_t page = start & ~4095ul;
    if (raw(SYS_mprotect, (long)page, (long)(((start + size + 4095) & ~4095ul) - page), PROT_READ | PROT_WRITE | PROT_EXEC))
        fail("cannot write code", NULL);
}

static void jump(uintptr_t from, uintptr_t to) {
    const intptr_t distance = (intptr_t)to - (intptr_t)(from + 5);
    if (distance != (int32_t)distance) fail("a replacement is too far away", NULL);
    const int32_t relative = (int32_t)distance;
    *(uint8_t *)from = 0xe9;
    memcpy((void *)(from + 1), &relative, 4);
}

static const uint8_t *core_file;

static const uint32_t *plan;
static uint32_t *seen, plan_size, order;
static uint8_t *saved;

static void plant_coverage(void) {
    size_t size;
    plan = map_file(plan_path, &size);
    plan_size = (uint32_t)(size / 4);
    char path[sizeof output_path + 8];
    snprintf(path, sizeof path, "%s.seen", output_path);
    const int file = open(path, O_RDWR | O_CREAT | O_EXCL, 0600);
    if (file < 0 || ftruncate(file, (off_t)size)) fail("cannot create", path);
    seen = mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_SHARED, file, 0);
    close(file);
    saved = mmap(NULL, plan_size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (seen == MAP_FAILED || saved == MAP_FAILED) fail("cannot map memory", NULL);
    uint32_t planted = 0;
    for (uint32_t i = 0; i < plan_size; ++i) {
        uint8_t *code = (uint8_t *)(core->l_addr + plan[i]);
        saved[i] = *code;
        /* An entry the harness changed is left alone and shows as never run. */
        if (memcmp(code, core_file + plan[i], 8)) continue;
        *code = 0xcc, ++planted;
    }
    line("watching %u of %u\n", planted, plan_size);
}

static unsigned (*random_get)(void *, unsigned short, const char *);
static unsigned long main_thread;
static unsigned long thread_pointer(void) {
    unsigned long self;
    __asm__("mov %%fs:0, %0" : "=r"(self));
    return self;
}

static unsigned recorded_random(void *random, unsigned short bound, const char *label) {
    const unsigned result = random_get(random, bound, label);
    /* The seed and call count follow the vtable pointer in Random. */
    const uint32_t *state = (const uint32_t *)random;
    take();
    line("random %u %u %u %u %s%s\n", state[2], state[3], bound, result, label ? label : "",
         thread_pointer() == main_thread ? "" : " (another thread)");
    release();
    return result;
}

static void (*game_update)(void *);

/* Exports::Game::Update passes on the game it holds. */
static void recorded_update(void **exported_game) {
    game_update(exported_game[1]);
    take();
    line("update\n");
    flush();
    release();
}

/* plugin.cpp writes its lines through this. */
static void plugin_line(const char *text) {
    take();
    line("%s\n", text);
    flush();
    release();
}

static long recorded_new_game(void **exported_context, const char *settings, void *errors);

static void start_recording(void) {
    main_thread = thread_pointer();
    const uintptr_t get = symbol(core, "_ZN8GameCore6Random3GetEtPKc");
        /* Get starts with whole pushes, which can run anywhere. */
        static const uint8_t pushes[5] = {0x55, 0x41, 0x57, 0x41, 0x56};
        if (memcmp((void *)get, pushes, 5)) fail("Random::Get is not as expected", NULL);
        uint8_t *copy = mmap(NULL, 4096, PROT_READ | PROT_WRITE | PROT_EXEC, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
        if (copy == MAP_FAILED) fail("cannot map memory", NULL);
        memcpy(copy, pushes, 5);
        jump((uintptr_t)copy + 5, get + 5);
        *(void **)&random_get = copy;
    make_writable(get, 5);
    jump(get, (uintptr_t)recorded_random);

    static const uint8_t forward[] = {0x48, 0x8b, 0x7f, 0x08, 0xe9};
    const uintptr_t start = symbol(core, "_ZN8GameCore7Exports7Context17InitializeNewGameEPKN4Data15TypedVariantMapEPNS_10Interfaces14IErrorResults1E");
    static const uint8_t held[] = {0x48, 0x8b, 0x7f, 0x08, 0x48, 0x8b, 0x07};
    if (memcmp(core_file + (start - core->l_addr), held, sizeof held)) fail("InitializeNewGame is not as expected", NULL);
    jump(start, (uintptr_t)recorded_new_game);

    const uintptr_t update = symbol(core, "_ZN8GameCore7Exports4Game6UpdateEv");
    if (memcmp(core_file + (update - core->l_addr), forward, sizeof forward)) fail("Game::Update is not as expected", NULL);
    *(void **)&game_update = (void *)symbol(core, "_ZN8GameCore4Game8Instance6UpdateEv");
    jump(update, (uintptr_t)recorded_update);
}

/* Data::TypedVariant and the two keyed containers a game's settings use. */
struct variant { int16_t type, modifier; union { int64_t whole; uint32_t number; float real; const void *pointer; } value; uint32_t size, count; };
enum { BOOL = 1, INT32, UINT32, FLOAT, TEXT, MAP = 10, VECTOR = 11, INT64 = 20, UINT64, VECTOR_MAP };
struct node { struct node *right, *left, *parent; long color; uint32_t key; struct variant variant; };

static void setup_variant(int file, uint32_t key, const struct variant *variant);
static void setup_node(int file, const struct node *node) {
    if (!node) return;
    setup_node(file, node->left);
    setup_variant(file, node->key, &node->variant);
    setup_node(file, node->right);
}

static void setup_container(int file, int type, const char *container) {
    if (type == MAP) {
        setup_node(file, *(struct node *const *)(container + 0x40));
    } else if (type == VECTOR) {
        const struct variant *const *range = (const void *)(container + 0x28);
        for (const struct variant *entry = range[0]; entry < range[1]; ++entry) setup_variant(file, 0, entry);
    } else {
        const struct entry { uint32_t key; struct variant variant; } *const *range = (const void *)(container + 0x28);
        for (const struct entry *entry = range[0]; entry < range[1]; ++entry) setup_variant(file, entry->key, &entry->variant);
    }
}

/* One "key type value" line each, with containers between braces. */
static void setup_variant(int file, uint32_t key, const struct variant *variant) {
    char text[4200];
    int size;
    if (variant->modifier && variant->type != TEXT) fail("a setting is an array", NULL);
    switch (variant->type) {
    case 0: size = snprintf(text, sizeof text, "%u none\n", key); break;
    case BOOL: size = snprintf(text, sizeof text, "%u bool %d\n", key, variant->value.number & 1); break;
    case INT32: size = snprintf(text, sizeof text, "%u int %d\n", key, (int)variant->value.number); break;
    case UINT32: size = snprintf(text, sizeof text, "%u uint %u\n", key, variant->value.number); break;
    case FLOAT: size = snprintf(text, sizeof text, "%u float %a\n", key, (double)variant->value.real); break;
    case INT64: size = snprintf(text, sizeof text, "%u int64 %ld\n", key, variant->value.whole); break;
    case UINT64: size = snprintf(text, sizeof text, "%u uint64 %lu\n", key, (uint64_t)variant->value.whole); break;
    case TEXT: size = snprintf(text, sizeof text, "%u text %s\n", key, variant->value.pointer ? (const char *)variant->value.pointer : ""); break;
    case MAP: case VECTOR: case VECTOR_MAP:
        size = snprintf(text, sizeof text, "%u %s {\n", key, variant->type == MAP ? "map" : variant->type == VECTOR ? "vector" : "vectormap");
        write_all(file, text, (size_t)size);
        if (variant->value.pointer) setup_container(file, variant->type, variant->value.pointer);
        size = snprintf(text, sizeof text, "}\n");
        break;
    default:
        snprintf(text, sizeof text, "%d", variant->type);
        fail("a setting has type", text);
    }
    write_all(file, text, (size_t)size < sizeof text ? (size_t)size : sizeof text - 1);
}

/* Exports::Context::InitializeNewGame passes on the context it holds. */
static long recorded_new_game(void **exported_context, const char *settings, void *errors) {
    char path[sizeof output_path + 8];
    snprintf(path, sizeof path, "%s.setup", output_path);
    const int file = open(path, O_WRONLY | O_CREAT | O_EXCL, 0600);
    if (file < 0) fail("cannot create", path);
    setup_container(file, MAP, settings);
    close(file);
    void **held = exported_context[1];
    long (*new_game)(void *, const char *, void *);
    *(void **)&new_game = (*(void ***)held)[6];
    return new_game(held, settings, errors);
}

static char content[40][40];
static unsigned content_count;
static char leaders[8][2][64];
static char map_size[64], game_speed[64], start_era[64];
static int turn_limit;
/* Who plays, for play.so. */
static char policies[256] = "random";
static int city_states = -1;
#define PROGRAM(result, name) ((result (*)())symbol(program, name))
#define GAME_CONFIGURATION "_ZN8GameCore3App13Configuration4Game8Instance"
#define PLAYER_CONFIGURATION "_ZN8GameCore3App13Configuration6Player8Instance"

/* Replaces the runner's c6_linux_new_game_content_enable. */
static int enable_content(void) {
    char *const framework = ((char *(*)(void))symbol(program, "_ZN19AppModdingFramework11GetInstanceEv"))();
    void *const packages = ((void *(*)(char *))symbol(program, "_ZN19AppModdingFramework19GetModdingFrameworkEv"))(framework);
    void *const game = ((void *(*)(void))symbol(program, "_ZN8GameCore3App13Configuration4Game17EditConfigurationEv"))();
    for (unsigned i = 0; i < content_count; ++i) {
        _Alignas(16) unsigned char id[16];
        int32_t handle;
        ((void (*)(void *, const char *))symbol(program, "_ZN7Modding5ModIdC2EPKc"))(id, content[i]);
        ((void (*)(void *))symbol(program, "_ZN7Modding9ModHandleC2Ev"))(&handle);
        if (!((_Bool (*)(void *, void *, void *))symbol(program, "_ZNK7Modding9Framework12GetModHandleERKNS_5ModIdERNS_9ModHandleE"))(packages, id, &handle))
            fail("the game does not have content", content[i]);
        ((void (*)(void *, void *))symbol(program, "_ZN8GameCore3App13Configuration4Game8Instance13AddEnabledModERKN7Modding9ModHandleE"))(game, &handle);
        ((void (*)(void *, void *))symbol(program, "_ZN8GameCore3App13Configuration4Game8Instance14AddRequiredModERKN7Modding9ModHandleE"))(game, &handle);
    }
    uint32_t (*const hash)(const char *) = (uint32_t (*)(const char *))symbol(program, "_ZN8GameCore8MakeHashEPKc");
    void (*const set_number)(void *, uint32_t, int) = (void (*)(void *, uint32_t, int))symbol(program, "_ZN4Data15TypedVariantMap10SetVariantEji");
    if (map_size[0]) {
        void *const map = PROGRAM(void *, "_ZN8GameCore3App13Configuration4Game8Instance20EditMapConfigurationEv")(game);
        PROGRAM(void, "_ZN8GameCore3App13Configuration3Map8Instance10SetMapSizeENS_12MapSizeTypesE")(map, hash(map_size));
    }
    if (game_speed[0])
        PROGRAM(void, GAME_CONFIGURATION "16SetGameSpeedTypeENS_14GameSpeedTypesE")(game, hash(game_speed));
    if (start_era[0]) PROGRAM(void, GAME_CONFIGURATION "11SetStartEraENS_8EraTypesE")(game, hash(start_era));
    if (turn_limit) {
        PROGRAM(void, GAME_CONFIGURATION "16SetTurnLimitTypeENS_14TurnLimitTypesE")(game, hash("TURNLIMIT_CUSTOM"));
        PROGRAM(void, GAME_CONFIGURATION "11SetMaxTurnsEi")(game, turn_limit);
    }
    if (city_states >= 0)
        set_number(PROGRAM(void *, "_ZN8GameCore3App13Configuration4Game8Instance13GetGameValuesEv")(game), hash("CITY_STATE_COUNT"), city_states);
    for (unsigned i = 0; i < 8; ++i) {
        if (!leaders[i][0][0]) continue;
        void *const player = ((void *(*)(void *, unsigned))symbol(program, "_ZN8GameCore3App13Configuration4Game8Instance22GetPlayerConfigurationEj"))(game, i);
        /* The arena fills in the first two players only. */
        if (i >= 2) PROGRAM(void, PLAYER_CONFIGURATION "11SetMajorCivEv")(player);
        ((void (*)(void *, const char *))symbol(program, "_ZN8GameCore3App13Configuration6Player8Instance23SetCivilizationTypeNameEPKc"))(player, leaders[i][0]);
        ((void (*)(void *, const char *))symbol(program, "_ZN8GameCore3App13Configuration6Player8Instance17SetLeaderTypeNameEPKc"))(player, leaders[i][1]);
        /* The setup menu also stores the choice as DOMAIN::LEADER. Some leader
         * packs load their rules only when they find it. */
        char value[128];
        snprintf(value, sizeof value, "Players:Expansion2_Players::%s", leaders[i][1]);
        const uint32_t key = hash("LEADER_VALUES");
        void *const values = *(void **)((char *)player + 0x18);
        void (*set_text)(void *, uint32_t, const char *);
        *(void **)&set_text = (*(void ***)values)[0xb8 / 8];
        set_text(values, key, value);
        if (i >= 2) {
            PROGRAM(void, PLAYER_CONFIGURATION "7SetTeamENS_9TeamTypesE")(player, i);
            PROGRAM(void, PLAYER_CONFIGURATION "17SetHandicapTypeIDENS_13HandicapTypesE")(player, hash("DIFFICULTY_PRINCE"));
            PROGRAM(void, PLAYER_CONFIGURATION "8SetAliveEb")(player, 1);
            PROGRAM(void, PLAYER_CONFIGURATION "13SetSlotStatusENS_10SlotStatusE")(player, 3); /* SS_TAKEN */
        }
    }
    return 0;
}

static uintptr_t startup;
static uint8_t startup_byte;

__attribute__((used)) static void take_over(void) {
    size_t size;
    core_file = map_file(core_path, &size);
    /* The code's file offsets equal its addresses in this build. */
    make_writable(core->l_addr + 0x1dfe000, 0x2dfb000 - 0x1dfe000);
    if (record) start_recording();
    if (plan_path[0]) plant_coverage();
    line("started\n");
    flush();
}

/* Runs take_over in place of StartupGame's first instruction, then goes back. */
__asm__(".text\nenter:\n"
        "push %rbp\nmov %rsp, %rbp\n"
        "push %rdi\npush %rsi\npush %rdx\npush %rcx\npush %r8\npush %r9\n"
        "and $-16, %rsp\n"
        "call take_over\n"
        "lea -48(%rbp), %rsp\n"
        "pop %r9\npop %r8\npop %rcx\npop %rdx\npop %rsi\npop %rdi\n"
        "pop %rbp\n"
        "jmp *startup(%rip)\n");
extern void enter(void) __attribute__((visibility("hidden")));

static void on_trap(int signal, siginfo_t *info, void *context) {
    (void)signal, (void)info;
    greg_t *registers = ((ucontext_t *)context)->uc_mcontext.gregs;
    const uintptr_t address = (uintptr_t)registers[REG_RIP] - 1;
    if (address == startup && !core_file) {
        *(uint8_t *)startup = startup_byte;
        registers[REG_RIP] = (greg_t)enter;
        return;
    }
    uint32_t low = 0, high = plan_size;
    while (low < high) {
        const uint32_t middle = (low + high) / 2;
        if (core->l_addr + plan[middle] < address) low = middle + 1; else high = middle;
    }
    if (low == plan_size || core->l_addr + plan[low] != address) raw(SYS_exit_group, 95, 0, 0);
    /* Another thread may have come through first. The byte is right either way. */
    uint32_t nothing = 0;
    __atomic_compare_exchange_n(&seen[low], &nothing, __atomic_add_fetch(&order, 1, __ATOMIC_RELAXED),
                                0, __ATOMIC_RELAXED, __ATOMIC_RELAXED);
    /* The harness leaves the pages it patches read-only. */
    raw(SYS_mprotect, (long)(address & ~4095ul), 4096, PROT_READ | PROT_WRITE | PROT_EXEC);
    __atomic_store_n((uint8_t *)address, saved[low], __ATOMIC_RELEASE);
    registers[REG_RIP] = (greg_t)address;
}

/* Writes the crash address and the stack's likely return addresses. */
static void on_crash(int signal, siginfo_t *info, void *context) {
    const greg_t *registers = ((const ucontext_t *)context)->uc_mcontext.gregs;
    line("error: signal %d at address %p\n", signal, info->si_addr);
    const uintptr_t *stack = (const uintptr_t *)registers[REG_RSP];
    for (int i = -1, found = 0; i < 600 && found < 30; ++i) {
        const uintptr_t address = i < 0 ? (uintptr_t)registers[REG_RIP] : stack[i];
        if (address - core->l_addr < 0x3b00000) line("  stock 0x%lx\n", address - core->l_addr), ++found;
        else if (i < 0) line("  0x%lx\n", address);
    }
    flush();
    raw(SYS_exit_group, 96, 0, 0);
}

static void read_config(void) {
    char path[sizeof output_path + 8];
    snprintf(path, sizeof path, "%s.config", output_path);
    static char text[1 << 15];
    const int file = open(path, O_RDONLY);
    const long size = file < 0 ? -1 : read(file, text, sizeof text - 1);
    if (size <= 0) fail("cannot read", path);
    close(file);
    for (char *row = text, *next; *row; row = next) {
        next = strchr(row, '\n');
        if (next) *next++ = 0; else next = row + strlen(row);
        if (sscanf(row, "core %4095s", core_path) == 1) continue;
        if (sscanf(row, "coverage %4095s", plan_path) == 1) continue;
        if (sscanf(row, "record %d", &record) == 1) continue;
        if (sscanf(row, "policies %255s", policies) == 1) continue;
        if (sscanf(row, "mapsize %63s", map_size) == 1) continue;
        if (sscanf(row, "citystates %d", &city_states) == 1) continue;
        if (sscanf(row, "speed %63s", game_speed) == 1) continue;
        if (sscanf(row, "era %63s", start_era) == 1) continue;
        if (sscanf(row, "turnlimit %d", &turn_limit) == 1) continue;
        if (content_count < sizeof content / sizeof *content && sscanf(row, "content %39s", content[content_count]) == 1) {
            ++content_count;
            continue;
        }
        unsigned slot;
        char civilization[64], leader[64];
        if (sscanf(row, "player %u %63s %63s", &slot, civilization, leader) == 3 && slot < 8) {
            strcpy(leaders[slot][0], civilization), strcpy(leaders[slot][1], leader);
            continue;
        }
        fail("unknown setting:", row);
    }
}

unsigned int la_version(unsigned int version) { return version < LAV_CURRENT ? version : LAV_CURRENT; }

static int ends_with(const char *text, const char *end) {
    const size_t length = strlen(text), end_length = strlen(end);
    return length >= end_length && !strcmp(text + length - end_length, end);
}

/* The last lines matter most when a run ends badly. */
__attribute__((destructor)) static void finish(void) { if (output >= 0) flush(); }

unsigned int la_objopen(struct link_map *map, Lmid_t space, uintptr_t *cookie) {
    *cookie = (uintptr_t)map;
    if (space != LM_ID_BASE) return 0;
    if (!map->l_name[0]) {
        char path[4096] = {0};
        raw(SYS_readlink, (long)"/proc/self/exe", (long)path, sizeof path - 1);
        if (!ends_with(path, "/Civ6")) return 0;
        static char environment[1 << 17];
        const int file = open("/proc/self/environ", O_RDONLY);
        size_t size = 0;
        for (long got; (got = read(file, environment + size, sizeof environment - 1 - size)) > 0;) size += (size_t)got;
        close(file);
        for (size_t i = 0; i < size; i += strlen(environment + i) + 1)
            if (!strncmp(environment + i, "C6_LUA_TRACE_OUTPUT=", 20))
                strncpy(output_path, environment + i + 20, sizeof output_path - 1);
        if (!output_path[0]) return 0;
        output = open(output_path, O_WRONLY | O_CREAT | O_EXCL, 0600);
        if (output < 0) raw(SYS_exit_group, 99, 0, 0);
        read_config();
        program = map;
    }
    if (output < 0) return 0;
    const uintptr_t enable = content_count ? find(map, "c6_linux_new_game_content_enable") : 0;
    if (enable) {
        /* mov $enable_content, %rax; jmp *%rax */
        uint8_t code[12] = {0x48, 0xb8, [10] = 0xff, 0xe0};
        const uintptr_t target = (uintptr_t)enable_content;
        memcpy(code + 2, &target, 8);
        make_writable(enable, sizeof code);
        memcpy((void *)enable, code, sizeof code);
    }
    if (ends_with(map->l_name, "/play.so")) {
        *(void **)symbol(map, "c6_trace_line") = (void *)plugin_line;
        *(const char **)symbol(map, "c6_trace_policies") = policies;
    }
    if (!core && ends_with(map->l_name, "libGameCore_XP2.so")) {
        core = map;
        /* The dynamic section's addresses are not relocated yet, so the
         * address of StartupGame is written here. */
        startup = core->l_addr + 0x2c7d2f0;
        startup_byte = *(uint8_t *)startup;
        struct sigaction action;
        memset(&action, 0, sizeof action);
        action.sa_sigaction = on_trap;
        action.sa_flags = SA_SIGINFO | SA_NODEFER | SA_ONSTACK;
        if (sigaction(SIGTRAP, &action, NULL)) fail("cannot catch breakpoints", NULL);
        action.sa_sigaction = on_crash;
        action.sa_flags = SA_SIGINFO | SA_RESETHAND | SA_ONSTACK;
        const int signals[] = {SIGSEGV, SIGABRT, SIGILL, SIGBUS, SIGFPE};
        for (unsigned i = 0; i < 5; ++i) sigaction(signals[i], &action, NULL);
        make_writable(startup, 1);
        *(uint8_t *)startup = 0xcc;
    }
    return 0;
}
