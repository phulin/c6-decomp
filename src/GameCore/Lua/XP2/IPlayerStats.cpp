#include "GameCore/Player/Stats.hpp"
#include "GameCore/Lua/XP2/IPlayerStats.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "au/GameCore/Lua/XP2/IPlayerStats.cpp.h"

namespace GameCore::Lua::XP2 {

// Linux XP2 RVA 0x2cebb10
void IPlayerStats::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP2/Lua/XP2_Lua_IPlayerStats.cpp",
            26, 51, 0) IPlayerStats());
    }
}

// Linux XP2 RVA 0x2cebb80
void IPlayerStats::PushMethods(lua_State* L, int t) {
    GameCore::Lua::IPlayerStats::PushMethods(L, t);
    hks_pushnamedcclosure(L, lChangeScienceVictoryPoints, 0, "lChangeScienceVictoryPoints", 0);
    lua_setfield(L, t, "ChangeScienceVictoryPoints");
}

} // namespace GameCore::Lua::XP2

namespace GameCore::Lua::XP2 {

// Linux XP2 RVA 0x2cebbe0
int32 IPlayerStats::lChangeScienceVictoryPoints(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Player::Stats::ChangeScienceVictoryPoints);
}

} // namespace GameCore::Lua::XP2
