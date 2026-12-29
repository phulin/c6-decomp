#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerTreasury.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "CivTech/SDKSources/HavokScript/source/lua.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cddb50
void IPlayerTreasury::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetGoldYield, 0, "lGetGoldYield", 0);
    lua_setfield(L, t, "GetGoldYield");
    hks_pushnamedcclosure(L, lGetGoldBalance, 0, "lGetGoldBalance", 0);
    lua_setfield(L, t, "GetGoldBalance");
    hks_pushnamedcclosure(L, lSetGoldBalance, 0, "lSetGoldBalance", 0);
    lua_setfield(L, t, "SetGoldBalance");
    hks_pushnamedcclosure(L, lChangeGoldBalance, 0, "lChangeGoldBalance", 0);
    lua_setfield(L, t, "ChangeGoldBalance");
    hks_pushnamedcclosure(L, lChangeGoldBalanceByPercentage, 0, "lChangeGoldBalanceByPercentage", 0);
    lua_setfield(L, t, "ChangeGoldBalanceByPercentage");
    hks_pushnamedcclosure(L, lGetTotalMaintenance, 0, "lGetTotalMaintenance", 0);
    lua_setfield(L, t, "GetTotalMaintenance");
    hks_pushnamedcclosure(L, lGetBuildingMaintenance, 0, "lGetBuildingMaintenance", 0);
    lua_setfield(L, t, "GetBuildingMaintenance");
    hks_pushnamedcclosure(L, lGetDistrictMaintenance, 0, "lGetDistrictMaintenance", 0);
    lua_setfield(L, t, "GetDistrictMaintenance");
    hks_pushnamedcclosure(L, lGetUnitMaintenance, 0, "lGetUnitMaintenance", 0);
    lua_setfield(L, t, "GetUnitMaintenance");
    hks_pushnamedcclosure(L, lGetWMDMaintenance, 0, "lGetWMDMaintenance", 0);
    lua_setfield(L, t, "GetWMDMaintenance");
}

// Linux XP2 RVA 0x2cddd20
int32 IPlayerTreasury::lChangeGoldBalanceByPercentage(lua_State* L) {
    if (auto* treasury = GetInstance(L, 1, true)) {
        const FixedPointT<8> percent(lua_tointeger(L, 2));
        treasury->MultiplyGoldBalance(percent);
    }
    return 0;
}

// Linux XP2 RVA 0x2cddd90
void IPlayerTreasury::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
