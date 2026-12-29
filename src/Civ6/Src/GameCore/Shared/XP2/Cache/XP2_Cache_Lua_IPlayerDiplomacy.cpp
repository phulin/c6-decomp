#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Lua_IPlayerDiplomacy.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerDiplomacy.inl"
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Lua_IPlayerDiplomacy.inl"

namespace GameCore::Cache::Lua::XP2 {

// Linux XP2 RVA 0x2813890
void IPlayerDiplomacy::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_XP2_CACHE("XP2_Cache_Lua_IPlayerDiplomacy.cpp"),
            19, 51, 0) IPlayerDiplomacy());
    }
}

// Linux XP2 RVA 0x2813900
void IPlayerDiplomacy::PushMethods(lua_State* L, int t) {
    GameCore::Cache::Lua::XP1::IPlayerDiplomacy::PushMethods(L, t);
    hks_pushnamedcclosure(L, lCalcFavorPerTurnFromAlliances, 0, "lCalcFavorPerTurnFromAlliances", 0);
    lua_setfield(L, t, "CalcFavorPerTurnFromAlliances");
    hks_pushnamedcclosure(L, lGetGrievancesAgainst, 0, "lGetGrievancesAgainst", 0);
    lua_setfield(L, t, "GetGrievancesAgainst");
}

} // namespace GameCore::Cache::Lua::XP2

namespace GameCore::Cache::Lua::XP2 {

// Linux XP2 RVA 0x2813970
int32 IPlayerDiplomacy::lGetGrievancesAgainst(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushinteger(L, instance->GetGrievancesWithPlayer(static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 2))));
    return 1;
}

} // namespace GameCore::Cache::Lua::XP2
