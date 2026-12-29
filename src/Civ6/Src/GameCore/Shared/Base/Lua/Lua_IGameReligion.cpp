#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IGameReligion.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Belief.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_FoundReligion.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionCondemnFavor.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Default.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/LinearBlock.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Belief.parts/Belief.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cbec80
void IGameReligion::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_BASE_LUA("Lua_IGameReligion.cpp"),
            30, 51, 0) IGameReligion());
    }
}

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
    const auto& rows = GetInstance(L, 1, true)->GetReligions();
    lua_createtable(L, int(rows.size()), 0);
    int index = 1;
    for (const auto& row : rows) {
        lua_createtable(L, 0, 4);
        lua_pushinteger(L, int(row.m_eReligion));
        lua_setfield(L, -2, "Religion");
        lua_pushinteger(L, int(row.m_eFounder));
        lua_setfield(L, -2, "Founder");
        lua_pushstring(L, row.m_szCustomName.c_str());
        lua_setfield(L, -2, "CustomName");
        const int beliefCount = int(row.m_Beliefs.size());
        lua_createtable(L, beliefCount, 0);
        for (uint slot = 0; slot < beliefCount;) {
            lua_pushinteger(L, int(row.m_Beliefs[slot]));
            lua_rawseti(L, -2, ++slot);
        }
        lua_setfield(L, -2, "Beliefs");
        lua_rawseti(L, -2, index++);
    }
    return 1;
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

// Linux XP2 RVA 0x2cbf0e0
int32 IGameReligion::lFoundPantheonHash(lua_State* L) {
    auto* game = GetInstance(L, 1, true);
    const auto player = PlayerTypes(lua_tointeger(L, 2));
    const auto key = unsigned(lua_tointeger(L, 3));
    const auto belief = Definitions::GetBeliefDefinitions().Find(key)->GetCollectionIndex();
    if (belief != UINT32_MAX) game->FoundPantheon(player, BeliefTypes(belief));
    return 0;
}

// Linux XP2 RVA 0x2cbecf0
void IGameReligion::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
