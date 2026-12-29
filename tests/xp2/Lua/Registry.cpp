#include "CivTech/Libs/Lua/Lua_Types.parts/Table.inl"
#include "CivTech/Libs/Lua/Lua_Types.h"
#include <cassert>

// Supply the host calls used by the registry wrappers. The test uses the
// constructor argument as the reference so each lookup can be checked.
namespace {
int locks, reads, growth;
HksObjectType type;
}

namespace Lua {
Value::Value(lua_State* state, int ref) : m_pkLuaState(state), m_iRef(ref) {}
Value::~Value() = default;
String::String(lua_State* state, int ref) : m_kLuaVal(state, ref) {}
String::~String() = default;

namespace Details {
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
    assert(locks && table == &state->m_global->m_registry && ref == 42);
    assert(dest == state->m_apistack.top && dest < state->m_apistack.alloc_top);
    ++reads;
    dest->t = type;
}

int main() {
    hks::HksGlobal global{};
    HksObject stack[2]{};
    lua_State state{};
    state.m_global = &global;
    state.m_apistack = {stack, stack, stack, stack};

    Lua::Value missing(&state, -2);
    assert(!missing.Push() && missing.GetType() == Lua::TYPE_NONE);
    assert(!Lua::Table(nullptr, 42).Push());
    assert(!Lua::String(&state, -2).Push());
    assert(!reads && !growth && !locks && state.m_apistack.top == stack);

    Lua::Value value(&state, 42);
    type = TCFUNCTION;
    assert(value.GetType() == Lua::TYPE_FUNCTION);
    assert(reads == 1 && growth == 1 && !locks && state.m_apistack.top == stack);

    Lua::Table table(&state, 42);
    Lua::String string(&state, 42);
    type = TTABLE;
    assert(!string.Push() && !locks && state.m_apistack.top == stack);
    assert(table.Push() && !locks && state.m_apistack.top == stack + 1);
    assert(stack[0].t == TTABLE && growth == 1);

    type = TNUMBER;
    assert(!table.Push() && !locks && state.m_apistack.top == stack + 1);
    assert(string.Push() && !locks && state.m_apistack.top == stack + 2);
    assert(stack[0].t == TTABLE && stack[1].t == TNUMBER && reads == 5 && growth == 2);
}
