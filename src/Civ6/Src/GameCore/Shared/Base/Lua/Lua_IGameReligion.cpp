#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"

#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IGameReligion.h"

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Belief.h"

#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_FoundReligion.h"

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"

#include "CivTech/SDKSources/HavokScript/source/lua.h"

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"

#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"

#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"

#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"

#include "CivTech/Libs/Types/Types_BaseMath.h"

#include "CivTech/Libs/Types/Types_FastDelegate.h"

#include "CivTech/Libs/AutoVariable/FAutoArchive.h"

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"

#include "CivTech/Libs/String/Common/String_Base.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/String/Common/String_Buffer.h"

#include "CivTech/Libs/Types/Types_Array.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Types/Types_Pair.h"

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"

#include "CivTech/Libs/DataVariant/Data_Variant.h"

#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"

#include "CivTech/Libs/Database/include/Database_Interfaces.h"

#include "Civ6/Src/GameCore/Shared/Utilities.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cbec80
void IGameReligion::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_GAME_FILE(R"(Shared\Base\Lua\Lua_IGameReligion.cpp)", "Shared/Base/Lua/Lua_IGameReligion.cpp"),
            30, 51, 0) IGameReligion());
    }
}

// Linux XP2 RVA 0x2cbecf0
void IGameReligion::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2cbed00
void IGameReligion::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetReligions, 0, "lGetReligions", 0);
    lua_setfield(L, t, "GetReligions");
    hks_pushnamedcclosure(L, lHasBeenFounded, 0, "lHasBeenFounded", 0);
    lua_setfield(L, t, "HasBeenFounded");
    hks_pushnamedcclosure(L, lHasBeliefEachType, 0, "lHasBeliefEachType", 0);
    lua_setfield(L, t, "HasBeliefEachType");
    hks_pushnamedcclosure(L, lIsInSomePantheon, 0, "lIsInSomePantheon", 0);
    lua_setfield(L, t, "IsInSomePantheon");
    hks_pushnamedcclosure(L, lIsInSomeReligion, 0, "lIsInSomeReligion", 0);
    lua_setfield(L, t, "IsInSomeReligion");
    hks_pushnamedcclosure(L, lIsNewTypeForReligion, 0, "lIsNewTypeForReligion", 0);
    lua_setfield(L, t, "IsNewTypeForReligion");
    hks_pushnamedcclosure(L, lIsTooManyForReligion, 0, "lIsTooManyForReligion", 0);
    lua_setfield(L, t, "IsTooManyForReligion");
    hks_pushnamedcclosure(L, lFoundPantheon, 0, "lFoundPantheon", 0);
    lua_setfield(L, t, "FoundPantheon");
    hks_pushnamedcclosure(L, lFoundReligion, 0, "lFoundReligion", 0);
    lua_setfield(L, t, "FoundReligion");
    hks_pushnamedcclosure(L, lAddBelief, 0, "lAddBelief", 0);
    lua_setfield(L, t, "AddBelief");
    hks_pushnamedcclosure(L, lAddBuilding, 0, "lAddBuilding", 0);
    lua_setfield(L, t, "AddBuilding");
    hks_pushnamedcclosure(L, lFoundPantheonHash, 0, "lFoundPantheonHash", 0);
    lua_setfield(L, t, "FoundPantheonHash");
    hks_pushnamedcclosure(L, lAddBeliefHash, 0, "lAddBeliefHash", 0);
    lua_setfield(L, t, "AddBeliefHash");
}

// Linux XP2 RVA 0x2cbef50
int32 IGameReligion::lGetReligions(lua_State* L) {
    auto* pkInstance = GetInstance(L, 1, true);
    const auto& kReligions = pkInstance->GetReligions();
    lua_createtable(L, kReligions.size(), 0);
    int index = 1;
    for (const auto& kReligionEntry : kReligions) {
        lua_createtable(L, 0, 4);
        lua_pushinteger(L, static_cast<int>(kReligionEntry.m_eReligion));
        lua_setfield(L, -2, "Religion");
        lua_pushinteger(L, static_cast<int>(kReligionEntry.m_eFounder));
        lua_setfield(L, -2, "Founder");
        lua_pushstring(L, kReligionEntry.m_szCustomName.c_str());
        lua_setfield(L, -2, "CustomName");

        const int iSize = static_cast<int>(kReligionEntry.m_Beliefs.size());
        lua_createtable(L, iSize, 0);
        for (int iI = 0; iI < iSize; iI++) {
            lua_pushinteger(L, static_cast<int>(kReligionEntry.m_Beliefs[iI]));
            lua_rawseti(L, -2, iI + 1);
        }
        lua_setfield(L, -2, "Beliefs");
        lua_rawseti(L, -2, index++);
    }
    return 1;
}

// Linux XP2 RVA 0x2cbf0e0
int32 IGameReligion::lFoundPantheonHash(lua_State* L) {
    auto* game = GetInstance(L, 1, true);
    const auto player = PlayerTypes(lua_tointeger(L, 2));
    const auto key = unsigned(lua_tointeger(L, 3));
    const auto belief = Definitions::GetBeliefDefinitions().Find(key)->GetCollectionIndex();
    if (belief != UINT32_MAX) game->FoundPantheon(player, BeliefTypes(belief));
    return 0;
}

// Linux XP2 RVA 0x2cbf150
int32 IGameReligion::lAddBeliefHash(lua_State* L) {
    auto* game = GetInstance(L, 1, true);
    const auto player = PlayerTypes(lua_tointeger(L, 2));
    const auto key = unsigned(lua_tointeger(L, 3));
    const auto belief = Definitions::GetBeliefDefinitions().Find(key)->GetCollectionIndex();
    if (belief != UINT32_MAX) game->AddBelief(player, BeliefTypes(belief));
    return 0;
}

} // namespace GameCore::Lua
