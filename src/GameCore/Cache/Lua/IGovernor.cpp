#include "GameCore/Player/GovernorID.hpp"
#include "Lua/Details/Functions.hpp"
#include "auto/GameCore/Pathfinder/Instance.inl"
#include "GameCore/Cache/Lua/ICity.hpp"
#include "GameCore/Cache/Lua/Functions.hpp"
#include "auto/GameCore/HashID.inl"
#include "GameCore/HashID.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Cache/Lua/Utility/Functions.hpp"
#include "GameCore/Cache/Lua/IGovernor.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Governor/Instance.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "au/GameCore/Cache/Lua/IGovernor.cpp.h"

namespace GameCore::Cache::Lua {





// Linux XP2 RVA 0x2796f20
void IGovernor::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_XP1_CACHE("Cache_Lua_IGovernor.cpp"),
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

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {





















} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2797230
int32 IGovernor::lGetAssignedCity(lua_State * L) {
    GameCore::Cache::Lua::ICity::Push(L, GetInstance(L, 1, true)->GetAssignedCity());
    return 1;
}

// Linux XP2 RVA 0x2797260
int32 IGovernor::lHasPromotion(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushboolean(L, instance->HasPromotion(GameCore::HashID(GameCore::Cache::Lua::Utility::GetTypeHash(L, 2))));
    return 1;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27971f0
int32 IGovernor::lGetComponentID(lua_State * L) {
    ::Lua::Details::Push(L, GetInstance(L, 1, true)->GetComponentID());
    return 1;
}

} // namespace GameCore::Cache::Lua
