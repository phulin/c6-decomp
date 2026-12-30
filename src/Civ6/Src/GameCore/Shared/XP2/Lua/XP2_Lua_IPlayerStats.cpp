#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Shared/XP2/Lua/XP2_Lua_IPlayerStats.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "CivTech/SDKSources/HavokScript/source/lua.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"

namespace GameCore::Lua::XP2 {

// Linux XP2 RVA 0x2cebb10
void IPlayerStats::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_GAME_FILE(R"(Shared\XP2\Lua\XP2_Lua_IPlayerStats.cpp)", "Shared/XP2/Lua/XP2_Lua_IPlayerStats.cpp"),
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
