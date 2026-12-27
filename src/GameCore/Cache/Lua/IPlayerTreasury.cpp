#include "GameCore/Cache/Lua/IPlayerTreasury.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Player/Treasury.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "au/GameCore/Cache/Lua/IPlayerTreasury.cpp.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x279e970
const char * IPlayerTreasury::GetTypeName() { return "CachePlayerTreasury"; }

// Linux XP2 RVA 0x27a9370
void IPlayerTreasury::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x27a9300
void IPlayerTreasury::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerTreasury.cpp",
            27, 51, 0) IPlayerTreasury());
    }
}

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

} // namespace GameCore::Cache::Lua
