#include "CivTech/Libs/Lua/Lua_Common.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayer.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IDefinitions.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerVisibility.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_PlayerReference.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "CivTech/SDKSources/HavokScript/source/lua.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"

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
        } while (i2 < 64);
    }
    return 0;
}

} // namespace GameCore::Cache::Lua

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IUnit.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a9fa0
void IPlayerVisibility::Register(lua_State* L) {
    if (!ms_pkInitializer)
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(), "Cache_Lua_IPlayerVisibility.cpp", C6_SOURCE_LINE(56, 28), 51, 0) IPlayerVisibility());
    ::Lua::Details::CCallWithErrorHandling(L, pRegister, nullptr);
}

// Linux XP2 RVA 0x27aa480
static const Map::Player::Visibility::Instance* GetVisibilityInstance(PlayerTypes player) {
    if (!GameCore::Map::Player::Visibility::Manager::GetInstance().IsValid(player) && player != PlayerTypes::OBSERVER_ID)
        return nullptr;
    return &Map::Player::Visibility::Manager::GetInstance().GetVisibility(player);
}

// Linux XP2 RVA 0x27aa1d0
int32 IPlayerVisibility::lIsRevealed(lua_State* L) {
    const Cache::Map::Player::Visibility::Instance* pkInstance = GetVisibilityInstance(GetInstance(L, 1, true)->m_id);
    if (pkInstance) {
        PlotCoord kLocation;
        if (Utility::GetPlotLocation(L, &kLocation, 2, 0, nullptr)) {
#ifdef _MSC_VER
            lua_pushboolean(L, kLocation.IsValid() && pkInstance->IsValid(kLocation) ? pkInstance->IsRevealed(kLocation) : false);
#else
            lua_pushboolean(L, kLocation.IsValid() ? pkInstance->IsRevealed(kLocation) : false);
#endif
            return 1;
        }
    }

    return 0;
}

int32 IPlayerVisibility::lIsVisible(lua_State* L) {
    const auto* pkInstance = GetVisibilityInstance(GetInstance(L, 1, true)->m_id);
    if (pkInstance) {
        PlotCoord kLocation;
        if (Utility::GetPlotLocation(L, &kLocation, 2, 0, nullptr)) {
#ifdef _MSC_VER
            lua_pushboolean(L, (kLocation.IsValid() && pkInstance->IsValid(kLocation)) ? pkInstance->IsVisible(kLocation) : false);
#else
            lua_pushboolean(L, (kLocation.IsValid()) ? pkInstance->IsVisible(kLocation) : false);
#endif
            return 1;
        }
    }
    return 0;
}

int32 IPlayerVisibility::lIsUnitVisible(lua_State* L) {
    const auto visibility = GetVisibilityInstance(GetInstance(L, 1, true)->m_id);
    if (visibility) {
        auto unit = IUnit::GetInstance(L, 2, true);
        if (unit) {
            lua_pushboolean(L, visibility->IsVisible(unit));
            return 1;
        }
    }
    return 0;
}

// Linux XP2 RVA 0x27aa350
int32 IPlayerVisibility::lGetState(lua_State* L) {
    const Cache::Map::Player::Visibility::Instance* pkInstance = GetVisibilityInstance(GetInstance(L, 1, true)->m_id);
    if (pkInstance) {
        PlotCoord kLocation;
        if (Utility::GetPlotLocation(L, &kLocation, 2, 0, nullptr)) {
#ifdef _MSC_VER
            if (kLocation.IsValid() && pkInstance->IsValid(kLocation)) {
#else
            if (kLocation.IsValid()) {
#endif
                lua_pushinteger(L, static_cast<int>(pkInstance->GetRevealedState(kLocation)));
                return 1;
            }
        }
    }

#ifdef _MSC_VER
    lua_pushinteger(L, 0);
    return 1;
#else
    return 0;
#endif
}

// Linux XP2 RVA 0x27aa3e0
int32 IPlayerVisibility::lGetLayerValue(lua_State* L) {
    const Cache::Map::Player::Visibility::Instance* pkInstance = GetVisibilityInstance(GetInstance(L, 1, true)->m_id);
    if (pkInstance) {
        int layerID = lua_tointeger(L, 2);

        int iLocation;
        if (Utility::GetPlotIndex(L, &iLocation, 3, 0, nullptr) && iLocation >= 0) {
#ifdef _MSC_VER
            if (!pkInstance->IsValid(iLocation)) {
                return 0;
            }
#endif
            const auto* pkLayerEntry = pkInstance->GetLayerEntry(iLocation, layerID);
            if (pkLayerEntry) {
                lua_pushinteger(L, *pkLayerEntry);
                return 1;
            }
        }
    }

    return 0;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27aa470
void IPlayerVisibility::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
