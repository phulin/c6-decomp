#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Cache/Player/Diplomacy.hpp"
#include "GameCore/Cache/Lua/XP2/IPlayerDiplomacy.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"

namespace GameCore::Cache::Lua::XP2 {

// Linux XP2 RVA 0x2813890
void IPlayerDiplomacy::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Lua_IPlayerDiplomacy.cpp",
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

// Linux XP2 RVA 0x28139e0
int32 IPlayerDiplomacy::lCalcFavorPerTurnFromAlliances(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Diplomacy::CalcFavorPerTurnFromAlliances);
}

} // namespace GameCore::Cache::Lua::XP2

namespace GameCore::Cache::Lua::XP2 {

} // namespace GameCore::Cache::Lua::XP2

namespace GameCore::Cache::Lua::XP2 {

// Linux XP2 RVA 0x2813970
int32 IPlayerDiplomacy::lGetGrievancesAgainst(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushinteger(L, instance->GetGrievancesWithPlayer(static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 2))));
    return 1;
}

} // namespace GameCore::Cache::Lua::XP2
