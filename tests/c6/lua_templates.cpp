#include "GameCore/Lua/ScopedVirtualInstance.hpp"
#include "GameCore/Lua/StaticInstance.hpp"
#include "GameCore/Lua/StaticVirtualInstance.hpp"

#include <stdexcept>
#include <string_view>

extern "C" {
lua_State* luaL_newstate();
void lua_close(lua_State*);
int lua_rawequal(lua_State*, int, int);
int lua_gc(lua_State*, int, int);
void lua_pushcclosure(lua_State*, lua_CFunction, int);
int lua_pcall(lua_State*, int, int, int);
}

namespace {
using namespace GameCore::Lua;

void check(bool ok, const char* reason) {
    if (!ok) throw std::runtime_error(reason);
}

using Player = GameCore::PlayerTypes;
using Fixed = c6::FixedPointT<8>;

struct Object {
    int count = 0;
    void clear() { count = 0; }
    void change(Player player, int amount) { count = int(player) * 10 + amount; }
    int add(int value) { return count += value; }
    virtual int read() const { return count; }
    std::string name() const { return std::string(100, 'L'); }
    int mixed(Player a, int b, bool c, unsigned d, const char* e, Fixed f) const {
        return int(a) + 10*b + 100*c + 1000*d + 10000*(e[0] - '0') + 100000*f.AsInt();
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

struct Global : StaticInstance<Global, Object> {
    using StaticInstance::BasicLuaMethod;
    using StaticInstance::pRegister;
    static inline Object object;
    static Object* GetInstance(lua_State*, int) { return &object; }
    static const char* GetInstanceName() { return "Global"; }
    static void RegisterMembers(lua_State* L) {
        lua_pushboolean(L, true);
        lua_setfield(L, -2, "member");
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
    virtual void RegisterMembers(lua_State*) { ++calls; }
};

void conversion(lua_State* L) {
    using namespace GameCore::Lua::Args;
    pushValue(L, static_cast<Player>(-1));
    pushValue(L, 0xffffffffu);
    pushValue(L, GameCore::HashID(0x80000001u));
    pushValue(L, Fixed{-320});
    pushValue(L, false);
    pushValue(L, "123");
    pushValue(L, std::string("a\0b", 3));
    pushValue(L, static_cast<const char*>(nullptr));
    check(int(toValue<Player>(L, 1)) == -1 && lua_tointeger(L, 2) == -1 &&
          toValue<unsigned>(L, 2) == 0xffffffffu, "signed Lua integer conversions");
    check(toValue<GameCore::HashID>(L, 3).ID == 0x80000001u, "hash bits");
    check(lua_tonumber(L, 4) == -1.25 && toValue<Fixed>(L, 4).raw == -320, "Q8");
    check(!toValue<bool>(L, 5) && toValue<bool>(L, 1), "Lua truth");
    check(toValue<int>(L, 6) == 123 && std::string_view(toValue<const char*>(L, 7)) == "a" &&
          lua_type(L, 8) == detail::nil && lua_gettop(L) == 8, "string and nil conversion");
    lua_settop(L, 0);
}

void instances(lua_State* L) {
    check(Virtual::GetStartingArgIndex() == 2 && Plain::GetStartingArgIndex() == 2, "receiver index");
    Object a, b;
    Virtual::Push(L, nullptr);
    check(lua_type(L, 1) == detail::nil && Virtual::registrations == 0, "null before registration");
    PushScopedInstanceTypeName(L, 1);
    check(lua_type(L, -1) == detail::nil, "non-table type");
    lua_settop(L, 1);
    Virtual::Push(L, &a);
    Virtual::Push(L, &a);
    Virtual::Push(L, &b);
    check(lua_rawequal(L, 2, 3) && !lua_rawequal(L, 2, 4), "pointer cache");
    check(Virtual::GetInstance(L, 2) == &a && Virtual::GetInstance(L, -1) == &b &&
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
    check(Virtual::GetInstance(L, 1) == &a, "weak table releases corrupted wrapper");
    Plain::Push(L, &a);
    lua_getfield(L, 2, "marker");
    check(lua_tointeger(L, -1) == 87 && CheckScopedInstanceType(L, 2, "Plain") &&
          Plain::GetInstance(L, 2) == &a && lua_gettop(L) == 3, "inherited type and methods");
    lua_settop(L, 0);

    auto error = [&](lua_CFunction f, std::string_view message) {
        lua_pushcclosure(L, f, 0);
        lua_pushnil(L);
        lua_pushnil(L);
        check(lua_pcall(L, 2, 0, 0) != 0 && lua_gettop(L) == 1, "protected rejection");
        check(std::string_view(lua_tolstring(L, -1, nullptr)).ends_with(message), "error text");
        lua_settop(L, 0);
    };
    error([](lua_State* s) { return Plain::BasicLuaMethod(s, &Object::clear); },
          "Not a valid instance.  Either the instance is NULL or you used '.' instead of ':'.");
    error([](lua_State* s) { Virtual::GetInstance(s, 2); return 0; }, "Instance does not exist.");
    error([](lua_State* s) { Plain::GetInstance(s, 2); return 0; }, "Instance does not exist.");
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
          std::string_view(lua_tolstring(L, -1, nullptr)) == std::string(100, 'L'), "string lifetime");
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

void registration(lua_State* L) {
    check(Global::GetStartingArgIndex() == 1, "global index");
    check(Global::pRegister(L) == 0 && Global::pRegister(L) == 0 && lua_rawequal(L, 1, 2),
          "global table reused");
    lua_getfield(L, 1, "member");
    check(lua_toboolean(L, -1), "registered field");
    lua_settop(L, 0);
    check(GlobalVirtual::GetStartingArgIndex() == 1 && GlobalVirtual::pRegister(L) == 0 &&
          GlobalVirtual::pRegister(L) == 0 && lua_rawequal(L, 1, 2) &&
          GlobalVirtual::registrations == 1 && GlobalVirtual::calls == 2, "virtual registration");
    lua_settop(L, 0);
}
} // namespace

int main() {
    std::unique_ptr<lua_State, decltype(&lua_close)> state(luaL_newstate(), lua_close);
    check(bool(state), "Lua state");
    conversion(state.get());
    instances(state.get());
    dispatch(state.get());
    registration(state.get());
}
