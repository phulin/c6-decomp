#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICity.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.h"

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"

#include "CivTech/SDKSources/HavokScript/source/lua.h"

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Ai_CityBuild.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Buildings.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_BuildQueue.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Citizens.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Culture.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Districts.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Gold.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Growth.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Religion.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Trade.h"

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IAiCityBuild.h"

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICityBuildings.h"

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICityBuildQueue.h"

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICityCitizens.h"

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICityCulture.h"

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICityDistricts.h"

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICityGold.h"

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICityGrowth.h"

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICityReligion.h"

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICityTrade.h"

#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"

#include "CivTech/Libs/DataVariant/Data_Variant.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_IScriptSystem.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"

#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"

#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"

#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "Civ6/Src/GameCore/Shared/Utilities.h"

#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"

#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

#include "Civ6/Src/GameCore/Shared/SharedParameters.h"

#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"

#include "CivTech/Libs/Types/Types_BaseMath.h"

#include "CivTech/Libs/AutoVariable/FAutoArchive.h"

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"

#include "CivTech/Libs/String/Common/String_Base.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/String/Common/String_Buffer.h"

#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"

#include "CivTech/Libs/Types/Types_Array.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Types/Types_Pair.h"

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCoreTypes_Conversion.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Buildings_EventStream.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_CulturalIdentity.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Power.h"

#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"

#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include <string>

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2771040
void ICity::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2770fd0
void ICity::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_GAME_FILE(R"(Shared\Base\Cache\Cache_Lua_ICity.cpp)", "Shared/Base/Cache/Cache_Lua_ICity.cpp"),
            C6_SOURCE_LINE(37, 40), 51, 0) ICity());
    }
}

// Linux XP2 RVA 0x2771050
void ICity::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetX, 0, "lGetX", 0);
    lua_setfield(L, t, "GetX");
    hks_pushnamedcclosure(L, lGetY, 0, "lGetY", 0);
    lua_setfield(L, t, "GetY");
    hks_pushnamedcclosure(L, lGetLocation, 0, "lGetLocation", 0);
    lua_setfield(L, t, "GetLocation");
    hks_pushnamedcclosure(L, lGetID, 0, "lGetID", 0);
    lua_setfield(L, t, "GetID");
    hks_pushnamedcclosure(L, lGetDistrictID, 0, "lGetDistrictID", 0);
    lua_setfield(L, t, "GetDistrictID");
    hks_pushnamedcclosure(L, lGetOwner, 0, "lGetOwner", 0);
    lua_setfield(L, t, "GetOwner");
    hks_pushnamedcclosure(L, lGetOriginalOwner, 0, "lGetOriginalOwner", 0);
    lua_setfield(L, t, "GetOriginalOwner");
    hks_pushnamedcclosure(L, lGetOwnerBeforeOccupation, 0, "lGetOwnerBeforeOccupation", 0);
    lua_setfield(L, t, "GetOwnerBeforeOccupation");
    hks_pushnamedcclosure(L, lGetPopulation, 0, "lGetPopulation", 0);
    lua_setfield(L, t, "GetPopulation");
    hks_pushnamedcclosure(L, lGetName, 0, "lGetName", 0);
    lua_setfield(L, t, "GetName");
    hks_pushnamedcclosure(L, lGetProperty, 0, "lGetProperty", 0);
    lua_setfield(L, t, "GetProperty");
    hks_pushnamedcclosure(L, lGetProperties, 0, "lGetProperties", 0);
    lua_setfield(L, t, "GetProperties");
    hks_pushnamedcclosure(L, lGetBuildings, 0, "lGetBuildings", 0);
    lua_setfield(L, t, "GetBuildings");
    hks_pushnamedcclosure(L, lGetBuildQueue, 0, "lGetBuildQueue", 0);
    lua_setfield(L, t, "GetBuildQueue");
    hks_pushnamedcclosure(L, lGetCitizens, 0, "lGetCitizens", 0);
    lua_setfield(L, t, "GetCitizens");
    hks_pushnamedcclosure(L, lGetDistricts, 0, "lGetDistricts", 0);
    lua_setfield(L, t, "GetDistricts");
    hks_pushnamedcclosure(L, lGetGold, 0, "lGetGold", 0);
    lua_setfield(L, t, "GetGold");
    hks_pushnamedcclosure(L, lGetGrowth, 0, "lGetGrowth", 0);
    lua_setfield(L, t, "GetGrowth");
    hks_pushnamedcclosure(L, lGetCulture, 0, "lGetCulture", 0);
    lua_setfield(L, t, "GetCulture");
    hks_pushnamedcclosure(L, lGetReligion, 0, "lGetReligion", 0);
    lua_setfield(L, t, "GetReligion");
    hks_pushnamedcclosure(L, lGetTrade, 0, "lGetTrade", 0);
    lua_setfield(L, t, "GetTrade");
    hks_pushnamedcclosure(L, lGetCityAI, 0, "lGetCityAI", 0);
    lua_setfield(L, t, "GetCityAI");
    hks_pushnamedcclosure(L, lIsCapital, 0, "lIsCapital", 0);
    lua_setfield(L, t, "IsCapital");
    hks_pushnamedcclosure(L, lIsOriginalCapital, 0, "lIsOriginalCapital", 0);
    lua_setfield(L, t, "IsOriginalCapital");
    hks_pushnamedcclosure(L, lIsOccupied, 0, "lIsOccupied", 0);
    lua_setfield(L, t, "IsOccupied");
    hks_pushnamedcclosure(L, lCanRaze, 0, "lCanRaze", 0);
    lua_setfield(L, t, "CanRaze");
    hks_pushnamedcclosure(L, lGetLastTransferType, 0, "lGetLastTransferType", 0);
    lua_setfield(L, t, "GetLastTransferType");
    hks_pushnamedcclosure(L, lGetJustConqueredFrom, 0, "lGetJustConqueredFrom", 0);
    lua_setfield(L, t, "GetJustConqueredFrom");
    hks_pushnamedcclosure(L, lGetYield, 0, "lGetYield", 0);
    lua_setfield(L, t, "GetYield");
    hks_pushnamedcclosure(L, lGetYieldToolTip, 0, "lGetYieldToolTip", 0);
    lua_setfield(L, t, "GetYieldToolTip");
    hks_pushnamedcclosure(L, lGetBuildingYield, 0, "lGetBuildingYield", 0);
    lua_setfield(L, t, "GetBuildingYield");
    hks_pushnamedcclosure(L, lGetBuildingPotentialYield, 0, "lGetBuildingPotentialYield", 0);
    lua_setfield(L, t, "GetBuildingPotentialYield");
    hks_pushnamedcclosure(L, lGetAmenityAdvice, 0, "lGetAmenityAdvice", 0);
    lua_setfield(L, t, "GetAmenityAdvice");
    hks_pushnamedcclosure(L, lGetHousingAdvice, 0, "lGetHousingAdvice", 0);
    lua_setfield(L, t, "GetHousingAdvice");
    hks_pushnamedcclosure(L, lGetComponentID, 0, "lGetComponentID", 0);
    lua_setfield(L, t, "GetComponentID");
}

// Linux XP2 RVA 0x2771670
int32 ICity::lGetLocation(lua_State* L) {
    auto* city = GetInstance(L, 1, true);
    ::Lua::Details::Push(L, city->GetLocation());
    return 1;
}

// Linux XP2 RVA 0x27719d0
int32 ICity::lGetLastTransferType(lua_State* L) {
    lua_pushinteger(L, static_cast<int>(GetInstance(L, 1, true)->GetLastTransferType()));
    return 1;
}

// Linux XP2 RVA 0x27717f0
int32 ICity::lGetBuildings(lua_State* L) {
    auto* city = GetInstance(L, 1, true);
    ICityBuildings::Push(L, &city->EditBuildings());
    return 1;
}

// Linux XP2 RVA 0x2771820
int32 ICity::lGetBuildQueue(lua_State* L) {
    auto* city = GetInstance(L, 1, true);
    ICityBuildQueue::Push(L, &city->EditBuildQueue());
    return 1;
}

// Linux XP2 RVA 0x2771850
int32 ICity::lGetCitizens(lua_State* L) {
    auto* city = GetInstance(L, 1, true);
    ICityCitizens::Push(L, &city->EditCitizens());
    return 1;
}

// Linux XP2 RVA 0x2771880
int32 ICity::lGetDistricts(lua_State* L) {
    auto* city = GetInstance(L, 1, true);
    ICityDistricts::Push(L, &city->EditDistricts());
    return 1;
}

// Linux XP2 RVA 0x27718b0
int32 ICity::lGetGold(lua_State* L) {
    auto* city = GetInstance(L, 1, true);
    ICityGold::Push(L, &city->EditGold());
    return 1;
}

// Linux XP2 RVA 0x27718e0
int32 ICity::lGetGrowth(lua_State* L) {
    auto* city = GetInstance(L, 1, true);
    ICityGrowth::Push(L, &city->EditGrowth());
    return 1;
}

// Linux XP2 RVA 0x2771910
int32 ICity::lGetCulture(lua_State* L) {
    auto* city = GetInstance(L, 1, true);
    ICityCulture::Push(L, &city->EditCulture());
    return 1;
}

// Linux XP2 RVA 0x2771940
int32 ICity::lGetReligion(lua_State* L) {
    auto* city = GetInstance(L, 1, true);
    ICityReligion::Push(L, &city->EditReligion());
    return 1;
}

// Linux XP2 RVA 0x2771970
int32 ICity::lGetTrade(lua_State* L) {
    auto* city = GetInstance(L, 1, true);
    ICityTrade::Push(L, &city->EditTrade());
    return 1;
}

// Linux XP2 RVA 0x27719a0
int32 ICity::lGetCityAI(lua_State* L) {
    auto* city = GetInstance(L, 1, true);
    IAiCityBuild::Push(L, &city->EditCityAi());
    return 1;
}

// Linux XP2 RVA 0x27716b0
int32 ICity::lGetName(lua_State* L) {
    lua_pushstring(L, GetInstance(L, 1, true)->GetName());
    return 1;
}

// Linux XP2 RVA 0x27716e0
int32 ICity::lGetProperty(lua_State* L) {
    const auto& properties = GetInstance(L, 1, true)->GetProperties();
    unsigned int key = 0;
    if (lua_isnumber(L, 2)) {
        key = static_cast<unsigned int>(lua_tointeger(L, 2));
    } else if (lua_isstring(L, 2)) {
        const char* name = lua_tostring(L, 2);
        if (!*name) return 0;
        key = properties.GetManager()->CreateKey(name);
    }

    const Data::TypedVariant* value = properties.FindVariant(key);
    if (value) {
        GameCore::Context::Globals::GetScriptSystem()->PushDataVariantValue(L, *value);
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x27717a0
int32 ICity::lGetProperties(lua_State* L) {
    const auto& properties = GetInstance(L, 1, true)->GetProperties();
    GameCore::Context::Globals::GetScriptSystem()->PushDataVariantMap(L, properties, true);
    return 1;
}

// Linux XP2 RVA 0x2771a00
int32 ICity::lGetYield(lua_State* L) {
    auto* city = GetInstance(L, 1, true);
    lua_pushnumber(L, city->GetYield(Utility::GetTypeHash(L, 2)).AsFloat());
    return 1;
}

// Linux XP2 RVA 0x2771a60
int32 ICity::lGetYieldToolTip(lua_State* L) {
    auto* pkInstance = GetInstance(L, 1, true);
    if (pkInstance) {
        int eYieldType = Utility::GetTypeHash(L, 2);

        std::string str = pkInstance->GetYieldToolTip(eYieldType);
        lua_pushstring(L, str.c_str());
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2771ae0
int32 ICity::lGetBuildingYield(lua_State* L) {
    auto* pkInstance = GetInstance(L, 1, true);
    if (pkInstance) {
        int iBuildingType = Utility::GetTypeHash(L, 2);
        int iYieldType = Utility::GetTypeHash(L, 3);

        FixedPoint xYield = pkInstance->GetBuildingYield(iBuildingType, iYieldType);
        lua_pushnumber(L, xYield.AsFloat());
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2771b70
int32 ICity::lGetBuildingPotentialYield(lua_State* L) {
    auto* pkInstance = GetInstance(L, 1, true);
    if (pkInstance) {
        const int iBuildingType = Utility::GetTypeHash(L, 2);
        const int iYieldType = Utility::GetTypeHash(L, 3);

        const bool bWithCityPower = lua_toboolean(L, 4);
        const FixedPoint xYield = pkInstance->GetBuildingPotentialYield(iBuildingType, iYieldType, bWithCityPower);

        lua_pushnumber(L, xYield.AsFloat());
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2771c10
int32 ICity::lGetAmenityAdvice(lua_State* L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushstring(L, instance->GetAmenityAdvice().c_str());
    return 1;
}

// Linux XP2 RVA 0x2771c80
int32 ICity::lGetHousingAdvice(lua_State* L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushstring(L, instance->GetHousingAdvice().c_str());
    return 1;
}

// Linux XP2 RVA 0x2771cf0
int32 ICity::lGetComponentID(lua_State* L) {
    auto* city = GetInstance(L, 1, true);
    ::Lua::Details::Push(L, city->GetComponentID());
    return 1;
}

} // namespace GameCore::Cache::Lua
