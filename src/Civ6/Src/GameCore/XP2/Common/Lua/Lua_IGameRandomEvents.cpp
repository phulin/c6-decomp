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

#include "CivTech/Libs/Lua/Lua_Types.h"

#include "Civ6/Src/GameCore/Core/Lua/Lua_DynamicPropertiesHelpers.h"

#include "Civ6/Src/GameCore/Core/Lua/Lua_TableUtility.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cbe0c0
GameCore::Game::RandomEvents * IGameRandomEvents::GetInstance(lua_State * arg1, int arg2) {
    return &GameCore::Game::RandomEvents::Edit();
}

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

// Linux XP2 RVA 0x2cbe6c0
static int PushEvent(lua_State* L, const Game::HistoricalEvent* pkEvent) {
    if (pkEvent != nullptr && !pkEvent->m_bSpread) {
        ::Lua::Table tEvent = ::Lua::Table::Create(L, 0, 4);
        tEvent["RandomEvent"] = static_cast<int>(pkEvent->m_eRandomEvent);
        tEvent["River"] = static_cast<int>(pkEvent->m_eRiver);
        tEvent["Volcano"] = static_cast<int>(pkEvent->m_eVolcano);
        tEvent["NaturalWonderVolcano"] = static_cast<int>(pkEvent->m_eNaturalWonderVolcano);
        tEvent["Name"] = pkEvent->m_szName.c_str();
        tEvent["StartTurn"] = pkEvent->m_iStartTurn;
        tEvent["EndTurn"] = pkEvent->m_iEndTurn;
        tEvent["StartLocation"] = pkEvent->m_iStartPlot;
        tEvent["CurrentLocation"] = pkEvent->m_iCurrentPlot;
        tEvent["CurrentDirection"] = static_cast<int>(pkEvent->m_eCurrentDirection);
        tEvent["TilesDamaged"] = pkEvent->m_iTilesDamaged;
        tEvent["PopLost"] = pkEvent->m_iPopLost;
        tEvent["UnitsLost"] = pkEvent->m_iUnitsLost;
        tEvent["FertilityAdded"] = pkEvent->m_iFertilityAdded;
        tEvent.Push();
        return 1;
    }

    return 0;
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

// Linux XP2 RVA 0x2cbe1a0
int32 IGameRandomEvents::lGetEventsForTurn(lua_State* L) {
    Context::Globals::GetEngineUtility()->GetGameCoreLock();
    Game::RandomEvents* pkInstance = GetInstance(L, 1);

    int iTurn = lua_tointeger(L, 1);

    eastl::vector<Game::HistoricalEvent*, eastl::allocator> pkEvents = pkInstance->GetEventsForTurn(iTurn);
    ::Lua::CheckStack(L, pkEvents.size());

    int iResult = 0;
    for (Game::HistoricalEvent* pkEvent : pkEvents) {
        iResult += PushEvent(L, pkEvent);
    }

    Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
    return iResult;
}

// Linux XP2 RVA 0x2cbe430
int32 IGameRandomEvents::lApplyEvent(lua_State* L) {
    Game::RandomEvents* pkInstance = GetInstance(L, 1);

    ::Lua::Table kLuaTable(L, 1);
    if (kLuaTable.Valid()) {
        ::Lua::Table::Field kRandomEventType = kLuaTable["EventType"];
        if (kRandomEventType.Exists()) {
            Game::PossibleEvent kEvent;

            kEvent.m_eRandomEvent = static_cast<RandomEventTypes>(static_cast<int>(kRandomEventType));
            ::Lua::Table::Field kRandomEventSeverity = kLuaTable["EventSeverity"];
            if (kRandomEventSeverity.Exists()) {
                kEvent.m_eSeverity = static_cast<decltype(kEvent.m_eSeverity)>(Utility::GetNumberOrHash(kRandomEventSeverity));
            }

            ::Lua::Table::Field kNamedRiver = kLuaTable["NamedRiver"];
            if (kNamedRiver.Exists()) {
                kEvent.m_eRiver = static_cast<NamedRiverTypes>(Utility::GetNumberOrHash(kNamedRiver));
            }

            ::Lua::Table::Field kNamedVolcano = kLuaTable["NamedVolcano"];
            if (kNamedVolcano.Exists()) {
                kEvent.m_eVolcano = static_cast<NamedVolcanoTypes>(Utility::GetNumberOrHash(kNamedVolcano));
            }

            ::Lua::Table::Field kFeatureType = kLuaTable["FeatureType"];
            if (kFeatureType.Exists()) {
                kEvent.m_eNaturalWonderVolcano = static_cast<FeatureTypes>(Utility::GetNumberOrHash(kFeatureType));
            }

            ::Lua::Table::Field ktLocation = kLuaTable["Location"];
            if (ktLocation.Exists()) {
                if (ktLocation.GetType() == ::Lua::Type(3)) {
                    kEvent.m_iLocationPlotIndex = static_cast<int>(ktLocation);
                }
            }

            pkInstance->ApplyEvent(kEvent);
        }
    }

    return 0;
}

} // namespace GameCore::Lua
