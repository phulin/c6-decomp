#include "GameCore/Lua/IEnums.hpp"
#include "GameCore/Cache/Lua/IGame.hpp"
#include "GameCore/Scripting/Manager.hpp"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <typeinfo>
#include <vector>

extern "C" {
lua_State* luaL_newstate();
void lua_close(lua_State*);
lua_CFunction lua_tocfunction(lua_State*, int);
const char* lua_getupvalue(lua_State*, int, int);
int lua_rawequal(lua_State*, int, int);
}

namespace {
using GameCore::Lua::detail::globals;
using CacheGame = GameCore::Cache::Lua::IGame;
bool gameCore;
struct Field {
    const char* key;
    lua_CFunction target;
    lua_CFunction upvalue;
};
std::vector<Field> fields;
std::size_t writes;

void check(bool condition, const char* description) {
    if (!condition) {
        std::fprintf(stderr, "Lua registration mismatch at field %zu (%s)\n", writes, description);
        std::abort();
    }
}

void expect(const char* key, lua_CFunction target, lua_CFunction upvalue = nullptr) {
    fields.push_back({key, target, upvalue});
}

void checkClosure(lua_State* L, const Field& entry) {
    check(lua_tocfunction(L, -1) == entry.target, entry.key);
    if (entry.upvalue) {
        check(lua_getupvalue(L, -1, 1) && lua_tocfunction(L, -1) == entry.upvalue, entry.key);
        lua_settop(L, -2);
    }
    check(!lua_getupvalue(L, -1, entry.upvalue ? 2 : 1), entry.key);
}

// Keep the table empty so repeated writes also invoke __newindex.
int recordWrite(lua_State* L) {
    check(writes < fields.size(), "unexpected field");
    const auto& entry = fields[writes++];
    check(lua_gettop(L) == 3 && std::strcmp(lua_tolstring(L, 2, nullptr), entry.key) == 0, entry.key);
    checkClosure(L, entry);
    return 0;
}

template<class Probe>
void prepare(lua_State* L) {
    lua_settop(L, 0);
    fields.clear();
    writes = 0;
    Probe::expected();
    lua_pushinteger(L, 47);
    lua_createtable(L, 0, 0);
    lua_createtable(L, 0, 1);
    lua_pushcclosure(L, recordWrite, 0);
    lua_setfield(L, -2, "__newindex");
    lua_setmetatable(L, -2);
}

void verify(lua_State* L) {
    check(writes == fields.size(), "missing writes");
    check(lua_gettop(L) == 2 && lua_tointeger(L, 1) == 47, "stack");
    writes = 0;
}

template<class Root>
struct Access : Root {
    static auto& initializer() { return Root::ms_pkInitializer; }
};

template<class Probe, class Owner, class Root, bool HasRegister = false>
void checkScoped(lua_State* L) {
    prepare<Probe>(L);
    lua_pushboolean(L, 1); // t need not refer to the top
    Owner{}.PushMethods(L, 2);
    check(lua_gettop(L) == 3 && lua_toboolean(L, 3), "scoped index");
    lua_settop(L, 2);
    verify(L);
    if constexpr (HasRegister) {
        auto& instance = Access<Root>::initializer();
        instance.reset();
        Owner::Register(L);
        check(instance && typeid(*instance) == typeid(Owner), "virtual initializer");
        auto first = instance;
        Owner::Register(L);
        Root::Register(L);
        check(first == instance, "first registration wins");
        instance->PushMethods(L, 2);
        verify(L);
        instance.reset();
    }
}

template<class Probe, class Owner, class Root>
void checkMembers(lua_State* L) {
    prepare<Probe>(L);
    Owner{}.RegisterMembers(L);
    verify(L);
    lua_pushvalue(L, 2);
    lua_setfield(L, globals, Root::GetInstanceName());
    if constexpr (std::is_polymorphic_v<Owner>) Access<Root>::initializer().reset();
    for (int pass = 0; pass < 2; ++pass) {
        Owner::Register(L);
        verify(L);
        lua_getfield(L, globals, Root::GetInstanceName());
        check(lua_rawequal(L, 2, -1), "reuse global");
        lua_settop(L, 2);
    }
    if constexpr (std::is_polymorphic_v<Owner>) Access<Root>::initializer().reset();
    lua_pushnil(L);
    lua_setfield(L, globals, Root::GetInstanceName());
}

template<class Probe>
void checkGlobal(lua_State* L, const char* name) {
    lua_settop(L, 0);
    fields.clear();
    Probe::expected();
    const bool reuse = !std::strcmp(name, "Fractal") || !std::strcmp(name, "ReportingEvents");
    for (int pass = 0; pass < 2; ++pass) {
        Probe::Register(L);
        check(lua_gettop(L) == pass, "protected stack");
        lua_getfield(L, globals, name);
        if (pass) check(bool(lua_rawequal(L, 1, 2)) == reuse, name);
        for (const auto& field : fields) {
            lua_getfield(L, -1, field.key);
            checkClosure(L, field);
            lua_settop(L, -2);
        }
    }
}

struct EnumProbe : GameCore::Lua::IEnums {
    static void checkTables(lua_State* L) {
        lua_settop(L, 0);
        lua_pushinteger(L, 47);
        EnumStart(L, "Probe");
        pRegisterEnum(L, "First", -42);
        EnumEnd(L);
        check(lua_gettop(L) == 1 && lua_tointeger(L, 1) == 47, "enum frame");
        lua_getfield(L, globals, "Probe");
        EnumStart(L, "Probe");
        check(lua_rawequal(L, -1, -2), "enum table reused");
        lua_getfield(L, -1, "First");
        check(lua_tointeger(L, -1) == -42, "signed enum");
        lua_settop(L, 1);

        lua_pushboolean(L, 0);
        lua_setfield(L, globals, "GameDefines");
        try {
            Register(L);
            check(false, "non-table global replaced");
        } catch (const std::runtime_error&) {
            check(lua_gettop(L) == 1 && lua_tointeger(L, 1) == 47, "protected enum error");
        }
    }
};

struct CacheClock : CacheGame::CacheRandom {
    unsigned calls = 0;
    uint32_t GetTime(bool first, bool second) override {
        check(!first && second && !(calls % 2), "clock arguments");
        return 0xfedcba98 + ++calls;
    }
    void Seed(uint32_t value) override {
        check(calls % 2 && value == 0xfedcba98 + calls, "cache seed");
        ++calls;
    }
};
} // namespace

#include "Registration.inc"

int main() {
    auto* L = luaL_newstate();
    check(L, "state");
    CacheClock clock;
    CacheGame::cacheRandom = &clock;
    for (bool core : {false, true}) {
        gameCore = core;
        lua_settop(L, 0);
        if (core) lua_pushboolean(L, 0); // even false is non-nil
        else lua_pushnil(L);
        lua_setfield(L, globals, "GameCoreState");
        check(GameCore::Scripting::Manager::IsGameCoreState(L) == core && lua_gettop(L) == 0, "state query");
        registrations(L);
    }
    check(clock.calls == 36, "three cache tables, direct and twice protected, both states");
    CacheGame::cacheRandom = nullptr;
    lua_settop(L, 0);
    try {
        CacheGame::Register(L);
        check(false, "missing cache random source accepted");
    } catch (const std::runtime_error& e) {
        check(std::strstr(e.what(), "random source") && lua_gettop(L) == 0, "protected failure");
    }
    EnumProbe::checkTables(L);
    lua_close(L);
}
