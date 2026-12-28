#include "auto/GameEffects/GreatPersonIndividualReference.inl"
#include "auto/GameCore/City/Districts.inl"
#include "auto/GameCore/City/Operations/Build.inl"
#include "Lua/Table.inl"
#include "GameCore/GameHistoryManager/Reflection/Moment1.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Cache/Lua/IGameHistoryManager.hpp"
#include "Platform/Memory.hpp"
#include "Lua/Table.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "au/GameCore/Cache/Lua/IGameHistoryManager.cpp.h"

namespace GameCore::Cache::Lua {





// Linux XP2 RVA 0x2790050
void IGameHistoryManager::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP1/Cache/Cache_Lua_IGameHistoryManager.cpp",
            45, 51, 0) IGameHistoryManager());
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





} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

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
