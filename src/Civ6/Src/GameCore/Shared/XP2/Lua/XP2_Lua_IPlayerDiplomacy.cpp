#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttribute.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/DiplomacyPlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.h"
#include "Reconstruction/inc/GameCore/Player/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.parts/Congress.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/XP2/Lua/XP2_Lua_IPlayerDiplomacy.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.parts/ScopedVirtualInstance.inl"
#include "au/GameCore/Lua/XP2/IPlayerDiplomacy.cpp.h"

namespace GameCore::Lua::XP2 {

// Linux XP2 RVA 0x2ceb6e0
void IPlayerDiplomacy::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_XP2_LUA("XP2_Lua_IPlayerDiplomacy.cpp"),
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

// Linux XP2 RVA 0x2ceb870
int32 IPlayerDiplomacy::lChangeFavor(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    if (instance) {
        const auto value = luaL_optinteger(L, 2, 0);
        GameCore::Player::Congress::Edit(instance->GetPlayer().GetID()).ChangeDiplomaticFavor(value, static_cast<GameCore::FavorChangeReason>(-1));
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2ceb820
int32 IPlayerDiplomacy::lGetFavor(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushinteger(L, (instance ? GameCore::Player::Congress::Get(instance->GetPlayer().GetID()).GetDiplomaticFavor() : 0));
    return 1;
}

// Linux XP2 RVA 0x2ceb8d0
int32 IPlayerDiplomacy::lGetFavorPerTurn(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushinteger(L, (instance ? GameCore::Player::Congress::Get(instance->GetPlayer().GetID()).GetDiplomaticFavorPerTurn(false).Value().AsInt() : 0));
    return 1;
}

} // namespace GameCore::Lua::XP2
