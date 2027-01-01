#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Moment.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"

#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.h"

#include "CivTech/Libs/Lua/Lua_Types.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_GameHistoryManager_Reflection.h"

#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/Shared/XP1/Cache/Cache_Lua_IGameHistoryManager.h"

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"

#include "CivTech/SDKSources/HavokScript/source/lua.h"

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"

#include "CivTech/Libs/Types/Types_BaseMath.h"

#include "CivTech/Libs/String/Common/String_Base.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/String/Common/String_Buffer.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27919e0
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

// Linux XP2 RVA 0x2790050
void IGameHistoryManager::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_GAME_FILE(R"(Shared\XP1\Cache\Cache_Lua_IGameHistoryManager.cpp)", "Shared/XP1/Cache/Cache_Lua_IGameHistoryManager.cpp"),
            C6_SOURCE_LINE(41, 45), 51, 0) IGameHistoryManager());
    }
}

// Linux XP2 RVA 0x27900c0
void IGameHistoryManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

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

// Linux XP2 RVA 0x27901f0
int32 IGameHistoryManager::lGetMomentData(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    auto data = ExposeMomentData(L, instance->GetMoment(lua_tointeger(L, 2)));
    data.Push();
    return 1;
}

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

// Linux XP2 RVA 0x2790450
int32 IGameHistoryManager::lHasPrideMoments(lua_State * L) {
    bool bHasPrideMoments = false;
    const int iNumArgs = lua_gettop(L);
    if (iNumArgs >= 2) {
        auto* pkInstance = GetInstance(L, 1, true);

        const int iPlayerID = lua_tointeger(L, 2);
        const int iMinimumLevel = luaL_optinteger(L, 3, 0);

        const auto* const vkMoments = pkInstance->GetAllMoments();
        for (const auto& pkMoment : *vkMoments) {
            const auto* pMomentDef = GameCore::Definitions::GetMomentDefinitions().Find(static_cast<unsigned int>(pkMoment.m_eTypeHash));
            if (!pMomentDef) {
                continue;
            }

            if (static_cast<int>(pkMoment.m_eActingPlayerID) == iPlayerID && pMomentDef->GetInterestLevel() >= iMinimumLevel) {
                bHasPrideMoments = true;
                break;
            }
        }
    }

    lua_pushboolean(L, bHasPrideMoments);
    return 1;
}

} // namespace GameCore::Cache::Lua
