#include "auto/GameCore/Types/Functions.inl"
#include "Types/Vector.hpp"
#include "Types/Functions.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "GameCore/Player/ResourceSource.hpp"
#include "GameCore/Player/Functions.hpp"
#include "GameCore/Player/ResourceSourceSummary.hpp"
#include "auto/GameCore/HashID.inl"
#include "GameCore/HashID.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Cache/Lua/Utility/Functions.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/ResourceTypes.hpp"
#include "GameCore/Lua/IMapPlot.hpp"
#include "GameCore/Lua/Functions.hpp"
#include "GameCore/Cache/Lua/IPlayerResources.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Player/Resources.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "au/GameCore/Cache/Lua/IPlayerResources.cpp.h"

namespace GameCore::Cache::Lua {





// Linux XP2 RVA 0x27a6df0
void IPlayerResources::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerResources.cpp",
            28, 51, 0) IPlayerResources());
    }
}

// Linux XP2 RVA 0x27a6e70
void IPlayerResources::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetResourceAmount, 0, "lGetResourceAmount", 0);
    lua_setfield(L, t, "GetResourceAmount");
    hks_pushnamedcclosure(L, lHasResource, 0, "lHasResource", 0);
    lua_setfield(L, t, "HasResource");
    hks_pushnamedcclosure(L, lGetExportedResourceAmount, 0, "lGetExportedResourceAmount", 0);
    lua_setfield(L, t, "GetExportedResourceAmount");
    hks_pushnamedcclosure(L, lHasExportedResource, 0, "lHasExportedResource", 0);
    lua_setfield(L, t, "HasExportedResource");
    hks_pushnamedcclosure(L, lGetResourceAllocationCities, 0, "lGetResourceAllocationCities", 0);
    lua_setfield(L, t, "GetResourceAllocationCities");
    hks_pushnamedcclosure(L, lGetCityResourceAllocations, 0, "lGetCityResourceAllocations", 0);
    lua_setfield(L, t, "GetCityResourceAllocations");
    hks_pushnamedcclosure(L, lIsResourceVisible, 0, "lIsResourceVisible", 0);
    lua_setfield(L, t, "IsResourceVisible");
    hks_pushnamedcclosure(L, lIsResourceExtractableAt, 0, "lIsResourceExtractableAt", 0);
    lua_setfield(L, t, "IsResourceExtractableAt");
    hks_pushnamedcclosure(L, lGetResourcesExtractedByCity, 0, "lGetResourcesExtractedByCity", 0);
    lua_setfield(L, t, "GetResourcesExtractedByCity");
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {



} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a70d0
int32 IPlayerResources::lGetExportedResourceAmount(lua_State * L) {
    GameCore::HashID hashID(GameCore::Cache::Lua::Utility::GetTypeHash(L, 2));
    auto* instance = GetInstance(L, 1, true);
    lua_pushinteger(L, instance->GetExportedResourceAmount(GameCore::Types::GetIndex(static_cast<GameCore::ResourceTypes>(hashID.ID))));
    return 1;
}

// Linux XP2 RVA 0x27a7010
int32 IPlayerResources::lGetResourceAmount(lua_State * L) {
    GameCore::HashID hashID(GameCore::Cache::Lua::Utility::GetTypeHash(L, 2));
    auto* instance = GetInstance(L, 1, true);
    lua_pushinteger(L, instance->GetResourceAmount(GameCore::Types::GetIndex(static_cast<GameCore::ResourceTypes>(hashID.ID))));
    return 1;
}

// Linux XP2 RVA 0x27a7130
int32 IPlayerResources::lHasExportedResource(lua_State * L) {
    GameCore::HashID hashID(GameCore::Cache::Lua::Utility::GetTypeHash(L, 2));
    auto* instance = GetInstance(L, 1, true);
    lua_pushboolean(L, instance->HasExportedResource(GameCore::Types::GetIndex(static_cast<GameCore::ResourceTypes>(hashID.ID))));
    return 1;
}

// Linux XP2 RVA 0x27a7070
int32 IPlayerResources::lHasResource(lua_State * L) {
    GameCore::HashID hashID(GameCore::Cache::Lua::Utility::GetTypeHash(L, 2));
    auto* instance = GetInstance(L, 1, true);
    lua_pushboolean(L, instance->HasResource(GameCore::Types::GetIndex(static_cast<GameCore::ResourceTypes>(hashID.ID))));
    return 1;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a72d0
int32 IPlayerResources::lGetCityResourceAllocations(lua_State * L) {
    const auto value = lua_tointeger(L, 2);
    ::Types::Vector<GameCore::ResourceTypes, ::Types::LinearAlloc::Default<1u, 0u> > vector;
    auto* instance = GetInstance(L, 1, true);
    instance->GetCityResourceAllocations(value, vector);
    lua_createtable(L, vector.size(), 0);
    auto* begin2 = vector.begin();
    auto* end2 = vector.end();
    GameCore::ResourceTypes * it2 = begin2;
    int i2 = 1;
    while (end2 != it2) {
        lua_createtable(L, 0, 2);
        lua_pushinteger(L, static_cast<int>(*it2));
        lua_setfield(L, -2, "Resource");
        lua_pushinteger(L, 1);
        lua_setfield(L, -2, "AllocationAmount");
        lua_rawseti(L, -2, i2);
        ++it2;
        ++i2;
    }
    return 1;
}

// Linux XP2 RVA 0x27a7190
int32 IPlayerResources::lGetResourceAllocationCities(lua_State * L) {
    GameCore::HashID hashID(GameCore::Cache::Lua::Utility::GetTypeHash(L, 2));
    ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1u, 0u> > vector;
    auto* instance = GetInstance(L, 1, true);
    instance->GetResourceAllocationCities(GameCore::Types::GetIndex(static_cast<GameCore::ResourceTypes>(hashID.ID)), vector);
    lua_createtable(L, vector.size(), 0);
    auto* begin2 = vector.begin();
    auto* end2 = vector.end();
    unsigned int * it2 = begin2;
    int i2 = 1;
    while (end2 != it2) {
        lua_createtable(L, 0, 2);
        lua_pushinteger(L, *it2);
        lua_setfield(L, -2, "CityID");
        lua_pushinteger(L, 1);
        lua_setfield(L, -2, "AllocationAmount");
        lua_rawseti(L, -2, i2);
        ++it2;
        ++i2;
    }
    return 1;
}

// Linux XP2 RVA 0x27a7450
int32 IPlayerResources::lGetResourcesExtractedByCity(lua_State * L) {
    const auto value = lua_tointeger(L, 2);
    if (luaL_optinteger(L, 3, -1332293475) == -1332293475) {
        ::Types::Vector<GameCore::Player::ResourceSource, ::Types::LinearAlloc::Default<1u, 0u> > vector;
        auto* instance = GetInstance(L, 1, true);
        instance->GetResourcesExtractedByCity(value, vector);
        if (vector.size() != 0) {
            lua_createtable(L, vector.size(), 0);
            auto* begin2 = vector.begin();
            auto* end2 = vector.end();
            GameCore::Player::ResourceSource * it2 = begin2;
            int i2 = 1;
            while (it2 != end2) {
                lua_createtable(L, 0, 4);
                lua_pushinteger(L, static_cast<int>(it2->m_eResource));
                lua_setfield(L, -2, "ResourceType");
                lua_pushinteger(L, it2->m_iResourceAmount);
                lua_setfield(L, -2, "Amount");
                lua_pushinteger(L, it2->m_uiPlotIndex);
                lua_setfield(L, -2, "PlotIndex");
                lua_pushboolean(L, it2->m_bPillaged);
                lua_setfield(L, -2, "IsPillaged");
                lua_rawseti(L, -2, i2);
                ++it2;
                ++i2;
            }
            return 1;
        }
        return 0;
    }
    ::Types::Vector<GameCore::Player::ResourceSourceSummary, ::Types::LinearAlloc::Default<1u, 0u> > vector2;
    auto* instance2 = GetInstance(L, 1, true);
    instance2->GetResourcesExtractedByCity(value, vector2);
    if (vector2.size() != 0) {
        lua_createtable(L, vector2.size(), 0);
        auto* begin3 = vector2.begin();
        auto* end3 = vector2.end();
        GameCore::Player::ResourceSourceSummary * it3 = begin3;
        int i3 = 1;
        while (it3 != end3) {
            lua_createtable(L, 0, 3);
            lua_pushinteger(L, static_cast<int>(it3->m_eResource));
            lua_setfield(L, -2, "ResourceType");
            lua_pushinteger(L, it3->m_iResourceAmount);
            lua_setfield(L, -2, "Amount");
            lua_pushboolean(L, it3->m_bAnyPillaged);
            lua_setfield(L, -2, "AreAnyPillaged");
            lua_rawseti(L, -2, i3);
            ++it3;
            ++i3;
        }
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x27a7400
int32 IPlayerResources::lIsResourceExtractableAt(lua_State * L) {
    auto* instance = GameCore::Lua::IMapPlot::GetInstance(L, 2, true);
    auto* instance2 = GetInstance(L, 1, true);
    lua_pushboolean(L, instance2->IsResourceExtractableAt((const GameCore::Cache::Map::Plot::Instance *)(instance)));
    return 1;
}

} // namespace GameCore::Cache::Lua
