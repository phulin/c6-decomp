#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IUtility.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Lua/Lua_IGameRandomEvents.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/Shared/Scripting_Manager.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "CivTech/SDKSources/HavokScript/source/lua.h"
#include "Civ6/Src/GameCore/Shared/Lua_StaticInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Types/Types_List.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cbe0d0
void IGameRandomEvents::RegisterMembers(lua_State* L) {
    RegisterMethod(L, lGetCurrentTurnEvent, "GetCurrentTurnEvent");
    RegisterMethod(L, lGetEventsForTurn, "GetEventsForTurn");
    RegisterMethod(L, lGetCurrentAffectedCities, "GetCurrentAffectedCities");
    RegisterMethod(L, lGetCurrentTurnEventAtPlot, "GetCurrentTurnEventAtPlot");
    if (GameCore::Scripting::Manager::GetInstance().IsGameCoreState(L)) {
        RegisterMethod(L, lApplyEvent, "ApplyEvent");
    }
}

// Linux XP2 RVA 0x2cbe290
int32 IGameRandomEvents::lGetCurrentAffectedCities(lua_State * L) {
    GameCore::Context::Globals::GetEngineUtility()->GetGameCoreLock();
    auto& kInstance = *GetInstance(L, 1);
    auto currentAffectedCities = kInstance.GetCurrentAffectedCities();
    lua_createtable(L, currentAffectedCities.size(), 0);
    int i2 = 1;
    for (auto& value : currentAffectedCities) {
        lua_createtable(L, 0, 2);
        lua_pushinteger(L, static_cast<int>(value.GetOwner()));
        lua_setfield(L, -2, "CityOwner");
        lua_pushinteger(L, value.GetID());
        lua_setfield(L, -2, "CityID");
        lua_rawseti(L, -2, i2);
        ++i2;
    }
    GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
    return 1;
}

// Linux XP2 RVA 0x2cbe0c0
GameCore::Game::RandomEvents * IGameRandomEvents::GetInstance(lua_State * arg1, int arg2) {
    return &GameCore::Game::RandomEvents::Edit();
}

} // namespace GameCore::Lua

#include "CivTech/Libs/Lua/Lua_Types.h"
namespace GameCore::Lua {

static int PushEvent(lua_State* L, const Game::HistoricalEvent* event) {
    if (!event) return 0;
    auto table = ::Lua::Table::Create(L, 0, 4);
    table["RandomEvent"] = static_cast<int>(event->m_eRandomEvent);
    table["River"] = static_cast<int>(event->m_eRiver);
    table["Volcano"] = static_cast<int>(event->m_eVolcano);
    table["NaturalWonderVolcano"] = static_cast<int>(event->m_eNaturalWonderVolcano);
    table["Name"] = event->m_szName.c_str();
    table["StartTurn"] = event->m_iStartTurn;
    table["EndTurn"] = event->m_iEndTurn;
    table["StartLocation"] = event->m_iStartPlot;
    table["CurrentLocation"] = event->m_iCurrentPlot;
    table["CurrentDirection"] = static_cast<int>(event->m_eCurrentDirection);
    table["TilesDamaged"] = event->m_iTilesDamaged;
    table["PopLost"] = event->m_iPopLost;
    table["UnitsLost"] = event->m_iUnitsLost;
    table["FertilityAdded"] = event->m_iFertilityAdded;
    table.Push();
    return 1;
}

int32 IGameRandomEvents::lGetCurrentTurnEvent(lua_State* L) {
    Context::Globals::GetEngineUtility()->GetGameCoreLock();
    auto* events = GetInstance(L, 1);
    const int result = PushEvent(L, events->GetCurrentTurnEvent());
    Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
    return result;
}

int32 IGameRandomEvents::lGetCurrentTurnEventAtPlot(lua_State* L) {
    Context::Globals::GetEngineUtility()->GetGameCoreLock();
    auto* events = GetInstance(L, 1);
    const auto plotIndex = lua_tointeger(L, 1);
    auto* event = events->GetCurrentTurnEventAtPlot(plotIndex);
    const int result = PushEvent(L, event);
    Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
    return result;
}

int32 IGameRandomEvents::lGetEventsForTurn(lua_State* L) {
    Context::Globals::GetEngineUtility()->GetGameCoreLock();
    auto* events = GetInstance(L, 1);
    auto list = events->GetEventsForTurn(lua_tointeger(L, 1));
    if (L->m_apistack.top + list.size() > L->m_apistack.alloc_top)
        L->m_callStack.growApiStack(L, list.size());
    int count = 0;
    for (auto* event : list) count += PushEvent(L, event);
    Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
    return count;
}

} // namespace GameCore::Lua

#include "Civ6/Src/GameCore/Core/Lua/Lua_DynamicPropertiesHelpers.h"
namespace GameCore::Lua {

int32 IGameRandomEvents::lApplyEvent(lua_State* L) {
    auto* events = GetInstance(L, 1);
    if (!lua_istable(L, 1)) return 0;
    lua_getfield(L, 1, "EventType");
    if (!lua_isnil(L, -1)) {
        Game::PossibleEvent event;
        event.m_eRandomEvent = RandomEventTypes(lua_tointeger(L, -1));
        auto getField = [L](const char* key, auto& field) {
            lua_getfield(L, 1, key);
            if (!lua_isnil(L, -1))
                field = static_cast<typename std::remove_reference<decltype(field)>::type>(
                    Utility::GetNumberOrHash(L, -1));
            lua_pop(L, 1);
        };
        getField("EventSeverity", event.m_eSeverity);
        getField("NamedRiver", event.m_eRiver);
        getField("NamedVolcano", event.m_eVolcano);
        getField("FeatureType", event.m_eNaturalWonderVolcano);
        lua_getfield(L, 1, "Location");
        if (lua_type(L, -1) == 3) event.m_iLocationPlotIndex = lua_tointeger(L, -1);
        lua_pop(L, 1);
        events->ApplyEvent(event);
    }
    lua_pop(L, 1);
    return 0;
}

} // namespace GameCore::Lua
