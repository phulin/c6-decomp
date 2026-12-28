#include "GameCore/Cache/Lua/XP1/IGameDiplomacy.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "au/GameCore/Cache/Lua/XP1/IGameDiplomacy.cpp.h"

namespace GameCore::Cache::Lua::XP1 {



// Linux XP2 RVA 0x280e840
void IGameDiplomacy::PushMethods(lua_State* L, int t) {
    GameCore::Cache::Lua::IGameDiplomacy::PushMethods(L, t);
    hks_pushnamedcclosure(L, lGetAllianceBenefitsString, 0, "lGetAllianceBenefitsString", 0);
    lua_setfield(L, t, "GetAllianceBenefitsString");
}

} // namespace GameCore::Cache::Lua::XP1
