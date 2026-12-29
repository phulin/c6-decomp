#include "Reconstruction/src/Localization/Functions.hpp"
#include "CivTech/Libs/Lua/Lua_Types.parts/Table.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/Project.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Power.inl"
#include "CivTech/Libs/Lua/Lua_Types.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_CityPower_Reflection.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Definitions/GetBuildingDefinitions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/GetProjectDefinitions.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "Reconstruction/inc/Platform/Functions.hpp"
#include "CivTech/Libs/String/Common/String_Encoding.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Lua_ICityPower.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Power.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"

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

// Linux XP2 RVA 0x277d930
int32 ICityPower::lGetRequiredPowerSources(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_createtable(L, instance->GetRequiredPowerSources().size(), 0);
    ::Lua::Table table(L, -1);
    auto& requiredPowerSources = instance->GetRequiredPowerSources();
    int i2 = 1;
    for (auto& element : requiredPowerSources) {
        FixedPointT<8u> fixedPointT(element.m_xAmount);
        lua_createtable(L, 0, 1);
        ::Lua::Table table2(L, -1);
        auto lookup = Localization::Lookup("LOC_POWER_REQUIREMENT_MISC");
        if (element.m_eBuildingSource != static_cast<GameCore::BuildingTypes>(-1)) {
            if (element.m_eProjectSource == static_cast<GameCore::ProjectTypes>(-1)) {
                auto& buildingDefinitions = GameCore::Definitions::GetBuildingDefinitions();
                auto* value = buildingDefinitions.Find(static_cast<unsigned int>(element.m_eBuildingSource));
                if (value) {
                    if (value->GetName()) lookup = Localization::Lookup(value->GetName());
                }
            }
        } else {
            if (element.m_eProjectSource != static_cast<GameCore::ProjectTypes>(-1)) {
                auto& projectDefinitions = GameCore::Definitions::GetProjectDefinitions();
                auto* value2 = projectDefinitions.Find(static_cast<unsigned int>(element.m_eProjectSource));
                if (value2) {
                    if (value2->GetName()) lookup = Localization::Lookup(value2->GetName());
                }
            }
        }
        String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> basicT(lookup.toUTF8());
        table2[basicT.c_str()] = fixedPointT.AsFloat();
        table.SetField<::Lua::Table>(i2, table2);
        lua_pop(L, 1);
        ++i2;
    }
    return 1;
}

} // namespace GameCore::Cache::Lua

#ifdef _MSC_VER
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_District_Instance.h"
#include "Reconstruction/inc/GameCore/Cache/Context/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
namespace GameCore::Cache::Lua {

static void PushPowerSource(lua_State* L, int index, Localization::String& name, FixedPoint value) {
    lua_createtable(L, 0, 1);
    lua_pushnumber(L, value.AsFloat());
    lua_setfield(L, -2, name.toUTF8());
    lua_rawseti(L, -2, index);
}

int32 ICityPower::lGetFreePowerSources(lua_State* L) {
    auto* power = GetInstance(L, 1, true);
    lua_createtable(L, 6, 0);
    int index = 1;
    if (power->IsFullyPoweredByActiveProject()) {
        auto label = Localization::Lookup("LOC_POWER_TEMPORARY_ACTIVE_PROJECT_SOURCE_ENTRY");
        auto amount = power->GetRequiredPower();
        PushPowerSource(L, index++, label, amount > FixedPoint(0) ? amount : FixedPoint(0));
    }
    const char* keys[] = {"LOC_FREE_POWER_SOURCE_GEOTHERMAL", "LOC_FREE_POWER_SOURCE_SOLAR",
                          "LOC_FREE_POWER_SOURCE_WATER", "LOC_FREE_POWER_SOURCE_WIND",
                          "LOC_FREE_POWER_SOURCE_MISC"};
    for (int i = 0; i < 5; ++i) {
        auto amount = power->CountFreePowerBySource(FreePowerSourceTypes(i));
        if (amount > FixedPoint(0)) {
            auto name = Localization::Lookup(keys[i]);
            if (i == 4) PushPowerSource(L, index++, name, amount);
            else {
                auto label = Localization::Lookup("LOC_POWER_FREE_SOURCE_ENTRY");
                label << name;
                PushPowerSource(L, index++, label, amount);
            }
        }
    }
    return 1;
}

static void PushCityPower(lua_State* L, int& index, const City::Power& power, const char* key,
                          ResourceTypes source, const GameCore::Player::CityID& id, FixedPoint amount) {
    auto* resource = Definitions::GetResourceDefinitions().Find(static_cast<unsigned>(source));
    auto* other = City::Manager::GetCity(id);
    if (resource && other) {
        auto label = Localization::Lookup(key);
        label << (power.GetCity() ? power.GetCity()->GetName() : "") << resource->GetTypeName() << other->GetName();
        PushPowerSource(L, index++, label, amount);
    }
}

int32 ICityPower::lGetGeneratedPowerSources(lua_State* L) {
    auto* power = GetInstance(L, 1, true);
    const auto& sources = power->GetGeneratedPowerSources();
    lua_createtable(L, sources.size(), 0);
    int index = 1;
    for (const auto& s : sources)
        PushCityPower(L, index, *power, "LOC_POWER_GENERATED_SOURCE_ENTRY", s.m_eSource, s.m_kToCity, s.m_xAmount);
    return 1;
}

int32 ICityPower::lGetTemporaryPowerSources(lua_State* L) {
    auto* power = GetInstance(L, 1, true);
    const auto& sources = power->GetTemporaryPowerSources();
    lua_createtable(L, sources.size(), 0);
    int index = 1;
    for (const auto& s : sources)
        PushCityPower(L, index, *power, "LOC_POWER_TEMPORARY_SOURCE_ENTRY", s.m_eSource, s.m_kFromCity, s.m_xAmount);
    return 1;
}

int32 ICityPower::lGetPlotsProvidingPower(lua_State* L) {
    auto* power = GetInstance(L, 1, true);
    eastl::fixed_vector<GameCore::CityPower::Reflection::FreePowerSource1, 5> freePlots;
    eastl::fixed_vector<GameCore::CityPower::Reflection::GeneratedPowerSource1, 1> generated;
    power->CountFreePowerByPlots(freePlots);
    power->CountGeneratedPowerByPlots(generated);
    const auto& map = Context::GetMap();
    lua_createtable(L, 0, freePlots.size() + generated.size());
    auto addFree = [&](const PlotCoord& plot, FixedPoint amount) {
        auto label = Localization::Lookup("LOC_POWER_FREE_SOURCE_ON_PLOT");
        label << amount.AsInt();
        lua_pushstring(L, label.toUTF8());
        lua_rawseti(L, -2, map.GetPlotIndex(plot));
    };
    bool project = power->GetCity() && power->IsFullyPoweredByActiveProject();
    auto extra = power->GetRequiredPower();
    if (extra < FixedPoint(0)) extra = FixedPoint(0);
    for (const auto& s : freePlots) {
        if (!s.m_kLocation.IsValid() || s.m_xAmount <= FixedPoint(0)) continue;
        auto amount = s.m_xAmount;
        if (project && power->GetCity()->GetLocation() == s.m_kLocation) {
            amount += extra;
            project = false;
        }
        addFree(s.m_kLocation, amount);
    }
    if (project) addFree(power->GetCity()->GetLocation(), extra);
    for (const auto& s : generated) {
        if (!s.m_kLocation.IsValid() || s.m_xAmount <= FixedPoint(0)) continue;
        auto* resource = Definitions::GetResourceDefinitions().Find(static_cast<unsigned>(s.m_eSource));
        if (!resource) continue;
        String::Basic icon("[ICON_");
        icon.Append(resource->GetTypeName());
        icon.Append("]");
        auto label = Localization::Lookup("LOC_POWER_GENERATED_SOURCE_ON_PLOT");
        label << s.m_xSourceConsumed.AsInt() << icon.c_str() << s.m_xAmount.AsInt();
        lua_pushstring(L, label.toUTF8());
        lua_rawseti(L, -2, map.GetPlotIndex(s.m_kLocation));
    }
    return 1;
}

struct MarkRegionalPower {
    lua_State* L;

    void operator()(const GameCore::Map::Plot::Instance* plot) const {
        lua_pushboolean(L, true);
        lua_rawseti(L, -2, plot->GetIndex());
    }
};

int32 ICityPower::lGetPlotsCoveredByRegionalPower(lua_State* L) {
    auto* power = GetInstance(L, 1, true);
    lua_createtable(L, 0, 0);
    const auto& map = Context::GetMap();
    if (!power || !power->GetCity()) return 1;
    auto* city = power->GetCity();
    const auto& buildings = city->GetBuildings();
    for (const auto* xp2 : Definitions::GetBuilding_XP2Definitions()) {
        if (!xp2 || !xp2->GetResourceTypeConvertedToPowerReference()) continue;
        const auto* def = Definitions::GetBuildingDefinitions().Find(xp2->GetBuildingTypeHash());
        if (!def || def->GetRegionalRange() <= 0) continue;
        auto type = BuildingTypes(def->GetCollectionIndex());
        if (!buildings.HasBuilding(type) || buildings.IsPillaged(type)) continue;
        int index = buildings.GetBuildingLocation(type);
        auto* district = city->GetDistricts().GetDistrictAt(index);
        if (!district) continue;
        int range = def->GetRegionalRange() + district->GetExtraRegionalRange();
        auto* center = map.GetPlot(index);
        if (range > 0 && center) {
            map.IterateNeighbors(center, range, MarkRegionalPower{L});
        }
    }
    return 1;
}

} // namespace GameCore::Cache::Lua
#endif

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x277e6b0
void ICityPower::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
