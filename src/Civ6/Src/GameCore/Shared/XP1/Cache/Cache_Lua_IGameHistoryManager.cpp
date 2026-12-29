#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Moment.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.parts/GreatPersonIndividualReference.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "CivTech/Libs/Lua/Lua_Types.parts/Table.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameHistoryManager_Reflection.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/XP1/Cache/Cache_Lua_IGameHistoryManager.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Lua/Lua_Types.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Lua/Lua_Types.parts/Table.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP1/Cache/Cache_Lua_IGameHistoryManager.inl"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2790050
void IGameHistoryManager::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_XP1_CACHE("Cache_Lua_IGameHistoryManager.cpp"),
            41, 51, 0) IGameHistoryManager());
    }
}

// Linux XP2 RVA 0x27900d0
void IGameHistoryManager::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetMomentType, 0, "lGetMomentType", 0);
    lua_setfield(L, t, "GetMomentType");
    hks_pushnamedcclosure(L, lGetMomentCount, 0, "lGetMomentCount", 0);
    lua_setfield(L, t, "GetMomentCount");
    hks_pushnamedcclosure(L, lGetMomentData, 0, "lGetMomentData", 0);
    lua_setfield(L, t, "GetMomentData");
    hks_pushnamedcclosure(L, lGetAllMomentsData, 0, "lGetAllMomentsData", 0);
    lua_setfield(L, t, "GetAllMomentsData");
    hks_pushnamedcclosure(L, lHasPrideMoments, 0, "lHasPrideMoments", 0);
    lua_setfield(L, t, "HasPrideMoments");
    hks_pushnamedcclosure(L, lWritePrideMomentInfo, 0, "lWritePrideMomentInfo", 0);
    lua_setfield(L, t, "WritePrideMomentInfo");
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27901f0
int32 IGameHistoryManager::lGetMomentData(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    ExposeMomentData(L, instance->GetMoment(lua_tointeger(L, 2))).Push();
    return 1;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2790270
int32 IGameHistoryManager::lGetAllMomentsData(lua_State * L) {
    auto create = ::Lua::Table::Create(L, 0, 0);
    auto* instance = GetInstance(L, 1, true);
    const auto value = luaL_optinteger(L, 2, -1);
    const auto value2 = luaL_optinteger(L, 3, 0);
    auto* allMoments = instance->GetAllMoments();
    auto* begin2 = allMoments->begin();
    auto* end2 = allMoments->end();
    for (GameCore::GameHistoryManager::Reflection::Moment1 * it2 = const_cast<GameCore::GameHistoryManager::Reflection::Moment1 *>(begin2); end2 != it2; ++it2) {
        auto& momentDefinitions = GameCore::Definitions::GetMomentDefinitions();
        auto* value3 = momentDefinitions.Find(static_cast<unsigned int>(it2->m_eTypeHash));
        if (value3) {
            if (value != -1) {
                if (static_cast<int>(it2->m_eActingPlayerID) == static_cast<int>(value)) {
                    if (value3->GetInterestLevel() >= value2) create[1] = ExposeMomentData(L, it2);
                }
            } else {
                if (value3->GetInterestLevel() >= value2) create[1] = ExposeMomentData(L, it2);
            }
        }
    }
    create.Push();
    return 1;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2790450
int32 IGameHistoryManager::lHasPrideMoments(lua_State * L) {
    if (lua_gettop(L) >= 2) {
        auto* instance = GetInstance(L, 1, true);
        const auto player = lua_tointeger(L, 2);
        const auto interest = luaL_optinteger(L, 3, 0);
        for (auto& moment : *instance->GetAllMoments()) {
            const auto* definition = GameCore::Definitions::GetMomentDefinitions().Find(static_cast<unsigned int>(moment.m_eTypeHash));
            if (definition && static_cast<int>(moment.m_eActingPlayerID) == player && definition->GetInterestLevel() >= interest) {
                lua_pushboolean(L, 1);
                return 1;
            }
        }
    }
    lua_pushboolean(L, 0);
    return 1;
}

} // namespace GameCore::Cache::Lua

#ifdef _MSC_VER

namespace GameCore::Cache::Lua {

::Lua::Table IGameHistoryManager::ExposeMomentData(lua_State* L, const Game::History::Manager::Moment* moment) {
    auto data = ::Lua::Table::Create(L, 0, 6);
    if (!moment) return data;
    data["ID"] = moment->m_iID;
    data["EraScore"] = moment->m_iEraScore;
    data["Type"] = static_cast<int>(moment->m_eTypeHash);
    data["Turn"] = moment->m_iTurn;
    data["GameEra"] = static_cast<int>(moment->m_eGameEra);
    data["ActingPlayer"] = static_cast<int>(moment->m_eActingPlayerID);
    data["ActionPlotX"] = moment->m_kActionPlot.x;
    data["ActionPlotY"] = moment->m_kActionPlot.y;
    data["HasEverBeenCommemorated"] = moment->m_bHasEverBeenCommemorated;
    data["InstanceDescription"] = moment->m_kInstanceDescription.c_str();
    auto extra = ::Lua::Table::Create(L, moment->m_vExtraData.size(), 0);
    data["ExtraData"] = extra;
    int index = 1;
    for (const auto& e : moment->m_vExtraData) {
        auto item = ::Lua::Table::Create(L, 0, 2);
        item["DataType"] = static_cast<int>(e.first);
        item["DataValue"] = e.second;
        extra[index++] = item;
    }
    return data;
}

} // namespace GameCore::Cache::Lua
#endif
