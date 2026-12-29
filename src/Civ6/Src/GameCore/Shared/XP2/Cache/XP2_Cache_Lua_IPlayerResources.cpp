#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/HashID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Reconstruction/inc/GameCore/Cache/Lua/Utility/Functions.hpp"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Resources.h"
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Lua_IPlayerResources.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.parts/ScopedVirtualInstance.inl"
#include "au/GameCore/Cache/Lua/XP2/IPlayerResources.cpp.h"

namespace GameCore::Cache::Lua::XP2 {

// Linux XP2 RVA 0x2813ad0
void IPlayerResources::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_XP2_CACHE("XP2_Cache_Lua_IPlayerResources.cpp"),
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

// Linux XP2 RVA 0x2813e40
int32 IPlayerResources::lGetBonusResourcePerTurn(lua_State * L) {
    const auto index = GameCore::Types::GetIndex(static_cast<GameCore::ResourceTypes>(GameCore::Cache::Lua::Utility::GetTypeHash(L, 2)));
    lua_pushinteger(L, GetInstance(L, 1, true)->GetBonusResourcePerTurn(index));
    return 1;
}

// Linux XP2 RVA 0x2813f00
int32 IPlayerResources::lGetPowerResourceDemandPerTurn(lua_State * L) {
    const auto index = GameCore::Types::GetIndex(static_cast<GameCore::ResourceTypes>(GameCore::Cache::Lua::Utility::GetTypeHash(L, 2)));
    lua_pushinteger(L, GetInstance(L, 1, true)->GetPowerResourceDemandPerTurn(index));
    return 1;
}

// Linux XP2 RVA 0x2813cc0
int32 IPlayerResources::lGetReservedResourceAmount(lua_State * L) {
    const auto index = GameCore::Types::GetIndex(static_cast<GameCore::ResourceTypes>(GameCore::Cache::Lua::Utility::GetTypeHash(L, 2)));
    lua_pushinteger(L, GetInstance(L, 1, true)->GetReservedResourceAmount(index));
    return 1;
}

// Linux XP2 RVA 0x2813d80
int32 IPlayerResources::lGetResourceAccumulationPerTurn(lua_State * L) {
    const auto index = GameCore::Types::GetIndex(static_cast<GameCore::ResourceTypes>(GameCore::Cache::Lua::Utility::GetTypeHash(L, 2)));
    lua_pushinteger(L, GetInstance(L, 1, true)->GetResourceAccumulationPerTurn(index));
    return 1;
}

// Linux XP2 RVA 0x2813de0
int32 IPlayerResources::lGetResourceImportPerTurn(lua_State * L) {
    const auto index = GameCore::Types::GetIndex(static_cast<GameCore::ResourceTypes>(GameCore::Cache::Lua::Utility::GetTypeHash(L, 2)));
    lua_pushinteger(L, GetInstance(L, 1, true)->GetResourceImportPerTurn(index));
    return 1;
}

// Linux XP2 RVA 0x2813f60
int32 IPlayerResources::lGetResourceStockpileCap(lua_State * L) {
    const auto index = GameCore::Types::GetIndex(static_cast<GameCore::ResourceTypes>(GameCore::Cache::Lua::Utility::GetTypeHash(L, 2)));
    lua_pushinteger(L, GetInstance(L, 1, true)->GetResourceStockpileCap(index));
    return 1;
}

// Linux XP2 RVA 0x2813ea0
int32 IPlayerResources::lGetUnitResourceDemandPerTurn(lua_State * L) {
    const auto index = GameCore::Types::GetIndex(static_cast<GameCore::ResourceTypes>(GameCore::Cache::Lua::Utility::GetTypeHash(L, 2)));
    lua_pushinteger(L, GetInstance(L, 1, true)->GetUnitResourceDemandPerTurn(index));
    return 1;
}

// Linux XP2 RVA 0x2813d20
int32 IPlayerResources::lIsResourceBanned(lua_State * L) {
    const auto index = GameCore::Types::GetIndex(static_cast<GameCore::ResourceTypes>(GameCore::Cache::Lua::Utility::GetTypeHash(L, 2)));
    const bool result = GetInstance(L, 1, true)->IsResourceBanned(index);
    lua_pushboolean(L, result);
    return 1;
}

} // namespace GameCore::Cache::Lua::XP2
