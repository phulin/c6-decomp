#include "Civ6/Src/GameCore/Interfaces/GameCore_EmergencyManager_Reflection.h"
#include "au/GameCore/Emergency/Reflection/Status1.cpp.h"
#include "au/GameCore/Emergency/Reflection/DynamicData1.cpp.h"
#include "au/GameCore/Emergency/Reflection/Constants1.cpp.h"
#include "CivTech/Libs/Lua/Lua_Types.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.parts/GreatPersonIndividualReference.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.parts/Build.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Lua_IEmergencyManager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Emergency_Manager.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.parts/ScopedInstance.inl"
#include "au/GameCore/Cache/Lua/IEmergencyManager.cpp.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27824d0
void IEmergencyManager::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetEmergencyInfoTable, 0, "lGetEmergencyInfoTable", 0);
    lua_setfield(L, t, "GetEmergencyInfoTable");
    hks_pushnamedcclosure(L, lGetNextBlockingEmergency, 0, "lGetNextBlockingEmergency", 0);
    lua_setfield(L, t, "GetNextBlockingEmergency");
    hks_pushnamedcclosure(L, lGetSingleEmergency, 0, "lGetSingleEmergency", 0);
    lua_setfield(L, t, "GetSingleEmergency");
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2784090
int32 IEmergencyManager::lGetNextBlockingEmergency(lua_State * L) {
    GetInstance(L, 1, true);
    const auto value = lua_tointeger(L, 2);
    auto create = ::Lua::Table::Create(L, 2, 0);
    auto& value2 = GameCore::Emergency::Manager::Get();
    GameCore::PlayerTypes playerTypes;
    GameCore::EmergencyTypes emergencyTypes;
    if (value2.GetNextEmergencyThatNeedsPlayerAttention(static_cast<GameCore::PlayerTypes>(value), playerTypes, emergencyTypes)) {
        create["eTarget"] = playerTypes;
        create["eEmergencyType"] = emergencyTypes;
        create.Push();
        return 1;
    }
    return 0;
}

} // namespace GameCore::Cache::Lua
