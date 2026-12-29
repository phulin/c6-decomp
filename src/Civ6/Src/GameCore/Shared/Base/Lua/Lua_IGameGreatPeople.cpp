#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IGameGreatPeople.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.inl"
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
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Reconstruction/src/GameCore/Definition/GrievanceEra.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/EraReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClassDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClassName.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClass.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.parts/GreatPersonIndividualReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.parts/GreatPersonIndividualDistrict.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.parts/GreatPersonIndividual.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.parts/GreatPersonIndividual.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cbd770
int32 IGameGreatPeople::lGrantPerson(lua_State * L) {
    Game::GreatPeople * pkInstance = GetInstance(L, 1);
    const Definition::GreatPersonIndividual * const pIndividualInfo =
        Definitions::GetGreatPersonIndividualDefinitions().Find(Utility::GetNumberOrHash(L, 2));
    const GreatPersonIndividualTypes eIndividual =
        static_cast<GreatPersonIndividualTypes>(pIndividualInfo->GetCollectionIndex());
    const Definition::GreatPersonClass * const pClassInfo =
        Definitions::GetGreatPersonClassDefinitions().Find(Utility::GetNumberOrHash(L, 3));
    const GreatPersonClassTypes eClass =
        static_cast<GreatPersonClassTypes>(pClassInfo->GetCollectionIndex());
    const Definition::Era * const pEraInfo =
        Definitions::GetEraDefinitions().Find(Utility::GetNumberOrHash(L, 4));
    const EraTypes eEra = static_cast<EraTypes>(pEraInfo->GetCollectionIndex());
    const int iCost = static_cast<int>(lua_tointeger(L, 5));
    Game::GreatPeople::TimelineEntry kTimeline(eIndividual, eClass, eEra, iCost);
    const bool bLocation = lua_toboolean(L, 7);
    (void)bLocation;
    pkInstance->GrantPerson(kTimeline, static_cast<PlayerTypes>(lua_tointeger(L, 6)), {});
    return 0;
}

// Linux XP2 RVA 0x2cbd350
void IGameGreatPeople::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lIsClassAvailable, 0, "lIsClassAvailable", 0);
    lua_setfield(L, t, "IsClassAvailable");
    hks_pushnamedcclosure(L, lGetRecruitCost, 0, "lGetRecruitCost", 0);
    lua_setfield(L, t, "GetRecruitCost");
    hks_pushnamedcclosure(L, lCanRecruitPerson, 0, "lCanRecruitPerson", 0);
    lua_setfield(L, t, "CanRecruitPerson");
    hks_pushnamedcclosure(L, lGetRejectCost, 0, "lGetRejectCost", 0);
    lua_setfield(L, t, "GetRejectCost");
    hks_pushnamedcclosure(L, lCanRejectPerson, 0, "lCanRejectPerson", 0);
    lua_setfield(L, t, "CanRejectPerson");
    hks_pushnamedcclosure(L, lGetPatronizeCost, 0, "lGetPatronizeCost", 0);
    lua_setfield(L, t, "GetPatronizeCost");
    hks_pushnamedcclosure(L, lCanPatronizePerson, 0, "lCanPatronizePerson", 0);
    lua_setfield(L, t, "CanPatronizePerson");
    hks_pushnamedcclosure(L, lGetTimeline, 0, "lGetTimeline", 0);
    lua_setfield(L, t, "GetTimeline");
    hks_pushnamedcclosure(L, lRecruitPerson, 0, "lRecruitPerson", 0);
    lua_setfield(L, t, "RecruitPerson");
    hks_pushnamedcclosure(L, lCreatePerson, 0, "lCreatePerson", 0);
    lua_setfield(L, t, "CreatePerson");
    hks_pushnamedcclosure(L, lGrantPerson, 0, "lGrantPerson", 0);
    lua_setfield(L, t, "GrantPerson");
}

// Linux XP2 RVA 0x2cbd690
int32 IGameGreatPeople::lRecruitPerson(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    instance->RecruitPerson(static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 2)), static_cast<GameCore::GreatPersonIndividualTypes>(GameCore::Lua::Utility::GetNumberOrHash(L, 3)));
    return 0;
}

// Linux XP2 RVA 0x2cbd6e0
int32 IGameGreatPeople::lCreatePerson(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    const auto value = lua_tointeger(L, 2);
    const auto numberOrHash = GameCore::Lua::Utility::GetNumberOrHash(L, 3);
    GameCore::PlotCoord plotCoord;
    if (GameCore::Lua::Utility::GetPlotLocation(L, &plotCoord, 4, 0, nullptr)) {
        instance->CreatePerson(static_cast<GameCore::PlayerTypes>(value), static_cast<GameCore::GreatPersonIndividualTypes>(numberOrHash), plotCoord);
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2cbd540
int32 IGameGreatPeople::lGetTimeline(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_createtable(L, instance->m_vPresentTimeline.get().size(), 0);
    auto* begin2 = instance->m_vPresentTimeline.get().begin();
    auto* end2 = instance->m_vPresentTimeline.get().end();
    int i2 = 1;
    GameCore::Game::GreatPeople::TimelineEntry * it2 = const_cast<GameCore::Game::GreatPeople::TimelineEntry *>(begin2);
    while (it2 != end2) {
        lua_createtable(L, 0, 5);
        lua_pushinteger(L, static_cast<int>(it2->m_eIndividual));
        lua_setfield(L, -2, "Individual");
        lua_pushinteger(L, static_cast<int>(it2->m_eClass));
        lua_setfield(L, -2, "Class");
        lua_pushinteger(L, static_cast<int>(it2->m_eEra));
        lua_setfield(L, -2, "Era");
        lua_pushinteger(L, it2->m_iCost);
        lua_setfield(L, -2, "Cost");
        lua_pushinteger(L, static_cast<int>(it2->m_eClaimant));
        lua_setfield(L, -2, "Claimant");
        lua_rawseti(L, -2, i2);
        ++i2;
        ++it2;
    }
    return 1;
}

// Linux XP2 RVA 0x2cbd880
void IGameGreatPeople::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
