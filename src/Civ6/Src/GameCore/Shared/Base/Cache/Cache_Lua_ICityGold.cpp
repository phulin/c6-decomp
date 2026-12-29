#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICityGold.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Gold.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "CivTech/SDKSources/HavokScript/source/lua.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x277abe0
void ICityGold::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_GAME_FILE(R"(Shared\Base\Cache\Cache_Lua_ICityGold.cpp)", "Shared/Base/Cache/Cache_Lua_ICityGold.cpp"),
            27, 51, 0) ICityGold());
    }
}

// Linux XP2 RVA 0x277ac60
void ICityGold::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetPurchaseCost, 0, "lGetPurchaseCost", 0);
    lua_setfield(L, t, "GetPurchaseCost");
    hks_pushnamedcclosure(L, lGetPlotPurchaseCost, 0, "lGetPlotPurchaseCost", 0);
    lua_setfield(L, t, "GetPlotPurchaseCost");
    hks_pushnamedcclosure(L, lCanPlaceUnit, 0, "lCanPlaceUnit", 0);
    lua_setfield(L, t, "CanPlaceUnit");
    hks_pushnamedcclosure(L, lIsBuildingFaithPurchaseEnabled, 0, "lIsBuildingFaithPurchaseEnabled", 0);
    lua_setfield(L, t, "IsBuildingFaithPurchaseEnabled");
    hks_pushnamedcclosure(L, lIsUnitFaithPurchaseEnabled, 0, "lIsUnitFaithPurchaseEnabled", 0);
    lua_setfield(L, t, "IsUnitFaithPurchaseEnabled");
}

// Linux XP2 RVA 0x277ad50
int32 ICityGold::lGetPurchaseCost(lua_State* L) {
    auto* gold = GetInstance(L, 1, true);
    const auto yield = static_cast<YieldTypes>(lua_tointeger(L, 2));
    const uint item = Utility::GetTypeHash(L, 3);
    const auto formation = static_cast<MilitaryFormationTypes>(lua_isnumber(L, 4) ? lua_tointeger(L, 4) : 0);
    lua_pushinteger(L, gold->GetPurchaseCost(yield, item, formation));
    return 1;
}

// Linux XP2 RVA 0x277ade0
int32 ICityGold::lGetPlotPurchaseCost(lua_State* L) {
    auto* gold = GetInstance(L, 1, true);
    PlotCoord location;
    if (Utility::GetPlotLocation(L, &location, 2, 0, nullptr)) {
        lua_pushinteger(L, gold->GetPlotPurchaseCost(location));
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x277ae70
int32 ICityGold::lCanPlaceUnit(lua_State* L) {
    auto* gold = GetInstance(L, 1, true);
    lua_pushboolean(L, gold->CanPlaceUnit(Utility::GetTypeHash(L, 2)));
    return 1;
}

// Linux XP2 RVA 0x277aec0
int32 ICityGold::lIsBuildingFaithPurchaseEnabled(lua_State* L) {
    auto* gold = GetInstance(L, 1, true);
    lua_pushboolean(L, gold->IsBuildingFaithPurchaseEnabled(Utility::GetTypeHash(L, 2)));
    return 1;
}

// Linux XP2 RVA 0x277af10
int32 ICityGold::lIsUnitFaithPurchaseEnabled(lua_State* L) {
    auto* gold = GetInstance(L, 1, true);
    lua_pushboolean(L, gold->IsUnitFaithPurchaseEnabled(Utility::GetTypeHash(L, 2)));
    return 1;
}

// Linux XP2 RVA 0x277ac50
void ICityGold::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
