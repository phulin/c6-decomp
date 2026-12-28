#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Lua/XP2/IPlayerDiplomacy.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "au/GameCore/Lua/XP2/IPlayerDiplomacy.cpp.h"

namespace GameCore::Lua::XP2 {

// Linux XP2 RVA 0x2ceb6e0
void IPlayerDiplomacy::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP2/Lua/XP2_Lua_IPlayerDiplomacy.cpp",
            23, 51, 0) IPlayerDiplomacy());
    }
}

// Linux XP2 RVA 0x2ceb750
void IPlayerDiplomacy::PushMethods(lua_State* L, int t) {
    GameCore::Lua::IPlayerDiplomacy::PushMethods(L, t);
    hks_pushnamedcclosure(L, lGetFavor, 0, "lGetFavor", 0);
    lua_setfield(L, t, "GetFavor");
    hks_pushnamedcclosure(L, lChangeFavor, 0, "lChangeFavor", 0);
    lua_setfield(L, t, "ChangeFavor");
    hks_pushnamedcclosure(L, lGetFavorPerTurn, 0, "lGetFavorPerTurn", 0);
    lua_setfield(L, t, "GetFavorPerTurn");
    hks_pushnamedcclosure(L, lCalcFavorPerTurnFromAlliances, 0, "lCalcFavorPerTurnFromAlliances", 0);
    lua_setfield(L, t, "CalcFavorPerTurnFromAlliances");
}

} // namespace GameCore::Lua::XP2

namespace GameCore::Lua::XP2 {

// Linux XP2 RVA 0x2ceb990
int32 IPlayerDiplomacy::lCalcFavorPerTurnFromAlliances(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Player::Diplomacy::CalcFavorPerTurnFromAlliances);
}

} // namespace GameCore::Lua::XP2
