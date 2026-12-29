#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Reconstruction/inc/GameCore/Player/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayer.h"
#include "Reconstruction/inc/GameCore/Cache/Lua/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerVisibility.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_PlayerReference.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerVisibility.parts/IPlayerVisibility.auto.inl"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27aa0e0
void IPlayerVisibility::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lIsRevealed, 0, "lIsRevealed", 0);
    lua_setfield(L, t, "IsRevealed");
    hks_pushnamedcclosure(L, lIsVisible, 0, "lIsVisible", 0);
    lua_setfield(L, t, "IsVisible");
    hks_pushnamedcclosure(L, lIsUnitVisible, 0, "lIsUnitVisible", 0);
    lua_setfield(L, t, "IsUnitVisible");
    hks_pushnamedcclosure(L, lGetState, 0, "lGetState", 0);
    lua_setfield(L, t, "GetState");
    hks_pushnamedcclosure(L, lGetLayerValue, 0, "lGetLayerValue", 0);
    lua_setfield(L, t, "GetLayerValue");
}

// Linux XP2 RVA 0x27aa020
int IPlayerVisibility::pRegister(lua_State * L) {
    if (GameCore::Player::Manager::GetInstance().GetPlayerToID()) {
        lua_getglobal(L, "PlayersVisibility");
        if (lua_isnil(L, -1) != 0) {
            lua_pop(L, 1);
            lua_createtable(L, 0, 0);
            lua_pushvalue(L, -1);
            lua_setglobal(L, "PlayersVisibility");
        }
        int i2 = 0;
        do {
            Push(L, &GameCore::Cache::Lua::IPlayer::GetPlayerReference(static_cast<GameCore::PlayerTypes>(i2)));
            lua_rawseti(L, -2, i2);
            ++i2;
        } while (i2 != 64);
    }
    return 0;
}

} // namespace GameCore::Cache::Lua

#ifdef _MSC_VER
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IUnit.h"
#include "Reconstruction/inc/GameCore/Cache/Lua/Utility/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerVisibility.parts/IPlayerVisibility.auto.inl"

namespace GameCore::Cache::Lua {

void IPlayerVisibility::Register(lua_State* L) {
    if (!ms_pkInitializer)
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(), "Cache_Lua_IPlayerVisibility.cpp", 28, 51, 0) IPlayerVisibility());
    ::Lua::Details::CCallWithErrorHandling(L, pRegister, nullptr);
}

// Linux XP2 RVA 0x27aa480
static const Map::Player::Visibility::Instance* GetVisibilityInstance(PlayerTypes player) {
    if (!GameCore::Map::Player::Visibility::Manager::GetInstance().IsValid(player) && player != PlayerTypes::OBSERVER_ID)
        return nullptr;
    return &Map::Player::Visibility::Manager::GetInstance().GetVisibility(player);
}

int32 IPlayerVisibility::lIsRevealed(lua_State* L) {
    const auto visibility = GetVisibilityInstance(GetInstance(L, 1, true)->m_id);
    if (!visibility) return 0;
    PlotCoord plot;
    if (!Utility::GetPlotLocation(L, &plot, 2, 0, nullptr)) return 0;
    lua_pushboolean(L, plot.IsValid() && visibility->IsRevealed(plot));
    return 1;
}

int32 IPlayerVisibility::lIsVisible(lua_State* L) {
    const auto visibility = GetVisibilityInstance(GetInstance(L, 1, true)->m_id);
    if (!visibility) return 0;
    PlotCoord plot;
    if (!Utility::GetPlotLocation(L, &plot, 2, 0, nullptr)) return 0;
    lua_pushboolean(L, plot.IsValid() && visibility->IsVisible(plot));
    return 1;
}

int32 IPlayerVisibility::lIsUnitVisible(lua_State* L) {
    const auto visibility = GetVisibilityInstance(GetInstance(L, 1, true)->m_id);
    if (!visibility) return 0;
    auto unit = IUnit::GetInstance(L, 2, true);
    if (!unit) return 0;
    lua_pushboolean(L, visibility->IsVisible(unit));
    return 1;
}

int32 IPlayerVisibility::lGetState(lua_State* L) {
    const auto visibility = GetVisibilityInstance(GetInstance(L, 1, true)->m_id);
    if (!visibility) return 0;
    PlotCoord plot;
    if (!Utility::GetPlotLocation(L, &plot, 2, 0, nullptr) || !plot.IsValid()) return 0;
    lua_pushinteger(L, static_cast<int>(visibility->GetRevealedState(plot)));
    return 1;
}

int32 IPlayerVisibility::lGetLayerValue(lua_State* L) {
    const auto visibility = GetVisibilityInstance(GetInstance(L, 1, true)->m_id);
    if (!visibility) return 0;
    const auto layer = lua_tointeger(L, 2);
    int plot;
    if (!Utility::GetPlotIndex(L, &plot, 3, 0, nullptr) || plot < 0) return 0;
    const auto entry = visibility->GetLayerEntry(plot, layer);
    if (!entry) return 0;
    lua_pushinteger(L, *entry);
    return 1;
}

} // namespace GameCore::Cache::Lua
#endif

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27aa470
void IPlayerVisibility::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
