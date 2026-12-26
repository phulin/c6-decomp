#include "GameCore/Cache/Lua/IUnitTrade.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Unit/Trade.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Player/CityID.hpp"
#include "Lua/Details/Functions.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27af6d0
const char * IUnitTrade::GetTypeName() { return "CacheUnitTrade"; }

// Linux XP2 RVA 0x27b4970
void IUnitTrade::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x27b4900
void IUnitTrade::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IUnitTrade.cpp",
            26, 51, 0) IUnitTrade());
    }
}

// Linux XP2 RVA 0x27b4980
void IUnitTrade::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetLastOriginTradeCityComponentID, 0, "lGetLastOriginTradeCityComponentID", 0);
    lua_setfield(L, t, "GetLastOriginTradeCityComponentID");
    hks_pushnamedcclosure(L, lGetLastDestinationTradeCityComponentID, 0, "lGetLastDestinationTradeCityComponentID", 0);
    lua_setfield(L, t, "GetLastDestinationTradeCityComponentID");
}

// Linux XP2 RVA 0x27b49f0
int32 IUnitTrade::lGetLastOriginTradeCityComponentID(lua_State* L) {
    ::Lua::Details::Push(L, GetInstance(L, 1, true)->GetLastOriginTradeCityComponentID());
    return 1;
}

// Linux XP2 RVA 0x27b4a30
int32 IUnitTrade::lGetLastDestinationTradeCityComponentID(lua_State* L) {
    ::Lua::Details::Push(L, GetInstance(L, 1, true)->GetLastDestinationTradeCityComponentID());
    return 1;
}

} // namespace GameCore::Cache::Lua
