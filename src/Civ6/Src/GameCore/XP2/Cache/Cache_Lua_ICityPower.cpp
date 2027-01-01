#include <EASTL/fixed_vector.h>

#include "CivTech/Libs/Localization/include/Localization.h"

#include "CivTech/Libs/Lua/Lua_Types.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Power.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_CityPower_Reflection.h"

#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/String/Common/String_Base.h"

#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"

#include "CivTech/Libs/Platform/Common/Platform_Assert.h"

#include "CivTech/Libs/Platform/Common/Platform_dprintf.h"

#include "CivTech/Libs/String/Common/String_Encoding.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Lua_ICityPower.h"

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"

#include "CivTech/SDKSources/HavokScript/source/lua.h"

#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "CivTech/Libs/Types/Types_BaseMath.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Manager.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Buildings.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Districts.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_District_Instance.h"

#include "Civ6/Src/GameCore/Core/Cache/Cache_Context_Instance.h"

#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"

#include "Civ6/Src/GameCore/Core/Cache/Cache_Plot_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"

#include <utility>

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

// Linux XP2 RVA 0x277cbc0
int32 ICityPower::lGetFreePowerSources(lua_State* L) {
    Cache::City::Power* pkInstance = GetInstance(L, 1, true);
    lua_createtable(L, 6, 0);
    ::Lua::Table returnTable(L, -1);
    int iCurrentLuaTableIndex = 1;

    if (pkInstance->IsFullyPoweredByActiveProject()) {
        FixedPoint xAmount = pkInstance->GetRequiredPower() > FixedPoint(0) ? pkInstance->GetRequiredPower() : FixedPoint(0);
        lua_createtable(L, 0, 1);
        ::Lua::Table innerTable(L, -1);
        Localization::String s = Localization::Lookup("LOC_POWER_TEMPORARY_ACTIVE_PROJECT_SOURCE_ENTRY");
        String::Basic sText(s.toUTF8());
        innerTable[sText.c_str()] = xAmount.AsFloat();
        returnTable.SetField(iCurrentLuaTableIndex++, innerTable);
        lua_pop(L, 1);
    }

    FixedPoint xAmount = pkInstance->CountFreePowerBySource(static_cast<FreePowerSourceTypes>(0));
    if (xAmount > FixedPoint(0)) {
        lua_createtable(L, 0, 1);
        ::Lua::Table innerTable(L, -1);
        Localization::String s = Localization::Lookup("LOC_POWER_FREE_SOURCE_ENTRY");
        s << Localization::Lookup("LOC_FREE_POWER_SOURCE_GEOTHERMAL");
        String::Basic sText(s.toUTF8());
        innerTable[sText.c_str()] = xAmount.AsFloat();
        returnTable.SetField(iCurrentLuaTableIndex++, innerTable);
        lua_pop(L, 1);
    }

    xAmount = pkInstance->CountFreePowerBySource(static_cast<FreePowerSourceTypes>(1));
    if (xAmount > FixedPoint(0)) {
        lua_createtable(L, 0, 1);
        ::Lua::Table innerTable(L, -1);
        Localization::String s = Localization::Lookup("LOC_POWER_FREE_SOURCE_ENTRY");
        s << Localization::Lookup("LOC_FREE_POWER_SOURCE_SOLAR");
        String::Basic sText(s.toUTF8());
        innerTable[sText.c_str()] = xAmount.AsFloat();
        returnTable.SetField(iCurrentLuaTableIndex++, innerTable);
        lua_pop(L, 1);
    }

    xAmount = pkInstance->CountFreePowerBySource(static_cast<FreePowerSourceTypes>(2));
    if (xAmount > FixedPoint(0)) {
        lua_createtable(L, 0, 1);
        ::Lua::Table innerTable(L, -1);
        Localization::String s = Localization::Lookup("LOC_POWER_FREE_SOURCE_ENTRY");
        s << Localization::Lookup("LOC_FREE_POWER_SOURCE_WATER");
        String::Basic sText(s.toUTF8());
        innerTable[sText.c_str()] = xAmount.AsFloat();
        returnTable.SetField(iCurrentLuaTableIndex++, innerTable);
        lua_pop(L, 1);
    }

    xAmount = pkInstance->CountFreePowerBySource(static_cast<FreePowerSourceTypes>(3));
    if (xAmount > FixedPoint(0)) {
        lua_createtable(L, 0, 1);
        ::Lua::Table innerTable(L, -1);
        Localization::String s = Localization::Lookup("LOC_POWER_FREE_SOURCE_ENTRY");
        s << Localization::Lookup("LOC_FREE_POWER_SOURCE_WIND");
        String::Basic sText(s.toUTF8());
        innerTable[sText.c_str()] = xAmount.AsFloat();
        returnTable.SetField(iCurrentLuaTableIndex++, innerTable);
        lua_pop(L, 1);
    }

    xAmount = pkInstance->CountFreePowerBySource(static_cast<FreePowerSourceTypes>(4));
    if (xAmount > FixedPoint(0)) {
        lua_createtable(L, 0, 1);
        ::Lua::Table innerTable(L, -1);
        Localization::String s = Localization::Lookup("LOC_FREE_POWER_SOURCE_MISC");
        String::Basic sText(s.toUTF8());
        innerTable[sText.c_str()] = xAmount.AsFloat();
        returnTable.SetField(iCurrentLuaTableIndex++, innerTable);
        lua_pop(L, 1);
    }

    return 1;
}

// Linux XP2 RVA 0x277dc60
int32 ICityPower::lGetGeneratedPowerSources(lua_State* L) {
    Cache::City::Power* pkInstance = GetInstance(L, 1, true);
    lua_createtable(L, pkInstance->GetGeneratedPowerSources().size(), 0);
    ::Lua::Table returnTable(L, -1);
    int iCurrentLuaTableIndex = 1;

    for (const GameCore::CityPower::Reflection::GeneratedPowerSource1& kGeneratedPowerSource : pkInstance->GetGeneratedPowerSources()) {
        FixedPoint xAmount = kGeneratedPowerSource.m_xAmount;
        lua_createtable(L, 0, 1);
        ::Lua::Table innerTable(L, -1);
        const Definition::Resource* const pkResourceInfo =
            Definitions::GetResourceDefinitions().Find(static_cast<uint>(kGeneratedPowerSource.m_eSource));
        if (!pkResourceInfo) continue;
        const Cache::City::Instance* const pkToCity = Cache::City::Manager::GetCity(kGeneratedPowerSource.m_kToCity);
        if (!pkToCity) continue;
        Localization::String s = Localization::Lookup("LOC_POWER_GENERATED_SOURCE_ENTRY");
        s << (pkInstance->GetCity() ? pkInstance->GetCity()->GetName() : "");
        s << pkResourceInfo->GetTypeName();
        s << pkToCity->GetName();
        String::Basic sText(s.toUTF8());
        innerTable[sText.c_str()] = xAmount.AsFloat();
        returnTable.SetField(iCurrentLuaTableIndex++, innerTable);
        lua_pop(L, 1);
    }

    return 1;
}

// Linux XP2 RVA 0x277d650
int32 ICityPower::lGetTemporaryPowerSources(lua_State* L) {
    Cache::City::Power* pkInstance = GetInstance(L, 1, true);
    lua_createtable(L, pkInstance->GetTemporaryPowerSources().size(), 0);
    ::Lua::Table returnTable(L, -1);
    int iCurrentLuaTableIndex = 1;

    for (const GameCore::CityPower::Reflection::TemporaryPowerSource1& kTemporaryPowerSource : pkInstance->GetTemporaryPowerSources()) {
        FixedPoint xAmount = kTemporaryPowerSource.m_xAmount;
        lua_createtable(L, 0, 1);
        ::Lua::Table innerTable(L, -1);
        const Definition::Resource* const pkResourceInfo =
            Definitions::GetResourceDefinitions().Find(static_cast<uint>(kTemporaryPowerSource.m_eSource));
        if (!pkResourceInfo) continue;
        const Cache::City::Instance* const pkFromCity = Cache::City::Manager::GetCity(kTemporaryPowerSource.m_kFromCity);
        if (!pkFromCity) continue;
        Localization::String s = Localization::Lookup("LOC_POWER_TEMPORARY_SOURCE_ENTRY");
        s << (pkInstance->GetCity() ? pkInstance->GetCity()->GetName() : "");
        s << pkResourceInfo->GetTypeName();
        s << pkFromCity->GetName();
        String::Basic sText(s.toUTF8());
        innerTable[sText.c_str()] = xAmount.AsFloat();
        returnTable.SetField(iCurrentLuaTableIndex++, innerTable);
        lua_pop(L, 1);
    }

    return 1;
}

// Linux XP2 RVA 0x277df40
int32 ICityPower::lGetPlotsProvidingPower(lua_State* L) {
    Cache::City::Power* pkInstance = GetInstance(L, 1, true);
    uint uiPlots = 0;
    Cache::City::Power::FreePowerSourceFixedList vFreePowerPlots;
    Cache::City::Power::GeneratedPowerSourceFixedList vGeneratedPowerPlots;
    uiPlots += pkInstance->CountFreePowerByPlots(vFreePowerPlots);
    uiPlots += pkInstance->CountGeneratedPowerByPlots(vGeneratedPowerPlots);
    lua_createtable(L, 0, uiPlots);
    ::Lua::Table returnTable(L, -1);
    const Cache::Map::Instance& kMap = Context::GetMap();

    // Power from the active project is shown on the city center.
    bool bFoundCityCenter = false;
    for (const GameCore::CityPower::Reflection::FreePowerSource1& kFreePowerPlot : vFreePowerPlots) {
        if (!kFreePowerPlot.m_kLocation.IsValid() || kFreePowerPlot.m_xAmount <= FixedPoint(0)) continue;
        int iPlotIndex = kMap.GetPlotIndex(kFreePowerPlot.m_kLocation);
        FixedPoint xAmount = kFreePowerPlot.m_xAmount;
        if (!bFoundCityCenter && pkInstance->GetCity() && pkInstance->IsFullyPoweredByActiveProject() &&
            pkInstance->GetCity()->GetLocation() == kFreePowerPlot.m_kLocation) {
            bFoundCityCenter = true;
            xAmount += pkInstance->GetRequiredPower() > FixedPoint(0) ? pkInstance->GetRequiredPower() : FixedPoint(0);
        }
        Localization::String s = Localization::Lookup("LOC_POWER_FREE_SOURCE_ON_PLOT");
        s << xAmount.AsInt();
        returnTable.SetField(iPlotIndex, s.toUTF8());
    }

    if (!bFoundCityCenter && pkInstance->GetCity() && pkInstance->IsFullyPoweredByActiveProject()) {
        int iPlotIndex = kMap.GetPlotIndex(pkInstance->GetCity()->GetLocation());
        FixedPoint xAmount = pkInstance->GetRequiredPower() > FixedPoint(0) ? pkInstance->GetRequiredPower() : FixedPoint(0);
        Localization::String s = Localization::Lookup("LOC_POWER_FREE_SOURCE_ON_PLOT");
        s << xAmount.AsInt();
        returnTable.SetField(iPlotIndex, s.toUTF8());
    }

    for (const GameCore::CityPower::Reflection::GeneratedPowerSource1& kGeneratedPowerPlot : vGeneratedPowerPlots) {
        if (!kGeneratedPowerPlot.m_kLocation.IsValid() || kGeneratedPowerPlot.m_xAmount <= FixedPoint(0)) continue;
        int iPlotIndex = kMap.GetPlotIndex(kGeneratedPowerPlot.m_kLocation);
        const Definition::Resource* const pkResourceInfo =
            Definitions::GetResourceDefinitions().Find(static_cast<uint>(kGeneratedPowerPlot.m_eSource));
        if (!pkResourceInfo) continue;
        String::Basic resourceIcon("[ICON_");
        resourceIcon.Append(pkResourceInfo->GetTypeName());
        resourceIcon.AppendLiteral("]");
        Localization::String s = Localization::Lookup("LOC_POWER_GENERATED_SOURCE_ON_PLOT");
        s << kGeneratedPowerPlot.m_xSourceConsumed.AsInt();
        s << resourceIcon.c_str();
        s << kGeneratedPowerPlot.m_xAmount.AsInt();
        returnTable.SetField(iPlotIndex, s.toUTF8());
    }

    return 1;
}

// Linux XP2 RVA 0x277e480
int32 ICityPower::lGetPlotsCoveredByRegionalPower(lua_State* L) {
    Cache::City::Power* pkInstance = GetInstance(L, 1, true);
    lua_createtable(L, 0, 0);
    ::Lua::Table returnTable(L, -1);
    const Cache::Map::Instance& kMap = Context::GetMap();
    if (pkInstance && pkInstance->GetCity()) {
        for (Definition::Building_XP2* const pkBuildingXP2Info : Definitions::GetBuilding_XP2Definitions()) {
            if (pkBuildingXP2Info && pkBuildingXP2Info->GetResourceTypeConvertedToPowerReference() != nullptr) {
                const Definition::Building* const pkBuildingInfo =
                    Definitions::GetBuildingDefinitions().Find(pkBuildingXP2Info->GetBuildingTypeHash());
                if (pkBuildingInfo && pkBuildingInfo->GetRegionalRange() > 0) {
                    BuildingTypes eRegionalPowerBuilding = static_cast<BuildingTypes>(pkBuildingInfo->GetCollectionIndex());
                    if (pkInstance->GetCity()->GetBuildings().HasBuilding(eRegionalPowerBuilding) &&
                        !pkInstance->GetCity()->GetBuildings().IsPillaged(eRegionalPowerBuilding)) {
                        int iBuildingPlotIndex =
                            pkInstance->GetCity()->GetBuildings().GetBuildingLocation(eRegionalPowerBuilding);
                        int iRegionalRange = pkBuildingInfo->GetRegionalRange();

                        const Cache::District::Instance* const pkDistrict =
                            pkInstance->GetCity()->GetDistricts().GetDistrictAt(iBuildingPlotIndex);
                        if (!pkDistrict) continue;
                        iRegionalRange += pkDistrict->GetExtraRegionalRange();

                        if (iRegionalRange > 0) {
                            const auto* const pkBuildingPlot = kMap.GetPlot(iBuildingPlotIndex);
                            if (pkBuildingPlot) {
                                kMap.IterateNeighbors(pkBuildingPlot, iRegionalRange,
                                    [&returnTable](const GameCore::Map::Plot::Instance* pkPlot) {
                                        if (pkPlot) {
                                            returnTable.SetField(pkPlot->GetIndex(), true);
                                        }
                                    });
                            }
                        }
                    }
                }
            }
        }
    }

    return 1;
}

// Linux XP2 RVA 0x277e6b0
void ICityPower::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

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
        if (element.m_eBuildingSource != static_cast<GameCore::BuildingTypes>(-1) && element.m_eProjectSource == static_cast<GameCore::ProjectTypes>(-1)) {
            {
                auto* value = GameCore::Definitions::GetBuildingDefinitions().Find(static_cast<unsigned int>(element.m_eBuildingSource));
                if (value) {
                    if (value->GetName()) lookup = Localization::Lookup(value->GetName());
                }
            }
        } else if (element.m_eBuildingSource == static_cast<GameCore::BuildingTypes>(-1) && element.m_eProjectSource != static_cast<GameCore::ProjectTypes>(-1)) {
            {
                auto* value2 = GameCore::Definitions::GetProjectDefinitions().Find(static_cast<unsigned int>(element.m_eProjectSource));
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

// Linux XP2 RVA 0x277e9e0
template Localization::String& operator<<(Localization::String&, char*);
