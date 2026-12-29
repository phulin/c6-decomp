#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDValue.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Player/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Lua/Lua_IGameRandomEvents.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/Shared/Scripting_Manager.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_StaticInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.parts/PossibleEvent.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.inl"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_List.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.parts/RandomEvents.auto.inl"
#include "Civ6/Src/GameCore/Shared/Scripting_Manager.inl"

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

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cbe290
int32 IGameRandomEvents::lGetCurrentAffectedCities(lua_State * L) {
    GameCore::Context::Globals::GetEngineUtility()->GetGameCoreLock();
    auto currentAffectedCities = GetInstance(L, 1)->GetCurrentAffectedCities();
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

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cbe0c0
GameCore::Game::RandomEvents * IGameRandomEvents::GetInstance(lua_State * arg1, int arg2) {
    return &GameCore::Game::RandomEvents::Edit();
}

} // namespace GameCore::Lua

#ifdef _MSC_VER
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "CivTech/Libs/Lua/Lua_Types.parts/Table.inl"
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
    const int result = PushEvent(L, events->GetCurrentTurnEventAtPlot(lua_tointeger(L, 1)));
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
#endif

#ifdef _MSC_VER
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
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
#endif
