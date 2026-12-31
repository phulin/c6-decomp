#include "CivTech/Libs/Lua/Lua_Common.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerVisibility.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_DynamicPropertiesHelpers.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayer.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_PlayerReference.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "CivTech/SDKSources/HavokScript/source/lua.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cde770
void IPlayerVisibility::Register(lua_State* L) {
    ::Lua::Details::CCallWithErrorHandling(L, pRegister, nullptr);
}

// Linux XP2 RVA 0x2cde820
void IPlayerVisibility::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lIsRevealed, 0, "lIsRevealed", 0);
    lua_setfield(L, t, "IsRevealed");
    hks_pushnamedcclosure(L, lIsVisible, 0, "lIsVisible", 0);
    lua_setfield(L, t, "IsVisible");
    hks_pushnamedcclosure(L, lGetState, 0, "lGetState", 0);
    lua_setfield(L, t, "GetState");
    hks_pushnamedcclosure(L, lChangeVisibilityCount, 0, "lChangeVisibilityCount", 0);
    lua_setfield(L, t, "ChangeVisibilityCount");
    hks_pushnamedcclosure(L, lGetVisibilityCount, 0, "lGetVisibilityCount", 0);
    lua_setfield(L, t, "GetVisibilityCount");
    hks_pushnamedcclosure(L, lRevealAllPlots, 0, "lRevealAllPlots", 0);
    lua_setfield(L, t, "RevealAllPlots");
    hks_pushnamedcclosure(L, lAddOutgoingVisibility, 0, "lAddOutgoingVisibility", 0);
    lua_setfield(L, t, "AddOutgoingVisibility");
    hks_pushnamedcclosure(L, lRemoveOutgoingVisibility, 0, "lRemoveOutgoingVisibility", 0);
    lua_setfield(L, t, "RemoveOutgoingVisibility");
    hks_pushnamedcclosure(L, lGetNumRevealedHexes, 0, "lGetNumRevealedHexes", 0);
    lua_setfield(L, t, "GetNumRevealedHexes");
}

// Linux XP2 RVA 0x2cde780
int IPlayerVisibility::pRegister(lua_State* L) {
    lua_getglobal(L, "PlayersVisibility");
    if (lua_isnil(L, -1)) {
        lua_pop(L, 1);
        lua_createtable(L, 0, 0);
        lua_pushvalue(L, -1);
        lua_setglobal(L, "PlayersVisibility");
    }
    for (int id = 0; id < 64; ++id) {
        Push(L, &IPlayer::GetPlayerReference(PlayerTypes(id)));
        lua_rawseti(L, -2, id);
    }
    return 0;
}

// Linux XP2 RVA 0x2cdeee0
static const Map::Player::Visibility::Instance* GetVisibilityInstance(PlayerTypes player) {
    using Manager = Map::Player::Visibility::Manager;
    if (!Manager::GetInstance().IsValid(player) && player != PlayerTypes::OBSERVER_ID) return nullptr;
    return &Manager::GetInstance().GetVisibility(player);
}

// Linux XP2 RVA 0x2cde9c0
int32 IPlayerVisibility::lIsRevealed(lua_State* L) {
    const auto* pkInstance = GetVisibilityInstance(GetInstance(L, 1, true)->m_id);
    int iPlotIndex, iNextParamIndex;
    if (pkInstance && Utility::GetPlotIndex(L, &iPlotIndex, 2, 0, &iNextParamIndex)) {
        bool bRevealed = false;
        if (pkInstance->IsValid(iPlotIndex))
            bRevealed = pkInstance->IsRevealed(iPlotIndex);
        lua_pushboolean(L, bRevealed);
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cdea50
int32 IPlayerVisibility::lIsVisible(lua_State* L) {
    const auto* pkInstance = GetVisibilityInstance(GetInstance(L, 1, true)->m_id);
    int iPlotIndex, iNextParamIndex;
    if (pkInstance && Utility::GetPlotIndex(L, &iPlotIndex, 2, 0, &iNextParamIndex)) {
        bool bVisible = false;
        if (pkInstance->IsValid(iPlotIndex))
            bVisible = pkInstance->IsVisible(iPlotIndex);
        lua_pushboolean(L, bVisible);
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cdeae0
int32 IPlayerVisibility::lGetState(lua_State* L) {
    const auto* view = GetVisibilityInstance(GetInstance(L, 1, true)->m_id);
    if (view) {
        PlotCoord location;
        if (Utility::GetPlotLocation(L, &location, 2, 0, nullptr) &&
            location.IsValid() && view->IsValid(location))
            lua_pushinteger(L, int(view->GetRevealedState(location)));
        else
            lua_pushinteger(L, 0);
    } else {
        lua_pushinteger(L, 0);
    }
    return 1;
}

// Linux XP2 RVA 0x2cdeb80
int32 IPlayerVisibility::lChangeVisibilityCount(lua_State* L) {
    const auto* view = GetVisibilityInstance(GetInstance(L, 1, true)->m_id);
    int plot, next;
    if (view && Utility::GetPlotIndex(L, &plot, 2, 1, &next)) {
        const int delta = int(lua_tointeger(L, next));
        Context::Globals::EditPlayerVisibility().ChangeVisibilityCount(
            view->GetPlayerID(), plot, delta, HiddenVisibilityTypes(-1), false, false, -1, 1, {});
    }
    return 0;
}

// Linux XP2 RVA 0x2cdec40
int32 IPlayerVisibility::lGetVisibilityCount(lua_State* L) {
    const auto* view = GetVisibilityInstance(GetInstance(L, 1, true)->m_id);
    int plot, next;
    if (!view || !Utility::GetPlotIndex(L, &plot, 2, 0, &next)) return 0;
    lua_pushinteger(L, view->IsValid(plot) ? view->GetVisibilityCount(plot) : 0);
    return 1;
}

// Linux XP2 RVA 0x2cdecd0
int32 IPlayerVisibility::lRevealAllPlots(lua_State* L) {
    const auto* view = GetVisibilityInstance(GetInstance(L, 1, true)->m_id);
    if (view && view->GetPlayerID() != PlayerTypes::NO_PLAYER)
        Context::Globals::EditPlayerVisibility().RevealAllPlots(view->GetPlayerID());
    return 0;
}

// Linux XP2 RVA 0x2cded30
int32 IPlayerVisibility::lAddOutgoingVisibility(lua_State* L) {
    bool changed = false;
    const auto* view = GetVisibilityInstance(GetInstance(L, 1, true)->m_id);
    if (view && view->GetPlayerID() != PlayerTypes::NO_PLAYER) {
        const auto other = Utility::GetPlayerID(L, 2);
        if (other != PlayerTypes::NO_PLAYER)
            changed = Context::Globals::EditPlayerVisibility().AddOutgoingVisibility(view->GetPlayerID(), other);
    }
    lua_pushboolean(L, changed);
    return 1;
}

// Linux XP2 RVA 0x2cdedc0
int32 IPlayerVisibility::lRemoveOutgoingVisibility(lua_State* L) {
    bool changed = false;
    const auto* view = GetVisibilityInstance(GetInstance(L, 1, true)->m_id);
    if (view && view->GetPlayerID() != PlayerTypes::NO_PLAYER) {
        const auto other = Utility::GetPlayerID(L, 2);
        if (other != PlayerTypes::NO_PLAYER)
            changed = Context::Globals::EditPlayerVisibility().RemoveOutgoingVisibility(view->GetPlayerID(), other);
    }
    lua_pushboolean(L, changed);
    return 1;
}

// Linux XP2 RVA 0x2cdee50
int32 IPlayerVisibility::lGetNumRevealedHexes(lua_State* L) {
    uint numRevealedHexes = 0;
    const auto * pkInstance = GetVisibilityInstance(GetInstance(L, 1, true)->m_id);
    if (pkInstance && pkInstance->GetPlayerID() != PlayerTypes::NO_PLAYER) {
        auto & kEditInstance = Context::Globals::EditPlayerVisibility().EditVisibility(pkInstance->GetPlayerID());
        numRevealedHexes = kEditInstance.GetNumRevealedHexes();
    }
    lua_pushnumber(L, numRevealedHexes);
    return 1;
}

// Linux XP2 RVA 0x2cdeed0
void IPlayerVisibility::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
