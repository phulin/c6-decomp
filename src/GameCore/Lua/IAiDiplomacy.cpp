#include "GameCore/Lua/IAiDiplomacy.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"
#include "au/GameCore/Lua/IAiDiplomacy.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2c9f640
void IAiDiplomacy::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2c9f9a0
const char * IAiDiplomacy::GetTypeName() { return "AiDiplomacy"; }

// Linux XP2 RVA 0x2c9f3e0
void IAiDiplomacy::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lAdjustBaseDiplomacy, 0, "lAdjustBaseDiplomacy", 0);
    lua_setfield(L, t, "AdjustBaseDiplomacy");
    hks_pushnamedcclosure(L, lGetDiplomaticScore, 0, "lGetDiplomaticScore", 0);
    lua_setfield(L, t, "GetDiplomaticScore");
    hks_pushnamedcclosure(L, lGetDiplomaticState, 0, "lGetDiplomaticState", 0);
    lua_setfield(L, t, "GetDiplomaticState");
    hks_pushnamedcclosure(L, lGetDiplomaticModifiers, 0, "lGetDiplomaticModifiers", 0);
    lua_setfield(L, t, "GetDiplomaticModifiers");
    hks_pushnamedcclosure(L, lGetTradeWithHuman, 0, "lGetTradeWithHuman", 0);
    lua_setfield(L, t, "GetTradeWithHuman");
    hks_pushnamedcclosure(L, lSetTradeWithHuman, 0, "lSetTradeWithHuman", 0);
    lua_setfield(L, t, "SetTradeWithHuman");
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2c9f680
int32 IAiDiplomacy::lGetTradeWithHuman(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::AI::Diplomatic::GetTradeWithHuman);
}

// Linux XP2 RVA 0x2c9f690
int32 IAiDiplomacy::lSetTradeWithHuman(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::AI::Diplomatic::SetTradeWithHuman);
}

} // namespace GameCore::Lua
