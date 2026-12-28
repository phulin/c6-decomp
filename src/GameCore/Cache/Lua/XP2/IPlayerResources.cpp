#include "auto/GameCore/HashID.inl"
#include "GameCore/HashID.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Cache/Lua/Utility/Functions.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/ResourceTypes.hpp"
#include "GameCore/Cache/Player/Resources.hpp"
#include "GameCore/Cache/Lua/XP2/IPlayerResources.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "au/GameCore/Cache/Lua/XP2/IPlayerResources.cpp.h"

namespace GameCore::Cache::Lua::XP2 {

// Linux XP2 RVA 0x2813ad0
void IPlayerResources::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Lua_IPlayerResources.cpp",
            20, 51, 0) IPlayerResources());
    }
}

// Linux XP2 RVA 0x2813b40
void IPlayerResources::PushMethods(lua_State* L, int t) {
    GameCore::Cache::Lua::IPlayerResources::PushMethods(L, t);
    hks_pushnamedcclosure(L, lGetReservedResourceAmount, 0, "lGetReservedResourceAmount", 0);
    lua_setfield(L, t, "GetReservedResourceAmount");
    hks_pushnamedcclosure(L, lIsResourceBanned, 0, "lIsResourceBanned", 0);
    lua_setfield(L, t, "IsResourceBanned");
    hks_pushnamedcclosure(L, lGetResourceAccumulationPerTurn, 0, "lGetResourceAccumulationPerTurn", 0);
    lua_setfield(L, t, "GetResourceAccumulationPerTurn");
    hks_pushnamedcclosure(L, lGetResourceImportPerTurn, 0, "lGetResourceImportPerTurn", 0);
    lua_setfield(L, t, "GetResourceImportPerTurn");
    hks_pushnamedcclosure(L, lGetBonusResourcePerTurn, 0, "lGetBonusResourcePerTurn", 0);
    lua_setfield(L, t, "GetBonusResourcePerTurn");
    hks_pushnamedcclosure(L, lGetUnitResourceDemandPerTurn, 0, "lGetUnitResourceDemandPerTurn", 0);
    lua_setfield(L, t, "GetUnitResourceDemandPerTurn");
    hks_pushnamedcclosure(L, lGetPowerResourceDemandPerTurn, 0, "lGetPowerResourceDemandPerTurn", 0);
    lua_setfield(L, t, "GetPowerResourceDemandPerTurn");
    hks_pushnamedcclosure(L, lGetResourceStockpileCap, 0, "lGetResourceStockpileCap", 0);
    lua_setfield(L, t, "GetResourceStockpileCap");
}

} // namespace GameCore::Cache::Lua::XP2

namespace GameCore::Cache::Lua::XP2 {

} // namespace GameCore::Cache::Lua::XP2

namespace GameCore::Cache::Lua::XP2 {

// Linux XP2 RVA 0x2813e40
int32 IPlayerResources::lGetBonusResourcePerTurn(lua_State * L) {
    GameCore::HashID hashID(GameCore::Cache::Lua::Utility::GetTypeHash(L, 2));
    auto* instance = GetInstance(L, 1, true);
    lua_pushinteger(L, instance->GetBonusResourcePerTurn(GameCore::Types::GetIndex(static_cast<GameCore::ResourceTypes>(hashID.ID))));
    return 1;
}

// Linux XP2 RVA 0x2813f00
int32 IPlayerResources::lGetPowerResourceDemandPerTurn(lua_State * L) {
    GameCore::HashID hashID(GameCore::Cache::Lua::Utility::GetTypeHash(L, 2));
    auto* instance = GetInstance(L, 1, true);
    lua_pushinteger(L, instance->GetPowerResourceDemandPerTurn(GameCore::Types::GetIndex(static_cast<GameCore::ResourceTypes>(hashID.ID))));
    return 1;
}

// Linux XP2 RVA 0x2813cc0
int32 IPlayerResources::lGetReservedResourceAmount(lua_State * L) {
    GameCore::HashID hashID(GameCore::Cache::Lua::Utility::GetTypeHash(L, 2));
    auto* instance = GetInstance(L, 1, true);
    lua_pushinteger(L, instance->GetReservedResourceAmount(GameCore::Types::GetIndex(static_cast<GameCore::ResourceTypes>(hashID.ID))));
    return 1;
}

// Linux XP2 RVA 0x2813d80
int32 IPlayerResources::lGetResourceAccumulationPerTurn(lua_State * L) {
    GameCore::HashID hashID(GameCore::Cache::Lua::Utility::GetTypeHash(L, 2));
    auto* instance = GetInstance(L, 1, true);
    lua_pushinteger(L, instance->GetResourceAccumulationPerTurn(GameCore::Types::GetIndex(static_cast<GameCore::ResourceTypes>(hashID.ID))));
    return 1;
}

// Linux XP2 RVA 0x2813de0
int32 IPlayerResources::lGetResourceImportPerTurn(lua_State * L) {
    GameCore::HashID hashID(GameCore::Cache::Lua::Utility::GetTypeHash(L, 2));
    auto* instance = GetInstance(L, 1, true);
    lua_pushinteger(L, instance->GetResourceImportPerTurn(GameCore::Types::GetIndex(static_cast<GameCore::ResourceTypes>(hashID.ID))));
    return 1;
}

// Linux XP2 RVA 0x2813f60
int32 IPlayerResources::lGetResourceStockpileCap(lua_State * L) {
    GameCore::HashID hashID(GameCore::Cache::Lua::Utility::GetTypeHash(L, 2));
    auto* instance = GetInstance(L, 1, true);
    lua_pushinteger(L, instance->GetResourceStockpileCap(GameCore::Types::GetIndex(static_cast<GameCore::ResourceTypes>(hashID.ID))));
    return 1;
}

// Linux XP2 RVA 0x2813ea0
int32 IPlayerResources::lGetUnitResourceDemandPerTurn(lua_State * L) {
    GameCore::HashID hashID(GameCore::Cache::Lua::Utility::GetTypeHash(L, 2));
    auto* instance = GetInstance(L, 1, true);
    lua_pushinteger(L, instance->GetUnitResourceDemandPerTurn(GameCore::Types::GetIndex(static_cast<GameCore::ResourceTypes>(hashID.ID))));
    return 1;
}

// Linux XP2 RVA 0x2813d20
int32 IPlayerResources::lIsResourceBanned(lua_State * L) {
    GameCore::HashID hashID(GameCore::Cache::Lua::Utility::GetTypeHash(L, 2));
    auto* instance = GetInstance(L, 1, true);
    lua_pushboolean(L, instance->IsResourceBanned(GameCore::Types::GetIndex(static_cast<GameCore::ResourceTypes>(hashID.ID))));
    return 1;
}

} // namespace GameCore::Cache::Lua::XP2
