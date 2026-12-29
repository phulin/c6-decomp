#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.parts/ScopedVirtualInstance.inl"
#include "Civ6/Src/GameCore/Shared/Lua_StaticInstance.parts/StaticInstance.inl"
#include "Civ6/Src/GameCore/Shared/Lua_StaticVirtualInstance.parts/StaticVirtualInstance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayer.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_PlayerReference.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IDealItem.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IUnit.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_ICity.h"
#include "Civ6/Src/GameCore/XP2/Common/Lua/Lua_IEnums.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerCities.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerUnits.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include <dlfcn.h>
#include <stdexcept>
#include <string_view>

namespace {
void check(bool ok, const char* reason) {
    if (!ok) throw std::runtime_error(reason);
}

// LuaJIT implements the public Lua 5.1 stack operations. Keep its ABI
// differences from XP2 confined to this test executable.
void* library = dlopen("libluajit-5.1.so.2", RTLD_NOW);

template<class Function>
Function symbol(const char* name) {
    check(library != nullptr, "LuaJIT runtime");
    auto fn = reinterpret_cast<Function>(dlsym(library, name));
    check(fn != nullptr, name);
    return fn;
}

auto luaL_newstate = symbol<lua_State* (*)()>("luaL_newstate");
auto lua_close = symbol<void (*)(lua_State*)>("lua_close");
auto lua_rawequal = symbol<int (*)(lua_State*, int, int)>("lua_rawequal");
auto lua_gc = symbol<int (*)(lua_State*, int, int)>("lua_gc");
auto lua_pushcclosure = symbol<void (*)(lua_State*, lua_CFunction, int)>("lua_pushcclosure");
auto lua_pcall = symbol<int (*)(lua_State*, int, int, int)>("lua_pcall");
auto lua_tocfunction = symbol<lua_CFunction (*)(lua_State*, int)>("lua_tocfunction");
constexpr int globals = -10002;
} // namespace

int lua_gettop(lua_State* L) {
    return symbol<decltype(&lua_gettop)>("lua_gettop")(L);
}
void lua_settop(lua_State* L, int a) {
    return symbol<decltype(&lua_settop)>("lua_settop")(L, a);
}
void lua_remove(lua_State* L, int a) {
    return symbol<decltype(&lua_remove)>("lua_remove")(L, a);
}
void lua_pushvalue(lua_State* L, int a) {
    return symbol<decltype(&lua_pushvalue)>("lua_pushvalue")(L, a);
}
void lua_pushnil(lua_State* L) {
    return symbol<decltype(&lua_pushnil)>("lua_pushnil")(L);
}
void lua_pushboolean(lua_State* L, int a) {
    return symbol<decltype(&lua_pushboolean)>("lua_pushboolean")(L, a);
}
void lua_pushnumber(lua_State* L, lua_Number a) {
    return symbol<decltype(&lua_pushnumber)>("lua_pushnumber")(L, a);
}
void lua_pushstring(lua_State* L, const char* a) {
    return symbol<decltype(&lua_pushstring)>("lua_pushstring")(L, a);
}
void lua_pushlightuserdata(lua_State* L, void* a) {
    return symbol<decltype(&lua_pushlightuserdata)>("lua_pushlightuserdata")(L, a);
}
int lua_type(lua_State* L, int a) {
    return symbol<decltype(&lua_type)>("lua_type")(L, a);
}
int lua_isnumber(lua_State* L, int a) {
    return symbol<decltype(&lua_isnumber)>("lua_isnumber")(L, a);
}
int lua_isstring(lua_State* L, int a) {
    return symbol<decltype(&lua_isstring)>("lua_isstring")(L, a);
}
void* lua_touserdata(lua_State* L, int a) {
    return symbol<decltype(&lua_touserdata)>("lua_touserdata")(L, a);
}
bool lua_toboolean(lua_State* L, int a) {
    return symbol<int (*)(lua_State*, int)>("lua_toboolean")(L, a) != 0;
}
lua_Number lua_tonumber(lua_State* L, int a) {
    return symbol<decltype(&lua_tonumber)>("lua_tonumber")(L, a);
}
void lua_createtable(lua_State* L, int a, int b) {
    return symbol<decltype(&lua_createtable)>("lua_createtable")(L, a, b);
}
void lua_getfield(lua_State* L, int a, const char* b) {
    return symbol<decltype(&lua_getfield)>("lua_getfield")(L, a, b);
}
void lua_setfield(lua_State* L, int a, const char* b) {
    return symbol<decltype(&lua_setfield)>("lua_setfield")(L, a, b);
}
void lua_rawget(lua_State* L, int a) {
    return symbol<decltype(&lua_rawget)>("lua_rawget")(L, a);
}
void lua_rawset(lua_State* L, int a) {
    return symbol<decltype(&lua_rawset)>("lua_rawset")(L, a);
}
int lua_setmetatable(lua_State* L, int a) {
    return symbol<decltype(&lua_setmetatable)>("lua_setmetatable")(L, a);
}

void lua_pushinteger(lua_State* L, lua_Integer i) {
    symbol<void (*)(lua_State*, std::ptrdiff_t)>("lua_pushinteger")(L, i);
}
lua_Integer lua_tointeger(lua_State* L, int i) {
    return static_cast<lua_Integer>(symbol<std::ptrdiff_t (*)(lua_State*, int)>("lua_tointeger")(L, i));
}
void lua_getglobal(lua_State* L, const char* name) { lua_getfield(L, globals, name); }
void lua_setglobal(lua_State* L, const char* name) { lua_setfield(L, globals, name); }
int lua_isnil(lua_State* L, int i) { return lua_type(L, i) == 0; }
void lua_pop(lua_State* L, int n) { lua_settop(L, -n - 1); }
const char* lua_tostring(lua_State* L, int i) {
    return symbol<const char* (*)(lua_State*, int, std::size_t*)>("lua_tolstring")(L, i, nullptr);
}
int luaL_error(lua_State* L, const char* message, ...) {
    return symbol<decltype(&luaL_error)>("luaL_error")(L, "%s", message);
}
int Platform::strcmp(const char* a, const char* b) { return std::strcmp(a, b); }

void hks_pushnamedcclosure(lua_State* L, lua_CFunction f, int n, const char* name, int flags) {
    check(n == 0 && flags == 0 && std::strcmp(name, "func") == 0, "named closure");
    lua_pushcclosure(L, f, n);
}

bool Lua::Details::CCallWithErrorHandling(lua_State* L, lua_CFunction f, void* data) {
    check(!data, "registration context");
    auto call = symbol<int (*)(lua_State*, lua_CFunction, void*)>("lua_cpcall");
    const bool succeeded = call(L, f, data) == 0;
    check(succeeded, "protected registration");
    return succeeded;
}

namespace {
using namespace GameCore::Lua;
using Player = GameCore::PlayerTypes;
using Fixed = FixedPointT<8>;

struct Object {
    int count = 0;
    void clear() { count = 0; }
    void change(Player player, int amount) { count = int(player) * 10 + amount; }
    int add(int value) { return count += value; }
    virtual int read() const { return count; }
    std::string name() const { return std::string(100, 'L'); }
    int mixed(Player a, int b, bool c, unsigned d, const char* e, Fixed f) const {
        return int(a) + 10*b + 100*c + 1000*d + 10000*(e[0] - '0') + 100000*(f.GetRaw() >> 8);
    }
};

struct Override : Object {
    int read() const override { return count + 1; }
};

struct Plain : ScopedInstance<Plain, Object> {
    using ScopedInstance::BasicLuaMethod;
    static const char* GetTypeName() { return "Plain"; }
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    static void PushMethods(lua_State* L, int t) {
        lua_pushinteger(L, 87);
        lua_setfield(L, t, "marker");
    }
};

struct Virtual : ScopedVirtualInstance<Virtual, Object> {
    using ScopedVirtualInstance::BasicLuaMethod;
    static inline int registrations = 0, pushes = 0;
    static const char* GetTypeName() { return "Virtual"; }
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    static void Register(lua_State*) {
        ++registrations;
        ms_pkInitializer = std::make_unique<Virtual>();
    }
    virtual void PushMethods(lua_State*, int) { ++pushes; }
};

int registeredMethod(lua_State*) { return 0; }

struct Global : StaticInstance<Global, Object> {
    using StaticInstance::BasicLuaMethod;
    using StaticInstance::pRegister;
    static inline Object object;
    static Object* GetInstance(lua_State*, int) { return &object; }
    static const char* GetInstanceName() { return "Global"; }
    static void RegisterMembers(lua_State* L) {
        RegisterMethod(L, registeredMethod, "member");
    }
};

struct GlobalVirtual : StaticVirtualInstance<GlobalVirtual, Object> {
    using StaticVirtualInstance::pRegister;
    static inline int registrations = 0, calls = 0;
    static const char* GetInstanceName() { return "GlobalVirtual"; }
    static void Register(lua_State*) {
        ++registrations;
        ms_pkInitializer = std::make_unique<GlobalVirtual>();
    }
    virtual void RegisterMembers(lua_State* L) {
        ++calls;
        RegisterMethod(L, registeredMethod, "virtualMember");
    }
};

void conversion(lua_State* L) {
    using namespace GameCore::Lua::Args;
    pushValue(L, static_cast<Player>(-1));
    pushValue(L, 0xffffffffu);
    pushValue(L, false);
    pushValue(L, "123");
    pushValue(L, std::string("a\0b", 3));
    pushValue(L, static_cast<const char*>(nullptr));
    check(int(toValue<Player>(L, 1)) == -1 && lua_tointeger(L, 2) == -1 &&
          toValue<unsigned>(L, 2) == 0xffffffffu, "signed Lua integer conversions");
    check(!toValue<bool>(L, 3) && toValue<bool>(L, 1), "Lua truth");
    check(toValue<int>(L, 4) == 123 && std::string_view(toValue<const char*>(L, 5)) == "a" &&
          lua_isnil(L, 6) && lua_gettop(L) == 6, "string and nil conversion");
    pushValue(L, GameCore::HashID(0x80000001u));
    check(lua_tointeger(L, 7) == -2147483647 &&
          toValue<GameCore::HashID>(L, 7).ID == 0x80000001u, "hash bits");
    const Fixed negative(-1.25f);
    pushValue(L, negative);
    check(lua_tonumber(L, 8) == -1.25 && toValue<Fixed>(L, 8).GetRaw() == -320, "Q8");
    lua_pushnumber(L, -0.001);
    check(toValue<Fixed>(L, 9).GetRaw() == -1, "negative Q8 floor");
    lua_pushnumber(L, std::numeric_limits<double>::infinity());
    check(toValue<Fixed>(L, 10).GetRaw() == 0, "Q8 overflow");
    lua_settop(L, 0);
}

struct Enums : IEnums { using IEnums::pRegisterEnum; };

void enumFields(lua_State* L) {
    lua_createtable(L, 0, 2);
    Enums::pRegisterEnum(L, "None", -1);
    Enums::pRegisterEnum(L, "First", 0);
    check(lua_gettop(L) == 1, "enum fields preserve table");
    lua_getfield(L, 1, "None");
    lua_getfield(L, 1, "First");
    check(lua_type(L, 2) == 3 && lua_tointeger(L, 2) == -1 &&
          lua_type(L, 3) == 3 && lua_tointeger(L, 3) == 0, "signed enum values");
    lua_settop(L, 0);
}

struct DealItem : IDealItem {
    using IDealItem::lGetType;
    using IDealItem::lSetAmount;
};
struct Unit : IUnit { using IUnit::lGetID; };
struct City : ICity { using ICity::lGetX; };

void instances(lua_State* L) {
    check(Virtual::GetStartingArgIndex() == 2 && Plain::GetStartingArgIndex() == 2, "receiver index");
    Object a, b;
    Virtual::Push(L, nullptr);
    check(lua_isnil(L, 1) && Virtual::registrations == 0, "null before registration");
    PushScopedInstanceTypeName(L, 1);
    check(lua_isnil(L, -1), "non-table type");
    lua_settop(L, 1);
    Virtual::Push(L, &a);
    Virtual::Push(L, &a);
    Virtual::Push(L, &b);
    check(lua_rawequal(L, 2, 3) && !lua_rawequal(L, 2, 4), "pointer cache");
    check(Virtual::GetInstance(L, 2, true) == &a && Virtual::GetInstance(L, -1, true) == &b &&
          !Plain::GetInstance(L, 2, false) && !Virtual::GetInstance(L, 1, false) &&
          lua_gettop(L) == 4, "type checks preserve stack");
    check(Virtual::registrations == 1 && Virtual::pushes == 1, "lazy registration");
    lua_pushinteger(L, 4);
    lua_setfield(L, 2, "__instance");
    check(!Virtual::GetInstance(L, 2, false) && lua_gettop(L) == 4, "reject non-pointer");
    lua_pushlightuserdata(L, nullptr);
    lua_setfield(L, 2, "__instance");
    check(!Virtual::GetInstance(L, 2, false) && lua_gettop(L) == 4, "reject null pointer");
    lua_settop(L, 0);
    lua_gc(L, 2, 0); // LUA_GCCOLLECT
    Virtual::Push(L, &a);
    check(Virtual::GetInstance(L, 1, true) == &a, "weak table releases corrupted wrapper");
    Plain::Push(L, &a);
    lua_getfield(L, 2, "marker");
    check(lua_tointeger(L, -1) == 87 && CheckScopedInstanceType(L, 2, "Plain") &&
          Plain::GetInstance(L, 2, true) == &a && lua_gettop(L) == 3, "inherited type and methods");
    lua_settop(L, 0);

    auto error = [&](lua_CFunction f, std::string_view message) {
        lua_pushcclosure(L, f, 0);
        lua_pushnil(L);
        lua_pushnil(L);
        check(lua_pcall(L, 2, 0, 0) != 0 && lua_gettop(L) == 1, "protected rejection");
        const std::string_view text(lua_tostring(L, -1));
        check(text.size() >= message.size() && text.substr(text.size() - message.size()) == message, "error text");
        lua_settop(L, 0);
    };
    for (auto binding : {DealItem::lGetType, DealItem::lSetAmount, Unit::lGetID, City::lGetX})
        error(binding, "Not a valid instance.  Either the instance is NULL or you used '.' instead of ':'.");
    error([](lua_State* s) { return Plain::BasicLuaMethod(s, &Object::clear); },
          "Not a valid instance.  Either the instance is NULL or you used '.' instead of ':'.");
    error([](lua_State* s) { Virtual::GetInstance(s, 2, true); return 0; }, "Instance does not exist.");
    error([](lua_State* s) { Plain::GetInstance(s, 2, true); return 0; }, "Instance does not exist.");
}

void dispatch(lua_State* L) {
    Override obj;
    Plain::Push(L, &obj);
    lua_pushinteger(L, 2);
    lua_pushinteger(L, 7);
    check(Plain::BasicLuaMethod(L, &Object::change) == 0 && obj.count == 27 &&
          lua_gettop(L) == 3, "void member");
    lua_settop(L, 1);
    check(Plain::BasicLuaMethod(L, &Object::read) == 1 && lua_tointeger(L, 2) == 28,
          "const virtual member");
    lua_settop(L, 1);
    check(Plain::BasicLuaMethod(L, &Object::name) == 1 &&
          std::string_view(lua_tostring(L, -1)) == std::string(100, 'L'), "string lifetime");
    check(Plain::BasicLuaMethod(L, &Object::clear) == 0 && obj.count == 0, "void no arguments");
    lua_settop(L, 0);
    Virtual::Push(L, &obj);
    lua_pushinteger(L, 1);
    lua_pushinteger(L, 2);
    lua_pushboolean(L, 1);
    lua_pushinteger(L, 4);
    lua_pushstring(L, "5");
    lua_pushnumber(L, 6.25);
    check(Virtual::BasicLuaMethod(L, &Object::mixed) == 1 && lua_gettop(L) == 8 &&
          lua_tointeger(L, -1) == 654121, "six ordered arguments");
    lua_settop(L, 0);
    lua_pushinteger(L, 13);
    check(Global::BasicLuaMethod(L, &Object::add) == 1 && Global::object.count == 13 &&
          lua_tointeger(L, 2) == 13, "global arguments begin at one");
    lua_settop(L, 0);
}

struct Cities : IPlayerCities { using IPlayerCities::lMembers; };
struct Units : IPlayerUnits { using IPlayerUnits::lMembers; };

void playerBindings(lua_State* L) {
    const auto& observer = IPlayer::GetPlayerReference(Player::OBSERVER_ID);
    check(observer.m_id == Player::OBSERVER_ID &&
          &observer == &IPlayer::GetPlayerReference(Player::OBSERVER_ID),
          "stable observer reference without a player manager");

    lua_pushinteger(L, 12);
    lua_pushstring(L, "7");
    lua_pushnil(L);
    check(int(IPlayer::GetPlayerID(L, 1)) == 12 && int(IPlayer::GetPlayerID(L, 2)) == 7 &&
          int(IPlayer::GetPlayerID(L, -1)) == -1 && lua_gettop(L) == 3, "player id conversion");
    lua_settop(L, 0);

    for (auto members : {Cities::lMembers, Units::lMembers}) {
        lua_pushcclosure(L, registeredMethod, 0);
        lua_pushcclosure(L, members, 1);
        lua_createtable(L, 0, 0);
        lua_pushvalue(L, 1);
        lua_pushvalue(L, 2);
        check(lua_pcall(L, 1, 3, 0) == 0 && lua_gettop(L) == 5 &&
              lua_tocfunction(L, 3) == registeredMethod && lua_rawequal(L, 2, 4) &&
              lua_type(L, 5) == 3 && lua_tointeger(L, 5) == 0, "members iterator triple");
        lua_settop(L, 0);
    }
}

void registration(lua_State* L) {
    check(Global::GetStartingArgIndex() == 1, "global index");
    check(Global::pRegister(L) == 0 && Global::pRegister(L) == 0 && lua_rawequal(L, 1, 2),
          "global table reused");
    Global::Register(L);
    check(lua_gettop(L) == 2, "protected global stack");
    lua_getfield(L, 1, "member");
    check(lua_tocfunction(L, -1) == registeredMethod, "registered field");
    lua_settop(L, 0);
    check(GlobalVirtual::GetStartingArgIndex() == 1 && GlobalVirtual::pRegister(L) == 0 &&
          GlobalVirtual::pRegister(L) == 0 && lua_rawequal(L, 1, 2) &&
          GlobalVirtual::registrations == 1 && GlobalVirtual::calls == 2, "virtual registration");
    GlobalVirtual::RegisterMethods(L);
    check(lua_gettop(L) == 2 && GlobalVirtual::registrations == 1 &&
          GlobalVirtual::calls == 3, "protected virtual registration");
    lua_getfield(L, 1, "virtualMember");
    check(lua_tocfunction(L, -1) == registeredMethod, "registered virtual field");
    lua_settop(L, 0);
}
} // namespace

int main() {
    std::unique_ptr<lua_State, decltype(lua_close)> state(luaL_newstate(), lua_close);
    check(bool(state), "Lua state");
    enumFields(state.get());
    conversion(state.get());
    instances(state.get());
    dispatch(state.get());
    registration(state.get());
    playerBindings(state.get());
    std::unique_ptr<lua_State, decltype(lua_close)> second(luaL_newstate(), lua_close);
    check(bool(second), "second state");
    Object object;
    Virtual::Push(second.get(), &object);
    GlobalVirtual::RegisterMethods(second.get());
    check(Virtual::registrations == 1 && Virtual::pushes == 2 &&
          GlobalVirtual::registrations == 1 && GlobalVirtual::calls == 4, "shared initializers");
}
