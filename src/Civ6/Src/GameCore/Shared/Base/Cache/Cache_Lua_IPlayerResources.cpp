#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Types/Types_GUID.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCoreTypes_Conversion.h"

#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapPlot.h"

#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerResources.h"

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Resources.h"

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"

#include "CivTech/SDKSources/HavokScript/source/lua.h"

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"

#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"

#include "CivTech/Libs/Types/Types_Array.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a6df0
void IPlayerResources::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_GAME_FILE(R"(Shared\Base\Cache\Cache_Lua_IPlayerResources.cpp)", "Shared/Base/Cache/Cache_Lua_IPlayerResources.cpp"),
            28, 51, 0) IPlayerResources());
    }
}

// Linux XP2 RVA 0x27a6e60
void IPlayerResources::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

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

// Linux XP2 RVA 0x27a7010
int32 IPlayerResources::lGetResourceAmount(lua_State * L) {
    const auto index = GameCore::Types::GetIndex(static_cast<GameCore::ResourceTypes>(GameCore::Cache::Lua::Utility::GetTypeHash(L, 2)));
    lua_pushinteger(L, GetInstance(L, 1, true)->GetResourceAmount(index));
    return 1;
}

// Linux XP2 RVA 0x27a7070
int32 IPlayerResources::lHasResource(lua_State * L) {
    const auto index = GameCore::Types::GetIndex(static_cast<GameCore::ResourceTypes>(GameCore::Cache::Lua::Utility::GetTypeHash(L, 2)));
    const bool result = GetInstance(L, 1, true)->HasResource(index);
    lua_pushboolean(L, result);
    return 1;
}

// Linux XP2 RVA 0x27a70d0
int32 IPlayerResources::lGetExportedResourceAmount(lua_State * L) {
    const auto index = GameCore::Types::GetIndex(static_cast<GameCore::ResourceTypes>(GameCore::Cache::Lua::Utility::GetTypeHash(L, 2)));
    lua_pushinteger(L, GetInstance(L, 1, true)->GetExportedResourceAmount(index));
    return 1;
}

// Linux XP2 RVA 0x27a7130
int32 IPlayerResources::lHasExportedResource(lua_State * L) {
    const auto index = GameCore::Types::GetIndex(static_cast<GameCore::ResourceTypes>(GameCore::Cache::Lua::Utility::GetTypeHash(L, 2)));
    const bool result = GetInstance(L, 1, true)->HasExportedResource(index);
    lua_pushboolean(L, result);
    return 1;
}

// Linux XP2 RVA 0x27a7190
int32 IPlayerResources::lGetResourceAllocationCities(lua_State * L) {
    GameCore::HashID hashID(GameCore::Cache::Lua::Utility::GetTypeHash(L, 2));
    ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1u, 0u> > vector;
    auto* instance = GetInstance(L, 1, true);
    instance->GetResourceAllocationCities(GameCore::Types::GetIndex(static_cast<GameCore::ResourceTypes>(hashID.ID)), vector);
    lua_createtable(L, vector.size(), 0);
    int i2 = 1;
    for (auto& value : vector) {
        lua_createtable(L, 0, 2);
        lua_pushinteger(L, value);
        lua_setfield(L, -2, "CityID");
        lua_pushinteger(L, 1);
        lua_setfield(L, -2, "AllocationAmount");
        lua_rawseti(L, -2, i2);
        ++i2;
    }
    return 1;
}

// Linux XP2 RVA 0x27a72d0
int32 IPlayerResources::lGetCityResourceAllocations(lua_State * L) {
    const auto value = lua_tointeger(L, 2);
    ::Types::Vector<GameCore::ResourceTypes, ::Types::LinearAlloc::Default<1u, 0u> > vector;
    auto* instance = GetInstance(L, 1, true);
    instance->GetCityResourceAllocations(value, vector);
    lua_createtable(L, vector.size(), 0);
    int i2 = 1;
    for (auto& value : vector) {
        lua_createtable(L, 0, 2);
        lua_pushinteger(L, static_cast<int>(value));
        lua_setfield(L, -2, "Resource");
        lua_pushinteger(L, 1);
        lua_setfield(L, -2, "AllocationAmount");
        lua_rawseti(L, -2, i2);
        ++i2;
    }
    return 1;
}

// Linux XP2 RVA 0x27a7400
int32 IPlayerResources::lIsResourceExtractableAt(lua_State * L) {
    auto* instance = GameCore::Lua::IMapPlot::GetInstance(L, 2, true);
    const bool extractable = GetInstance(L, 1, true)->IsResourceExtractableAt((const GameCore::Cache::Map::Plot::Instance *)(instance));
    lua_pushboolean(L, extractable);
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
            int i2 = 1;
            for (auto& value : vector) {
                lua_createtable(L, 0, 4);
                lua_pushinteger(L, static_cast<int>(value.m_eResource));
                lua_setfield(L, -2, "ResourceType");
                lua_pushinteger(L, value.m_iResourceAmount);
                lua_setfield(L, -2, "Amount");
                lua_pushinteger(L, value.m_uiPlotIndex);
                lua_setfield(L, -2, "PlotIndex");
                lua_pushboolean(L, value.m_bPillaged);
                lua_setfield(L, -2, "IsPillaged");
                lua_rawseti(L, -2, i2);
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
        int i3 = 1;
        for (auto& value : vector2) {
            lua_createtable(L, 0, 3);
            lua_pushinteger(L, static_cast<int>(value.m_eResource));
            lua_setfield(L, -2, "ResourceType");
            lua_pushinteger(L, value.m_iResourceAmount);
            lua_setfield(L, -2, "Amount");
            lua_pushboolean(L, value.m_bAnyPillaged);
            lua_setfield(L, -2, "AreAnyPillaged");
            lua_rawseti(L, -2, i3);
            ++i3;
        }
        return 1;
    }
    return 0;
}

} // namespace GameCore::Cache::Lua
