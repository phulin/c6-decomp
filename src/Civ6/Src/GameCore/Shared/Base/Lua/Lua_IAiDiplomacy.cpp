#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Reconstruction/inc/GameCore/AI/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IAiDiplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.parts/ScopedInstance.inl"
#include "au/GameCore/Lua/IAiDiplomacy.cpp.h"

namespace GameCore::Lua {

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

// Linux XP2 RVA 0x2c9f650
int32 IAiDiplomacy::lAdjustBaseDiplomacy(lua_State * L) {
    return BasicLuaMethod<GameCore::PlayerTypes, int>(L, &GameCore::AI::Diplomatic::AdjustBaseDiplomacy);
}

// Linux XP2 RVA 0x2c9f660
int32 IAiDiplomacy::lGetDiplomaticScore(lua_State * L) {
    return BasicLuaMethod<int, GameCore::PlayerTypes>(L, &GameCore::AI::Diplomatic::GetDiplomaticScore);
}

// Linux XP2 RVA 0x2c9f670
int32 IAiDiplomacy::lGetDiplomaticState(lua_State * L) {
    return BasicLuaMethod<char const*, GameCore::PlayerTypes>(L, &GameCore::AI::Diplomatic::GetDiplomaticState);
}

} // namespace GameCore::Lua
