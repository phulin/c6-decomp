#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICity.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IDefinitions.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/XP1/Cache/Cache_Lua_IGovernor.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Governor_Instance.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "CivTech/SDKSources/HavokScript/source/lua.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2796f20
void IGovernor::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_GAME_FILE(R"(Shared\XP1\Cache\Cache_Lua_IGovernor.cpp)", "Shared/XP1/Cache/Cache_Lua_IGovernor.cpp"),
            27, 51, 0) IGovernor());
    }
}

// Linux XP2 RVA 0x2796fa0
void IGovernor::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetComponentID, 0, "lGetComponentID", 0);
    lua_setfield(L, t, "GetComponentID");
    hks_pushnamedcclosure(L, lGetID, 0, "lGetID", 0);
    lua_setfield(L, t, "GetID");
    hks_pushnamedcclosure(L, lGetOwner, 0, "lGetOwner", 0);
    lua_setfield(L, t, "GetOwner");
    hks_pushnamedcclosure(L, lGetName, 0, "lGetName", 0);
    lua_setfield(L, t, "GetName");
    hks_pushnamedcclosure(L, lGetType, 0, "lGetType", 0);
    lua_setfield(L, t, "GetType");
    hks_pushnamedcclosure(L, lGetAssignedCity, 0, "lGetAssignedCity", 0);
    lua_setfield(L, t, "GetAssignedCity");
    hks_pushnamedcclosure(L, lGetTurnsOnSite, 0, "lGetTurnsOnSite", 0);
    lua_setfield(L, t, "GetTurnsOnSite");
    hks_pushnamedcclosure(L, lGetIdentityPressure, 0, "lGetIdentityPressure", 0);
    lua_setfield(L, t, "GetIdentityPressure");
    hks_pushnamedcclosure(L, lIsEstablished, 0, "lIsEstablished", 0);
    lua_setfield(L, t, "IsEstablished");
    hks_pushnamedcclosure(L, lIsGovernCityState, 0, "lIsGovernCityState", 0);
    lua_setfield(L, t, "IsGovernCityState");
    hks_pushnamedcclosure(L, lHasPromotion, 0, "lHasPromotion", 0);
    lua_setfield(L, t, "HasPromotion");
    hks_pushnamedcclosure(L, lGetTurnsToEstablish, 0, "lGetTurnsToEstablish", 0);
    lua_setfield(L, t, "GetTurnsToEstablish");
    hks_pushnamedcclosure(L, lGetNeutralizedTurns, 0, "lGetNeutralizedTurns", 0);
    lua_setfield(L, t, "GetNeutralizedTurns");
}

// Linux XP2 RVA 0x2797230
int32 IGovernor::lGetAssignedCity(lua_State * L) {
    GameCore::Cache::Lua::ICity::Push(L, GetInstance(L, 1, true)->GetAssignedCity());
    return 1;
}

// Linux XP2 RVA 0x2797260
int32 IGovernor::lHasPromotion(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    const bool result = instance->HasPromotion(GameCore::HashID(GameCore::Cache::Lua::Utility::GetTypeHash(L, 2)));
    lua_pushboolean(L, result);
    return 1;
}

// Linux XP2 RVA 0x27971f0
int32 IGovernor::lGetComponentID(lua_State * L) {
    const auto* governor = GetInstance(L, 1, true);
    ::Lua::Details::Push(L, governor->GetComponentID());
    return 1;
}

// Linux XP2 RVA 0x2796f90
void IGovernor::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
