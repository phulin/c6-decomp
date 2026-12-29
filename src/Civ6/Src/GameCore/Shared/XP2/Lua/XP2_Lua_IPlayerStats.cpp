#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Shared/XP2/Lua/XP2_Lua_IPlayerStats.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.parts/ScopedVirtualInstance.inl"
#include "au/GameCore/Lua/XP2/IPlayerStats.cpp.h"

namespace GameCore::Lua::XP2 {

// Linux XP2 RVA 0x2cebb10
void IPlayerStats::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_XP2_LUA("XP2_Lua_IPlayerStats.cpp"),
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
