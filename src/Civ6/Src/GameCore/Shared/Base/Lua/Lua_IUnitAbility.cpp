#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IUnitAbility.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"

#include "CivTech/SDKSources/HavokScript/source/lua.h"

#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"

#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"

#include "Civ6/Src/GameCore/Core/Lua/Lua_DynamicPropertiesHelpers.h"

#include "Civ6/Src/GameCore/Shared/GameAttribute.h"

#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "CivTech/Libs/DataVariant/Data_Variant.h"

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"

#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"

#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"

#include "CivTech/Libs/Types/Types_BaseMath.h"

#include "CivTech/Libs/Types/Types_FastDelegate.h"

#include "CivTech/Libs/AutoVariable/FAutoArchive.h"

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"

#include "CivTech/Libs/String/Common/String_Base.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/String/Common/String_Buffer.h"

#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"

#include "CivTech/Libs/Types/Types_HashTable.h"

#include "CivTech/Libs/Types/Types_Array.h"

#include "CivTech/Libs/Types/Types_Pair.h"

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ce3a10
void IUnitAbility::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lCanHaveAbility, 0, "lCanHaveAbility", 0);
    lua_setfield(L, t, "CanHaveAbility");
    hks_pushnamedcclosure(L, lGetAbilities, 0, "lGetAbilities", 0);
    lua_setfield(L, t, "GetAbilities");
    hks_pushnamedcclosure(L, lAddAbilityCount, 0, "lAddAbilityCount", 0);
    lua_setfield(L, t, "AddAbilityCount");
    hks_pushnamedcclosure(L, lRemoveAbilityCount, 0, "lRemoveAbilityCount", 0);
    lua_setfield(L, t, "RemoveAbilityCount");
    hks_pushnamedcclosure(L, lChangeAbilityCount, 0, "lChangeAbilityCount", 0);
    lua_setfield(L, t, "ChangeAbilityCount");
    hks_pushnamedcclosure(L, lHasAbility, 0, "lHasAbility", 0);
    lua_setfield(L, t, "HasAbility");
    hks_pushnamedcclosure(L, lGetAbilityCount, 0, "lGetAbilityCount", 0);
    lua_setfield(L, t, "GetAbilityCount");
}

// Linux XP2 RVA 0x2ce3eb0
void IUnitAbility::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2ce3b50
int32 IUnitAbility::lCanHaveAbility(lua_State* L) {
    auto* unit = GetInstance(L, 1, true);
    if (!unit || lua_gettop(L) < 2) return 0;
    lua_pushboolean(L, unit->CanHaveAbility(UnitAbilityTypes(Utility::GetNumberOrHash(L, 2))));
    return 1;
}

// Linux XP2 RVA 0x2ce3bb0
int32 IUnitAbility::lGetAbilities(lua_State* L) {
    auto* pkInstance = GetInstance(L, 1, true);

    const auto aAbilities = pkInstance->GetAbilities();

    lua_createtable(L, aAbilities.size(), 0);
    int index = 1;
    for (uint i = 0; i < aAbilities.size(); ++i) {
        lua_createtable(L, 0, 2);
        lua_pushinteger(L, static_cast<int>(aAbilities[i]));
        lua_setfield(L, -2, "Ability");
        lua_pushinteger(L, pkInstance->GetAbilityCount(aAbilities[i]));
        lua_setfield(L, -2, "Count");
        lua_rawseti(L, -2, index++);
    }
    return 1;
}

// Linux XP2 RVA 0x2ce3ce0
int32 IUnitAbility::lAddAbilityCount(lua_State* L) {
    auto* unit = GetInstance(L, 1, true);
    if (unit && lua_gettop(L) >= 2)
        unit->AddAbilityCount(UnitAbilityTypes(Utility::GetNumberOrHash(L, 2)));
    return 0;
}

// Linux XP2 RVA 0x2ce3d30
int32 IUnitAbility::lRemoveAbilityCount(lua_State* L) {
    auto* unit = GetInstance(L, 1, true);
    if (unit && lua_gettop(L) >= 2)
        unit->RemoveAbilityCount(UnitAbilityTypes(Utility::GetNumberOrHash(L, 2)));
    return 0;
}

// Linux XP2 RVA 0x2ce3d80
int32 IUnitAbility::lChangeAbilityCount(lua_State* L) {
    auto * pkInstance = GetInstance(L, 1, true);
    if (pkInstance && lua_gettop(L) >= 3) {
        const UnitAbilityTypes eAbility = UnitAbilityTypes(Utility::GetNumberOrHash(L, 2));
        const int iDelta = lua_tointeger(L, 3);
        lua_pushboolean(L, pkInstance->ChangeAbilityCount(eAbility, iDelta));
    } else {
        lua_pushboolean(L, false);
    }
    return 1;
}

// Linux XP2 RVA 0x2ce3df0
int32 IUnitAbility::lHasAbility(lua_State* L) {
    auto* unit = GetInstance(L, 1, true);
    if (unit && lua_gettop(L) >= 2) {
        lua_pushboolean(L, unit->HasAbility(UnitAbilityTypes(Utility::GetNumberOrHash(L, 2))));
    } else {
        lua_pushboolean(L, false);
    }
    return 1;
}

// Linux XP2 RVA 0x2ce3e50
int32 IUnitAbility::lGetAbilityCount(lua_State* L) {
    auto* unit = GetInstance(L, 1, true);
    if (unit && lua_gettop(L) >= 2) {
        lua_pushinteger(L, unit->GetAbilityCount(UnitAbilityTypes(Utility::GetNumberOrHash(L, 2))));
    } else {
        lua_pushinteger(L, 0);
    }
    return 1;
}

} // namespace GameCore::Lua
