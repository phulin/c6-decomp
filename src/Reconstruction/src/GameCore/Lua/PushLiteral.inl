#pragma once

#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"

namespace GameCore::Lua {

// XP2 inlines lua_pushlstring_forceinlined and hksi_lua_pushlstring_forceinlined
// at 0x2cb91f8. The caller supplies the folded hash for each literal.
inline __attribute__((always_inline)) void PushLiteralKey(
    lua_State* L, const char* key, std::size_t length, unsigned hash) {
    const HksObject obj = hks_obj_newlstringhashed(L, key, length, hash);
    auto* top = L->m_apistack.top;
    top->t = obj.t;
    top->v = obj.v;
    L->m_apistack.top = top + 1;
}

} // namespace GameCore::Lua
