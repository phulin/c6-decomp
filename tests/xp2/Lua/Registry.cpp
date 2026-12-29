#include "CivTech/Libs/Lua/Lua_Types.h"
#include <cassert>
#include <cstdlib>

// The host registry consumes the copy pushed by Lua::Value and returns a reference.
namespace {
int locks, reads, growth, references;
HksObjectType type;
}

int luaL_ref(lua_State* state, int table) {
    assert(locks && table == LUA_REGISTRYINDEX);
    assert(state->m_apistack.top == state->m_apistack.base + 2);
    --state->m_apistack.top;
    return 42 + references++;
}

void luaL_unref(lua_State*, int table, int ref) {
    assert(locks && table == LUA_REGISTRYINDEX && ref >= 42 && ref < 45);
    --references;
}

namespace Lua {
// Other Lua_Types.cpp entry points need these symbols at link time.
// Registry access should never copy a string or iterator, or call a script.
String::String(const String&) { std::abort(); }
Table::iterator::iterator(const iterator&) { std::abort(); }

namespace Details {
void Error(const char*, ...) { std::abort(); }
bool CallWithErrorHandling(lua_State*, unsigned, unsigned) { std::abort(); }
void LockAccess() { ++locks; }
void UnlockAccess() { assert(locks > 0); --locks; }
}
}

HksCompilerSettings::HksCompilerSettings() = default;
hks::ChunkList::ChunkList() = default;

void hks::CallStack::growApiStack(lua_State* state, int extra) {
    assert(locks && extra == 1 && state->m_apistack.top == state->m_apistack.alloc_top);
    ++growth;
    ++state->m_apistack.alloc_top;
}

void hks_obj_rawgeti(lua_State* state, const HksObject* table, int ref, HksObject* dest) {
    static constexpr int expected[] = {42, 44, 43, 43, 44};
    assert(locks && table == &state->m_global->m_registry);
    assert(reads < 5 && ref == expected[reads]);
    assert(dest == state->m_apistack.top && dest < state->m_apistack.alloc_top);
    ++reads;
    dest->t = type;
}

void checkRegistry() {
    hks::HksGlobal global{};
    HksObject stack[2]{};
    lua_State state{};
    state.m_global = &global;
    state.m_apistack = {stack, stack, stack, stack};

    Lua::Value missing;
    assert(!missing.Push() && missing.GetType() == Lua::TYPE_NONE);
    assert(!Lua::Table().Push());
    assert(!Lua::String().Push());
    assert(!reads && !growth && !locks && state.m_apistack.top == stack);

    state.m_apistack = {stack + 1, stack, stack + 2, stack};
    Lua::Value value(&state, 1);
    Lua::Table table(&state, 1);
    Lua::String string;
    string.Set(&state, 1);
    assert(references == 3 && !locks && state.m_apistack.top == stack + 1);
    state.m_apistack = {stack, stack, stack, stack};
    type = TCFUNCTION;
    assert(value.GetType() == Lua::TYPE_FUNCTION);
    assert(reads == 1 && growth == 1 && !locks && state.m_apistack.top == stack);

    type = TTABLE;
    assert(!string.Push() && !locks && state.m_apistack.top == stack);
    assert(table.Push() && !locks && state.m_apistack.top == stack + 1);
    assert(stack[0].t == TTABLE && growth == 1);

    type = TNUMBER;
    assert(!table.Push() && !locks && state.m_apistack.top == stack + 1);
    assert(string.Push() && !locks && state.m_apistack.top == stack + 2);
    assert(stack[0].t == TTABLE && stack[1].t == TNUMBER && reads == 5 && growth == 2);
}

int main() {
    checkRegistry();
    assert(!references && !locks);
}
