#include "CivTech/Libs/Lua/Lua_Types.parts/Table.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Lua/Lua_Types.parts/Table.auto.inl"

#ifdef _MSC_VER
#include "CivTech/Libs/Lua/Lua_Types.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"

namespace Lua {

bool Value::Valid() const {
    constexpr int noReference = -2;
    return m_pkLuaState && m_iRef != noReference;
}

bool Value::Push() const {
    if (!Valid()) return false;

    Details::LockAccess();
    if (m_pkLuaState->m_apistack.top + 1 > m_pkLuaState->m_apistack.alloc_top)
        m_pkLuaState->m_callStack.growApiStack(m_pkLuaState, 1);
    lua_rawgeti(m_pkLuaState, LUA_REGISTRYINDEX, m_iRef);
    Details::UnlockAccess();
    return true;
}

Type Value::GetType() const {
    if (!Valid()) return TYPE_NONE;

    Details::LockAccess();
    if (m_pkLuaState->m_apistack.top + 1 > m_pkLuaState->m_apistack.alloc_top)
        m_pkLuaState->m_callStack.growApiStack(m_pkLuaState, 1);
    lua_rawgeti(m_pkLuaState, LUA_REGISTRYINDEX, m_iRef);
    Type type = static_cast<Type>(lua_type(m_pkLuaState, -1));
    lua_pop(m_pkLuaState, 1);
    Details::UnlockAccess();
    return type;
}

bool Table::Push() const {
    Details::LockAccess();
    if (m_kLuaVal.Push()) {
        lua_State* state = m_kLuaVal.GetLuaState();
        if (lua_istable(state, -1)) {
            Details::UnlockAccess();
            return true;
        }
        lua_pop(state, 1);
    }
    Details::UnlockAccess();
    return false;
}

bool String::Push() const {
    Details::LockAccess();
    if (m_kLuaVal.Push()) {
        lua_State* state = m_kLuaVal.GetLuaState();
        if (lua_isstring(state, -1)) {
            Details::UnlockAccess();
            return true;
        }
        lua_pop(state, 1);
    }
    Details::UnlockAccess();
    return false;
}

} // namespace Lua
#endif
