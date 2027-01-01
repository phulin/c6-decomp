#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"

#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerTreasury.h"

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Treasury.h"

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"

#include "CivTech/SDKSources/HavokScript/source/lua.h"

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "Civ6/Src/GameCore/Shared/GameAttribute.h"

#include "Civ6/Src/GameCore/Shared/Optional.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a9300
void IPlayerTreasury::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_GAME_FILE(R"(Shared\Base\Cache\Cache_Lua_IPlayerTreasury.cpp)", "Shared/Base/Cache/Cache_Lua_IPlayerTreasury.cpp"),
            27, 51, 0) IPlayerTreasury());
    }
}

// Linux XP2 RVA 0x27a9370
void IPlayerTreasury::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x27a9380
void IPlayerTreasury::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetGoldYield, 0, "lGetGoldYield", 0);
    lua_setfield(L, t, "GetGoldYield");
    hks_pushnamedcclosure(L, lGetGoldYieldToolTip, 0, "lGetGoldYieldToolTip", 0);
    lua_setfield(L, t, "GetGoldYieldToolTip");
    hks_pushnamedcclosure(L, lGetGoldBalance, 0, "lGetGoldBalance", 0);
    lua_setfield(L, t, "GetGoldBalance");
    hks_pushnamedcclosure(L, lGetTotalMaintenance, 0, "lGetTotalMaintenance", 0);
    lua_setfield(L, t, "GetTotalMaintenance");
    hks_pushnamedcclosure(L, lGetTotalMaintenanceToolTip, 0, "lGetTotalMaintenanceToolTip", 0);
    lua_setfield(L, t, "GetTotalMaintenanceToolTip");
    hks_pushnamedcclosure(L, lGetBuildingMaintenance, 0, "lGetBuildingMaintenance", 0);
    lua_setfield(L, t, "GetBuildingMaintenance");
    hks_pushnamedcclosure(L, lGetDistrictMaintenance, 0, "lGetDistrictMaintenance", 0);
    lua_setfield(L, t, "GetDistrictMaintenance");
    hks_pushnamedcclosure(L, lGetUnitMaintenance, 0, "lGetUnitMaintenance", 0);
    lua_setfield(L, t, "GetUnitMaintenance");
    hks_pushnamedcclosure(L, lGetMaintDiscountPerUnit, 0, "lGetMaintDiscountPerUnit", 0);
    lua_setfield(L, t, "GetMaintDiscountPerUnit");
    hks_pushnamedcclosure(L, lGetWMDMaintenance, 0, "lGetWMDMaintenance", 0);
    lua_setfield(L, t, "GetWMDMaintenance");
    hks_pushnamedcclosure(L, lCanAfford, 0, "lCanAfford", 0);
    lua_setfield(L, t, "CanAfford");
}

// Linux XP2 RVA 0x27a9580
int32 IPlayerTreasury::lCanAfford(lua_State * L) {
    auto* pkInstance = GetInstance(L, 1, true);
    const uint uiCityID = lua_tointeger(L, 2);
    const uint eProductionHash = GameCore::Cache::Lua::Utility::GetTypeHash(L, 3);
    int eMilitaryFormation = 0;
    if (lua_isnumber(L, 4)) {
        eMilitaryFormation = lua_tointeger(L, 4);
    }
    lua_pushboolean(L, pkInstance->CanAfford(uiCityID, eProductionHash,
        static_cast<GameCore::MilitaryFormationTypes>(eMilitaryFormation)));
    return 1;
}

} // namespace GameCore::Cache::Lua
