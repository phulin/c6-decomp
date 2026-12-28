#include "Lua/Table.inl"
#include "auto/GameCore/Definition/Building.inl"
#include "auto/GameCore/Definition/Project.inl"
#include "auto/GameCore/Cache/City/Power.inl"
#include "Lua/Table.hpp"
#include "GameCore/CityPower/Reflection/RequiredPowerSource1.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/BuildingTypes.hpp"
#include "GameCore/ProjectTypes.hpp"
#include "GameCore/Definitions/GetBuildingDefinitions.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definitions/GetProjectDefinitions.hpp"
#include "String/BasicT.hpp"
#include "String/Functions.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "Platform/Functions.hpp"
#include "String/Encoding.hpp"
#include "GameCore/Cache/Lua/ICityPower.hpp"
#include "GameCore/Cache/City/Power.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"
#include "au/GameCore/Cache/Lua/ICityPower.cpp.h"

namespace GameCore::Cache::Lua {





// Linux XP2 RVA 0x277c9a0
void ICityPower::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetFreePower, 0, "lGetFreePower", 0);
    lua_setfield(L, t, "GetFreePower");
    hks_pushnamedcclosure(L, lGetFreePowerSources, 0, "lGetFreePowerSources", 0);
    lua_setfield(L, t, "GetFreePowerSources");
    hks_pushnamedcclosure(L, lGetTemporaryPower, 0, "lGetTemporaryPower", 0);
    lua_setfield(L, t, "GetTemporaryPower");
    hks_pushnamedcclosure(L, lGetTemporaryPowerSources, 0, "lGetTemporaryPowerSources", 0);
    lua_setfield(L, t, "GetTemporaryPowerSources");
    hks_pushnamedcclosure(L, lGetRequiredPower, 0, "lGetRequiredPower", 0);
    lua_setfield(L, t, "GetRequiredPower");
    hks_pushnamedcclosure(L, lGetRequiredPowerSources, 0, "lGetRequiredPowerSources", 0);
    lua_setfield(L, t, "GetRequiredPowerSources");
    hks_pushnamedcclosure(L, lGetMissingPower, 0, "lGetMissingPower", 0);
    lua_setfield(L, t, "GetMissingPower");
    hks_pushnamedcclosure(L, lGetGeneratedPowerSources, 0, "lGetGeneratedPowerSources", 0);
    lua_setfield(L, t, "GetGeneratedPowerSources");
    hks_pushnamedcclosure(L, lIsFullyPowered, 0, "lIsFullyPowered", 0);
    lua_setfield(L, t, "IsFullyPowered");
    hks_pushnamedcclosure(L, lIsFullyPoweredByActiveProject, 0, "lIsFullyPoweredByActiveProject", 0);
    lua_setfield(L, t, "IsFullyPoweredByActiveProject");
    hks_pushnamedcclosure(L, lGetPlotsProvidingPower, 0, "lGetPlotsProvidingPower", 0);
    lua_setfield(L, t, "GetPlotsProvidingPower");
    hks_pushnamedcclosure(L, lGetPlotsCoveredByRegionalPower, 0, "lGetPlotsCoveredByRegionalPower", 0);
    lua_setfield(L, t, "GetPlotsCoveredByRegionalPower");
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {













} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x277d930
int32 ICityPower::lGetRequiredPowerSources(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_createtable(L, instance->GetRequiredPowerSources().size(), 0);
    ::Lua::Table table(L, -1);
    auto& requiredPowerSources = instance->GetRequiredPowerSources();
    auto* begin2 = requiredPowerSources.begin();
    auto* end2 = requiredPowerSources.end();
    GameCore::CityPower::Reflection::RequiredPowerSource1 * it2 = const_cast<GameCore::CityPower::Reflection::RequiredPowerSource1 *>(begin2);
    int i2 = 1;
    while (end2 != it2) {
        FixedPointT<8u> fixedPointT(it2->m_xAmount);
        lua_createtable(L, 0, 1);
        ::Lua::Table table2(L, -1);
        auto lookup = Localization::Lookup("LOC_POWER_REQUIREMENT_MISC");
        if (it2->m_eBuildingSource != static_cast<GameCore::BuildingTypes>(-1)) {
            if (it2->m_eProjectSource == static_cast<GameCore::ProjectTypes>(-1)) {
                auto& buildingDefinitions = GameCore::Definitions::GetBuildingDefinitions();
                auto* value = buildingDefinitions.Find(static_cast<unsigned int>(it2->m_eBuildingSource));
                if (value) {
                    if (value->GetName()) lookup = Localization::Lookup(value->GetName());
                }
            }
        } else {
            if (it2->m_eProjectSource != static_cast<GameCore::ProjectTypes>(-1)) {
                auto& projectDefinitions = GameCore::Definitions::GetProjectDefinitions();
                auto* value2 = projectDefinitions.Find(static_cast<unsigned int>(it2->m_eProjectSource));
                if (value2) {
                    if (value2->GetName()) lookup = Localization::Lookup(value2->GetName());
                }
            }
        }
        String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> basicT(lookup.toUTF8());
        table2[basicT.c_str()] = fixedPointT.AsFloat();
        table.SetField<::Lua::Table>(i2, table2);
        lua_pop(L, 1);
        ++it2;
        ++i2;
    }
    return 1;
}

} // namespace GameCore::Cache::Lua
