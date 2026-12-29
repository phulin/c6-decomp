#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/City_Utility.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Reconstruction/inc/GameCore/City/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_ICityBuildings.h"
#include "Reconstruction/inc/GameCore/Lua/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_ICityDistricts.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_ICityGrowth.h"
#include "Reconstruction/inc/Lua/Details/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapPlot.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_ICity.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_ICityBuildQueue.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_ICityCitizens.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_ICityReligion.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/src/GameCore/Interfaces/IScriptSystem1.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierSystem.h"
#include "Reconstruction/inc/GameEffects/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Modifier.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_FactoryRepository.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_DatabaseUtility.h"
#include "Reconstruction/auto/GameEffects/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_MetaDataProvider.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierLibrary.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TextProvider.h"
#include <string>

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ca1460
void ICity::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2ca13f0
void ICity::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_BASE_LUA("Lua_ICity.cpp"),
            47, 51, 0) ICity());
    }
}

// Linux XP2 RVA 0x2ca1470
void ICity::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetID, 0, "lGetID", 0);
    lua_setfield(L, t, "GetID");
    hks_pushnamedcclosure(L, lGetX, 0, "lGetX", 0);
    lua_setfield(L, t, "GetX");
    hks_pushnamedcclosure(L, lGetY, 0, "lGetY", 0);
    lua_setfield(L, t, "GetY");
    hks_pushnamedcclosure(L, lGetLocation, 0, "lGetLocation", 0);
    lua_setfield(L, t, "GetLocation");
    hks_pushnamedcclosure(L, lGetPlot, 0, "lGetPlot", 0);
    lua_setfield(L, t, "GetPlot");
    hks_pushnamedcclosure(L, lGetOwner, 0, "lGetOwner", 0);
    lua_setfield(L, t, "GetOwner");
    hks_pushnamedcclosure(L, lGetOriginalOwner, 0, "lGetOriginalOwner", 0);
    lua_setfield(L, t, "GetOriginalOwner");
    hks_pushnamedcclosure(L, lGetPopulation, 0, "lGetPopulation", 0);
    lua_setfield(L, t, "GetPopulation");
    hks_pushnamedcclosure(L, lChangePopulation, 0, "lChangePopulation", 0);
    lua_setfield(L, t, "ChangePopulation");
    hks_pushnamedcclosure(L, lGetName, 0, "lGetName", 0);
    lua_setfield(L, t, "GetName");
    hks_pushnamedcclosure(L, lSetName, 0, "lSetName", 0);
    lua_setfield(L, t, "SetName");
    hks_pushnamedcclosure(L, lGetBuildings, 0, "lGetBuildings", 0);
    lua_setfield(L, t, "GetBuildings");
    hks_pushnamedcclosure(L, lGetCitizens, 0, "lGetCitizens", 0);
    lua_setfield(L, t, "GetCitizens");
    hks_pushnamedcclosure(L, lGetGrowth, 0, "lGetGrowth", 0);
    lua_setfield(L, t, "GetGrowth");
    hks_pushnamedcclosure(L, lGetBuildQueue, 0, "lGetBuildQueue", 0);
    lua_setfield(L, t, "GetBuildQueue");
    hks_pushnamedcclosure(L, lGetDistricts, 0, "lGetDistricts", 0);
    lua_setfield(L, t, "GetDistricts");
    hks_pushnamedcclosure(L, lGetReligion, 0, "lGetReligion", 0);
    lua_setfield(L, t, "GetReligion");
    hks_pushnamedcclosure(L, lGetOwnedPlots, 0, "lGetOwnedPlots", 0);
    lua_setfield(L, t, "GetOwnedPlots");
    hks_pushnamedcclosure(L, lGetBuildingFaithPurchaseEnabled, 0, "lGetBuildingFaithPurchaseEnabled", 0);
    lua_setfield(L, t, "GetBuildingFaithPurchaseEnabled");
    hks_pushnamedcclosure(L, lSetBuildingFaithPurchaseEnabled, 0, "lSetBuildingFaithPurchaseEnabled", 0);
    lua_setfield(L, t, "SetBuildingFaithPurchaseEnabled");
    hks_pushnamedcclosure(L, lGetUnitFaithPurchaseEnabled, 0, "lGetUnitFaithPurchaseEnabled", 0);
    lua_setfield(L, t, "GetUnitFaithPurchaseEnabled");
    hks_pushnamedcclosure(L, lSetUnitFaithPurchaseEnabled, 0, "lSetUnitFaithPurchaseEnabled", 0);
    lua_setfield(L, t, "SetUnitFaithPurchaseEnabled");
    hks_pushnamedcclosure(L, lGetYield, 0, "lGetYield", 0);
    lua_setfield(L, t, "GetYield");
    hks_pushnamedcclosure(L, lGetProperty, 0, "lGetProperty", 0);
    lua_setfield(L, t, "GetProperty");
    hks_pushnamedcclosure(L, lSetProperty, 0, "lSetProperty", 0);
    lua_setfield(L, t, "SetProperty");
    hks_pushnamedcclosure(L, lGetProperties, 0, "lGetProperties", 0);
    lua_setfield(L, t, "GetProperties");
    hks_pushnamedcclosure(L, lAttachModifierByID, 0, "lAttachModifierByID", 0);
    lua_setfield(L, t, "AttachModifierByID");
}

// Linux XP2 RVA 0x2ca1b60
int32 ICity::lGetCitizens(lua_State* L) {
    auto* city = GetInstance(L, 1, true);
    ICityCitizens::Push(L, &city->EditCitizens());
    return 1;
}

// Linux XP2 RVA 0x2ca1bc0
int32 ICity::lGetBuildQueue(lua_State* L) {
    auto* city = GetInstance(L, 1, true);
    ICityBuildQueue::Push(L, &city->EditBuildQueue());
    return 1;
}

// Linux XP2 RVA 0x2ca1c20
int32 ICity::lGetReligion(lua_State* L) {
    auto* city = GetInstance(L, 1, true);
    ICityReligion::Push(L, &city->EditReligion());
    return 1;
}

// Linux XP2 RVA 0x2ca1d30
int32 ICity::lGetBuildingFaithPurchaseEnabled(lua_State* L) {
    auto* city = GetInstance(L, 1, true);
    const auto type = static_cast<BuildingTypes>(lua_tointeger(L, 2));
    lua_pushboolean(L, city->GetGold().IsBuildingFaithPurchaseEnabled(type));
    return 1;
}

// Linux XP2 RVA 0x2ca1d80
int32 ICity::lSetBuildingFaithPurchaseEnabled(lua_State* L) {
    auto* city = GetInstance(L, 1, true);
    const auto type = static_cast<BuildingTypes>(lua_tointeger(L, 2));
    const bool enabled = lua_toboolean(L, 3) != 0;
    city->EditGold().SetBuildingFaithPurchaseEnabled(type, enabled);
    return 0;
}

// Linux XP2 RVA 0x2ca1de0
int32 ICity::lGetUnitFaithPurchaseEnabled(lua_State* L) {
    auto* city = GetInstance(L, 1, true);
    const auto type = static_cast<UnitTypes>(lua_tointeger(L, 2));
    lua_pushboolean(L, city->GetGold().IsUnitFaithPurchaseEnabled(type));
    return 1;
}

// Linux XP2 RVA 0x2ca1e30
int32 ICity::lSetUnitFaithPurchaseEnabled(lua_State* L) {
    auto* city = GetInstance(L, 1, true);
    const auto type = static_cast<UnitTypes>(lua_tointeger(L, 2));
    const bool enabled = lua_toboolean(L, 3) != 0;
    city->EditGold().SetUnitFaithPurchaseEnabled(type, enabled);
    return 0;
}

// Linux XP2 RVA 0x2ca1930
int32 ICity::lGetID(lua_State* L) {
    auto* city = GetInstance(L, 1, true);
    if (city) {
        lua_pushinteger(L, city->GetID());
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2ca1970
int32 ICity::lGetX(lua_State* L) {
    auto* city = GetInstance(L, 1, true);
    if (city) {
        lua_pushinteger(L, city->GetX());
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2ca19b0
int32 ICity::lGetY(lua_State* L) {
    auto* city = GetInstance(L, 1, true);
    if (city) {
        lua_pushinteger(L, city->GetY());
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2ca1a60
int32 ICity::lGetOwner(lua_State* L) {
    auto* city = GetInstance(L, 1, true);
    if (city) {
        lua_pushinteger(L, int(city->GetOwner()));
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2ca1ef0
int32 ICity::lGetProperty(lua_State* L) {
    return Utility::GetProperty(L, 2, GetInstance(L, 1, true)->GetDynamicProperties());
}

// Linux XP2 RVA 0x2ca1f20
int32 ICity::lSetProperty(lua_State* L) {
    auto* instance = GetInstance(L, 1, true);
    uint key;
    const auto result = Utility::SetProperty(L, 2, instance->EditDynamicProperties(), &key);
    if (result == Utility::PropertyResult::Updated || result == Utility::PropertyResult::Removed)
        Reporting::Event::Send(0x30fbf8d2u, instance->GetComponentID(), int(key));
    return 0;
}

// Linux XP2 RVA 0x2ca1fa0
int32 ICity::lGetProperties(lua_State* L) {
    auto* city = GetInstance(L, 1, true);
    auto& properties = city->EditDynamicProperties();
    auto* scriptSystem = Context::Globals::GetScriptSystem();
    scriptSystem->PushDataVariantMap(L, properties, true);
    return 1;
}

// Linux XP2 RVA 0x2ca1ff0
int32 ICity::lAttachModifierByID(lua_State* L) {
    auto* city = GetInstance(L, 1, true);
    std::string modifierId(lua_tostring(L, 2));
    auto* gameEffects = Context::Globals::GetGame()->GetGameEffects();
    if (gameEffects) {
        const auto object = GameEffects::MakeObject(city);
        const GameEffects::AttachModifierResult result =
            gameEffects->GetModifierSystem().AttachModifier(object, modifierId, true);
        if (result.Code == GameEffects::AttachModifierResultCode::Success) {
            lua_pushinteger(L, result.Modifier->GetInstanceId());
            return 1;
        }
    }
    lua_pushinteger(L, -1);
    return 1;
}

// Linux XP2 RVA 0x2ca1ae0
int32 ICity::lGetName(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    if (instance) {
        const auto name = instance->GetName();
        if (name) {
            lua_pushstring(L, name);
            return 1;
        }
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2ca1b30
int32 ICity::lGetBuildings(lua_State * L) {
    GameCore::Lua::ICityBuildings::Push(L, &GetInstance(L, 1, true)->EditBuildings());
    return 1;
}

// Linux XP2 RVA 0x2ca1bf0
int32 ICity::lGetDistricts(lua_State * L) {
    GameCore::Lua::ICityDistricts::Push(L, &GetInstance(L, 1, true)->EditDistricts());
    return 1;
}

// Linux XP2 RVA 0x2ca1b90
int32 ICity::lGetGrowth(lua_State * L) {
    GameCore::Lua::ICityGrowth::Push(L, &GetInstance(L, 1, true)->EditGrowth());
    return 1;
}

// Linux XP2 RVA 0x2ca1aa0
int32 ICity::lGetOriginalOwner(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    if (instance) {
        lua_pushinteger(L, static_cast<int>(instance->GetOriginalOwner()));
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2ca1e90
int32 ICity::lGetYield(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushnumber(L, static_cast<double>(instance->GetYield(static_cast<GameCore::YieldTypes>(GameCore::Lua::Utility::GetNumberOrHash(L, 2))).AsFloat()));
    return 1;
}

// Linux XP2 RVA 0x2ca1c50
int32 ICity::lGetOwnedPlots(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_createtable(L, 0, 0);
    const auto numPlots = GameCore::City::CityHexspace::GetNumPlots();
    for (int i2 = 0; numPlots != i2; ++i2) {
        auto* plotFromCityIndex = GameCore::City::CityHexspace::GetPlotFromCityIndex(instance, i2);
        if (plotFromCityIndex) {
            if (plotFromCityIndex->GetCityAttributes().GetOwningCity() == instance->GetComponentID()) {
                GameCore::Lua::IMapPlot::Push(L, const_cast<GameCore::Map::Plot::Instance *>(plotFromCityIndex));
            } else {
                lua_pushnil(L);
            }
        } else {
            lua_pushnil(L);
        }
        lua_rawseti(L, -2, i2 + 1);
    }
    return 1;
}

// Linux XP2 RVA 0x2ca1a20
int32 ICity::lGetPlot(lua_State * L) {
    auto* plot = GetInstance(L, 1, true)->GetPlot();
    if (plot) {
        GameCore::Lua::IMapPlot::Push(L, const_cast<GameCore::Map::Plot::Instance *>(plot));
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2ca19f0
int32 ICity::lGetLocation(lua_State * L) {
    ::Lua::Details::Push(L, GetInstance(L, 1, true)->GetLocation());
    return 1;
}

} // namespace GameCore::Lua
