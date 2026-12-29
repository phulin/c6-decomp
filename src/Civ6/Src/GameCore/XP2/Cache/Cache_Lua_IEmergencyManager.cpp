#include "Civ6/Src/GameCore/Interfaces/GameCore_EmergencyManager_Reflection.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/Lua/Lua_Types.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Lua_IEmergencyManager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Emergency_Manager.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "CivTech/SDKSources/HavokScript/source/lua.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"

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

// Linux XP2 RVA 0x2785d50
void IEmergencyManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
