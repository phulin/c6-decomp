#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerGreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "CivTech/SDKSources/HavokScript/source/lua.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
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

// Linux XP2 RVA 0x2cda0d0
void IPlayerGreatPeoplePoints::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetPointsTotal, 0, "lGetPointsTotal", 0);
    lua_setfield(L, t, "GetPointsTotal");
    hks_pushnamedcclosure(L, lSetPointsTotal, 0, "lSetPointsTotal", 0);
    lua_setfield(L, t, "SetPointsTotal");
    hks_pushnamedcclosure(L, lChangePointsTotal, 0, "lChangePointsTotal", 0);
    lua_setfield(L, t, "ChangePointsTotal");
    hks_pushnamedcclosure(L, lCalculatePointsPerTurn, 0, "lCalculatePointsPerTurn", 0);
    lua_setfield(L, t, "CalculatePointsPerTurn");
}

// Linux XP2 RVA 0x2cda220
int32 IPlayerGreatPeoplePoints::lChangePointsTotal(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
#ifdef _MSC_VER
    const auto personClass = static_cast<GameCore::GreatPersonClassTypes>(lua_tointeger(L, 2));
    instance->ChangePointsTotal(personClass, FixedPointT<8u>(lua_tointeger(L, 3)));
#else
    instance->ChangePointsTotal(static_cast<GameCore::GreatPersonClassTypes>(lua_tointeger(L, 2)), FixedPointT<8u>(lua_tointeger(L, 3)));
#endif
    return 0;
}

// Linux XP2 RVA 0x2cda190
int32 IPlayerGreatPeoplePoints::lSetPointsTotal(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    const auto value = lua_tointeger(L, 2);
    const auto value2 = lua_tointeger(L, 3);
    const FixedPointT<8u> desired(value2);
    const auto current = instance->GetPointsTotal(static_cast<GameCore::GreatPersonClassTypes>(value));
    instance->ChangePointsTotal(static_cast<GameCore::GreatPersonClassTypes>(value), desired - current);
    return 0;
}

// Linux XP2 RVA 0x2cda280
void IPlayerGreatPeoplePoints::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
