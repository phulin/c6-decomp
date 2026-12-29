#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerVisibility.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayer.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_PlayerReference.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.inl"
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
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.parts/VisibilityUpdates.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Default.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayer.inl"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerVisibility.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"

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
    const auto* view = GetVisibilityInstance(GetInstance(L, 1, true)->m_id);
    lua_pushnumber(L, view && view->GetPlayerID() != PlayerTypes::NO_PLAYER
        ? Context::Globals::EditPlayerVisibility().EditVisibility(view->GetPlayerID()).GetNumRevealedHexes() : 0);
    return 1;
}

// Linux XP2 RVA 0x2cdeed0
void IPlayerVisibility::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
