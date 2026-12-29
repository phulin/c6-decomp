#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.parts/EmergencyReference.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_GameEventHandler.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ObjectPool.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Alliance.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Objects_ArtifactExtraction.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Belief.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Congress.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Objects_CombatResults.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_City.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_District.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Emergency.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_PotentialTradeRoute.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Team.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_TradeRoute.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Unit.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Objects_UnitDeath.h"
#include "Civ6/Src/GameCore/Shared/Utilities.parts/CachedValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/CultureTourism.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/DistrictsIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/DistrictsList.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/Growth.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/GrowthCity.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstanceID.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceYieldAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Population.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceLiberator.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceFounded.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceCulturalIdentity.inl"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionCombatBonus.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/Member.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/MemberDamage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/ResultsFinalDamage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/AttackType.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/ResultsDamage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPlacement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingExclusions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingGrantFortification.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingRegionalRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationType.parts/CommemorationType.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.parts/Policy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.parts/UnitAbilityPermanent.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.parts/UnitAbility.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.parts/UnitPromotion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.parts/InstanceEstablished.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/Growth.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionInCity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/Member.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/Results.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationType.parts/CommemorationType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.parts/Government.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.parts/Policy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.parts/UnitAbility.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.parts/UnitPromotion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.inl"
#include <memory>
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.parts/GreatPersonIndividualReference.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Belief.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Reconstruction/inc/GameEffects/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerHasImprovement.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTerritory.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTypeHash.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/ImprovementInitializationParameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWonder.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWorking.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Belief.parts/Belief.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/ImprovementInitializationParameters.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.inl"

template<class T>
GameEffects::ModifierObjectReference DefaultMakeObject() {
    GameEffects::Memory::Allocator<T> allocator;
    return GameEffects::GetObjectPool()->Share(
        std::allocate_shared<T>(allocator));
}

template<class T, class Arg0>
GameEffects::ModifierObjectReference DefaultMakeObject(const Arg0& arg0) {
    GameEffects::Memory::Allocator<T> allocator;
    return GameEffects::GetObjectPool()->Share(
        std::allocate_shared<T>(allocator, arg0));
}

template<class T, class Arg0, class Arg1>
GameEffects::ModifierObjectReference DefaultMakeObject(const Arg0& arg0, const Arg1& arg1) {
    GameEffects::Memory::Allocator<T> allocator;
    return GameEffects::GetObjectPool()->Share(
        std::allocate_shared<T>(allocator, arg0, arg1));
}

template<class T, class Arg0, class Arg1, class Arg2>
GameEffects::ModifierObjectReference DefaultMakeObject(
        const Arg0& arg0, const Arg1& arg1, const Arg2& arg2) {
    GameEffects::Memory::Allocator<T> allocator;
    return GameEffects::GetObjectPool()->Share(
        std::allocate_shared<T>(allocator, arg0, arg1, arg2));
}

namespace GameEffects {

// Linux XP2 RVA 0x23292e0
const char * SubRequirementStateIcon(GameEffects::SubRequirementState curState) noexcept {
    switch (static_cast<unsigned>(curState)) {
        case 0: return "[ICON_Bolt]";
        case 1: return "[ICON_Checkmark]";
        case 2: return "[ICON_CheckSuccess]";
        case 3: return "[ICON_CheckFail]";
        default: return nullptr;
    }
}

// Linux XP2 RVA 0x233d560
std::string StringOrEmpty(const char * value) {
    if (!value) return {};
    return std::string(value);
}

// Linux XP2 RVA 0x242e7d0
GameEffects::BeliefReference MakeBeliefReference(GameCore::PlayerTypes p, GameCore::ReligionTypes r, GameCore::BeliefTypes b) {
    return {b, {p, r}};
}

// Linux XP2 RVA 0x242eb00
GameEffects::CityReference MakeCityReference(GameCore::City::Instance * city) { return city; }

// Linux XP2 RVA 0x242ec10
GameEffects::DistrictReference MakeDistrictReference(GameCore::District::Instance * district) { return district; }

// Linux XP2 RVA 0x233e320
ModifierObjectReference MakeObject(const GameCore::City::Instance * pCity) {
    if (pCity) {
        ModifierObjectReference object = pCity->GetModifierObject();
        if (!object) {
            object = MakeObject(pCity, CitySubType::Base, 0);
            pCity->SetModifierObject(object);
        }
        return object;
    }
    return nullptr;
}

// Linux XP2 RVA 0x233e900
ModifierObjectReference MakeObject(const GameCore::Player::Instance * pPlayer) {
    if (pPlayer) {
        ModifierObjectReference object = pPlayer->GetModifierObject();
        if (!object) {
            object = MakeObject(pPlayer, PlayerSubType::Base, 0);
            pPlayer->SetModifierObject(object);
        }
        return object;
    }
    return nullptr;
}

// Linux XP2 RVA 0x233ef40
ModifierObjectReference MakeObject(const GameCore::TeamTypes eTeam) {
    return DefaultMakeObject<Objects::Team>(eTeam);
}

// Linux XP2 RVA 0x233f260
ModifierObjectReference MakeObject(const GameCore::Combat::Results * pCombatResults,
        int NumKilledUnits) {
    return DefaultMakeObject<Objects::UnitDeath>(pCombatResults, NumKilledUnits);
}

// Linux XP2 RVA 0x233f590
ModifierObjectReference MakeObject(const GameCore::Unit::Instance * pUnit) {
    if (pUnit) {
        ModifierObjectReference object = pUnit->GetModifierObject();
        if (!object) {
            object = MakeObject(pUnit, UnitSubType::Base, 0);
            pUnit->SetModifierObject(object);
        }
        return object;
    }
    return nullptr;
}

// Linux XP2 RVA 0x233fc30
ModifierObjectReference MakeObject(const GameCore::Combat::Results * results) {
    return DefaultMakeObject<Objects::CombatResults>(results);
}

// Linux XP2 RVA 0x2341a20
ModifierObjectReference MakeObject(const ImprovementReference & improvement) {
    return DefaultMakeObject<Objects::Improvement>(improvement);
}

// Linux XP2 RVA 0x2372b60
ModifierObjectReference MakeObject(GameCore::PlotCoord iPlot, int iTurn) {
    return DefaultMakeObject<Objects::ArtifactExtraction>(iPlot, iTurn);
}

// Linux XP2 RVA 0x23990a0
ModifierObjectReference MakeObject(const GameCore::District::Instance * district) {
    return MakeObject(district, DistrictSubType::Base, 0);
}

// Linux XP2 RVA 0x239a9d0
ModifierObjectReference MakeTradeRouteObject(const GameCore::Player::CityID & start,
        const GameCore::Player::CityID & end) {
    return DefaultMakeObject<Objects::TradeRoute>(start, end);
}

// Linux XP2 RVA 0x239ab20
ModifierObjectReference MakePotentialTradeRouteObject(
        const GameCore::Player::CityID & start, const GameCore::Player::CityID & end) {
    return DefaultMakeObject<Objects::PotentialTradeRoute>(start, end);
}

// Linux XP2 RVA 0x239e330
ModifierObjectReference MakeObject(const AllianceReference & alliance) {
    return DefaultMakeObject<Objects::Alliance>(alliance);
}

// Linux XP2 RVA 0x239e340
AllianceReference MakeAllianceReference(const GameCore::Player::Instance * a,
        const GameCore::Player::Instance * b, GameCore::AllianceTypes c) {
    return {GameCore::PlayerTypes(a->GetID()), GameCore::PlayerTypes(b->GetID()), c};
}

// Linux XP2 RVA 0x239f940
ModifierObjectReference MakeObject(const GameCore::Governor::Instance * governor,
        GovernorSubType subType, int32_t subValue) {
    return DefaultMakeObject<Objects::Governor>(governor, subType, subValue);
}

// Linux XP2 RVA 0x23ddac0
ModifierObjectReference GetModifierObject(int instanceId) {
    return GetObjectPool()->FindObject(instanceId);
}

// Linux XP2 RVA 0x23ddae0
ModifierObjectReference MakeGameObject(GameSubType subType, int32_t subValue) {
    return DefaultMakeObject<Objects::Game>(subType, subValue);
}

// Linux XP2 RVA 0x23ddb10
ModifierObjectReference MakeObject(const GameCore::City::Instance * pCity,
        CitySubType subType, int32_t subValue) {
    if (subType != CitySubType::Governor) return DefaultMakeObject<Objects::City>(pCity, subType, subValue);
    return {};
}

// Linux XP2 RVA 0x23ddb50
ModifierObjectReference MakeObject(const GameCore::Trade::Route * route) {
    return DefaultMakeObject<Objects::TradeRoute>(route);
}

// Linux XP2 RVA 0x23ddb70
ModifierObjectReference MakeObject(const GameCore::District::Instance * district,
        DistrictSubType subType, int32_t subValue) {
    return DefaultMakeObject<Objects::District>(district, subType, subValue);
}

// Linux XP2 RVA 0x23ddba0
ModifierObjectReference MakeObject(const GameCore::District::Instance * district,
        GameCore::BuildingTypes building) {
    const auto * definition = GameCore::Definitions::GetBuildingDefinitions().Find(
        static_cast<uint32_t>(building));
    if (definition) return MakeObject(district, DistrictSubType::Building,
        static_cast<int32_t>(definition->GetTypeHash()));
    return nullptr;
}

// Linux XP2 RVA 0x23ddbf0
ModifierObjectReference MakeObject(const GameCore::Player::Instance * pPlayer,
        PlayerSubType subType, int32_t subValue) {
    return DefaultMakeObject<Objects::Player>(pPlayer, subType, subValue);
}

// Linux XP2 RVA 0x23ddc20
ModifierObjectReference MakeObject(const GameCore::Player::Instance * pPlayer,
        GameCore::CivicTypes civic) {
    const auto * definition = GameCore::Definitions::GetCivicDefinitions().Find(
        static_cast<uint32_t>(civic));
    if (definition) return MakeObject(pPlayer, PlayerSubType::Civic,
        static_cast<int32_t>(definition->GetTypeHash()));
    return {};
}

// Linux XP2 RVA 0x23ddc70
ModifierObjectReference MakeObject(const GameCore::Player::Instance * pPlayer,
        GameCore::GovernmentTypes government) {
    const auto * definition = GameCore::Definitions::GetGovernmentDefinitions().Find(
        static_cast<uint32_t>(government));
    if (definition) return MakeObject(pPlayer, PlayerSubType::Government,
        static_cast<int32_t>(definition->GetTypeHash()));
    return nullptr;
}

// Linux XP2 RVA 0x23ddcc0
ModifierObjectReference MakeObject(const GameCore::Player::Instance * pPlayer,
        GameCore::PolicyTypes policy) {
    const auto * definition = GameCore::Definitions::GetPolicyDefinitions().Find(
        static_cast<uint32_t>(policy));
    if (definition) return MakeObject(pPlayer, PlayerSubType::Policy,
        static_cast<int32_t>(definition->GetTypeHash()));
    return nullptr;
}

// Linux XP2 RVA 0x23ddd10
ModifierObjectReference MakeObject(const GameCore::Player::Instance * pPlayer,
        GameCore::TechTypes tech) {
    const auto * definition = GameCore::Definitions::GetTechnologyDefinitions().Find(
        static_cast<uint32_t>(tech));
    if (definition) return MakeObject(pPlayer, PlayerSubType::Technology,
        static_cast<int32_t>(definition->GetTypeHash()));
    return nullptr;
}

// Linux XP2 RVA 0x23ddd60
ModifierObjectReference MakeObject(const GameCore::Player::Instance * pPlayer,
        GameCore::CommemorationTypes commemoration) {
    const auto * definition = GameCore::Definitions::GetCommemorationTypeDefinitions().Find(
        static_cast<uint32_t>(commemoration));
    if (definition) return MakeObject(pPlayer, PlayerSubType::Commemoration,
        static_cast<int32_t>(definition->GetTypeHash()));
    return nullptr;
}

// Linux XP2 RVA 0x23dddb0
ModifierObjectReference MakeObject(const GameCore::Unit::Instance * pUnit,
        UnitSubType subType, int32_t subValue) {
    return DefaultMakeObject<Objects::Unit>(pUnit, subType, subValue);
}

// Linux XP2 RVA 0x23ddde0
ModifierObjectReference MakeObject(const GameCore::Unit::Instance * pUnit,
        GameCore::UnitPromotionTypes ePromotion) {
    const auto * definition = GameCore::Definitions::GetUnitPromotionDefinitions().Find(
        static_cast<uint32_t>(ePromotion));
    if (definition) return MakeObject(pUnit, UnitSubType::Promotion,
        static_cast<int32_t>(definition->GetTypeHash()));
    return nullptr;
}

// Linux XP2 RVA 0x23dde30
ModifierObjectReference MakeObject(const GameCore::Unit::Instance * pUnit,
        GameCore::UnitAbilityTypes eAbility) {
    const auto * definition = GameCore::Definitions::GetUnitAbilityDefinitions().Find(
        static_cast<uint32_t>(eAbility));
    if (definition) return MakeObject(pUnit, UnitSubType::Promotion,
        static_cast<int32_t>(definition->GetTypeHash()));
    return nullptr;
}

// Linux XP2 RVA 0x23dde80
ModifierObjectReference MakeObject(const BeliefReference & belief) {
    return DefaultMakeObject<Objects::Belief>(belief);
}

// Linux XP2 RVA 0x23dde90
ModifierObjectReference MakeObject(const EmergencyReference & emergency) {
    return DefaultMakeObject<Objects::Emergency>(emergency);
}

// Linux XP2 RVA 0x23ddea0
ModifierObjectReference MakeCongressObject() {
    return DefaultMakeObject<Objects::Congress>();
}

template<class T>
bool ComponentID_LessThan(const T* a, const T* b);

// Linux XP2 RVA 0x242e6e0
template<>
bool ComponentID_LessThan(const GameCore::Unit::Instance* a, const GameCore::Unit::Instance* b) {
    if (!a || !b) return !a && b;
    const auto first = a->GetComponentID();
    return first < b->GetComponentID();
}

// Linux XP2 RVA 0x23de240
GreatPersonIndividualReference::GreatPersonIndividualReference()
    : Unit(nullptr), eGreatPersonIndividual(GameCore::GreatPersonIndividualTypes::NO_GREAT_PERSON_INDIVIDUAL) {}

// Linux XP2 RVA 0x23de250
GreatPersonIndividualReference::GreatPersonIndividualReference(
    UnitReference unit, GameCore::GreatPersonIndividualTypes individual)
    : Unit(unit), eGreatPersonIndividual(individual) {}

// Linux XP2 RVA 0x23de260
bool GreatPersonIndividualReference::operator==(const GameEffects::GreatPersonIndividualReference & other) const {
    return other.Unit == Unit && other.eGreatPersonIndividual == eGreatPersonIndividual;
}

// Linux XP2 RVA 0x23de280
bool GreatPersonIndividualReference::operator<(const GameEffects::GreatPersonIndividualReference & other) const {
    return ComponentID_LessThan(Unit, other.Unit) && eGreatPersonIndividual < other.eGreatPersonIndividual;
}

// Linux XP2 RVA 0x23ddeb0
ImprovementReference::ImprovementReference() {
    PlotIndex = -1;
    eImprovement = static_cast<GameCore::ImprovementTypes>(-1);
    ePlayerId = static_cast<GameCore::PlayerTypes>(-1);
}

// Linux XP2 RVA 0x23dded0
ImprovementReference::ImprovementReference(const GameCore::Map::Plot::Instance * plot, const GameCore::ImprovementTypes improvement)
    : PlotIndex(-1), eImprovement(improvement), ePlayerId(static_cast<GameCore::PlayerTypes>(-1)) {
    if (plot) {
        PlotIndex = plot->GetIndex();
        CityId = plot->GetCityAttributes().GetOwningCity();
        ePlayerId = plot->GetImprovementOwner();
    }
}

// Linux XP2 RVA 0x23ddf40
ImprovementReference::ImprovementReference(const GameCore::Player::CityID owner, const GameCore::Map::Plot::Instance * plot, const GameCore::ImprovementTypes improvement)
    : CityId(owner), PlotIndex(-1), eImprovement(improvement) {
    if (plot) {
        PlotIndex = plot->GetIndex();
        ePlayerId = plot->GetImprovementOwner();
    } else {
        ePlayerId = owner.GetOwner();
    }
}

// Linux XP2 RVA 0x23ddfa0
ImprovementReference::ImprovementReference(const GameCore::Map::Plot::Instance * plot, const GameCore::ImprovementTypes improvement, const GameCore::PlayerTypes ePlayer)
    : PlotIndex(-1), eImprovement(improvement), ePlayerId(ePlayer) {
    if (plot) {
        PlotIndex = plot->GetIndex();
        CityId = plot->GetCityAttributes().GetOwningCity();
    }
}

// Linux XP2 RVA 0x242ea20
GameEffects::ImprovementReference ImprovementReference::Create(GameCore::Map::Plot::Instance * plot, const GameCore::ImprovementInitializationParameters & kParams) {
    return ImprovementReference(plot, kParams.m_eType);
}

bool ImprovementReference::operator<(const GameEffects::ImprovementReference & other) const {
    return std::make_tuple(PlotIndex, eImprovement, CityId, ePlayerId) <
           std::make_tuple(other.PlotIndex, other.eImprovement, other.CityId, other.ePlayerId);
}

// Linux XP2 RVA 0x23de1d0
PlotGoodyHutReference::PlotGoodyHutReference()
    : Plot(nullptr), eGoodyHut(static_cast<decltype(eGoodyHut)>(-1)) {}

// Linux XP2 RVA 0x23de1e0
PlotGoodyHutReference::PlotGoodyHutReference(const GameCore::Map::Plot::Instance * plot, GameCore::GoodyHutTypes goody)
    : Plot(const_cast<PlotReference>(plot)), eGoodyHut(goody) {}

// Linux XP2 RVA 0x23de1f0
bool PlotGoodyHutReference::operator==(const PlotGoodyHutReference& other) const {
    return other.Plot == Plot && other.eGoodyHut == eGoodyHut;
}

// Linux XP2 RVA 0x242e740
template<class T>
bool Index_LessThan(const T* a, const T* b) {
    if (!a || !b) return !a && b;
    return a->GetIndex() < b->GetIndex();
}

// Linux XP2 RVA 0x23de210
bool PlotGoodyHutReference::operator<(const PlotGoodyHutReference& other) const {
    return Index_LessThan(Plot, other.Plot) && eGoodyHut < other.eGoodyHut;
}

// Linux XP2 RVA 0x242f410
GameEffects::PlotGoodyHutReference PlotGoodyHutReference::Create(const GameCore::Map::Plot::Instance * plot, GameCore::GoodyHutTypes goody) {
    return {plot, goody};
}

// Linux XP2 RVA 0x23de160
UnitGoodyHutReference::UnitGoodyHutReference()
    : Unit(nullptr), eGoodyHut(static_cast<decltype(eGoodyHut)>(-1)) {}

// Linux XP2 RVA 0x23de170
UnitGoodyHutReference::UnitGoodyHutReference(UnitReference unit, GameCore::GoodyHutTypes goody)
    : Unit(unit), eGoodyHut(goody) {}

// Linux XP2 RVA 0x23de180
bool UnitGoodyHutReference::operator==(const UnitGoodyHutReference& other) const {
    return other.Unit == Unit && other.eGoodyHut == eGoodyHut;
}

// Linux XP2 RVA 0x242f330
GameEffects::UnitGoodyHutReference UnitGoodyHutReference::Create(GameCore::Unit::Instance * unit, GameCore::GoodyHutTypes goody) {
    return {unit, goody};
}

template<class T>
bool ComponentID_LessThan(const T* a, const T* b);

template<>
bool ComponentID_LessThan(const GameCore::Unit::Instance* a, const GameCore::Unit::Instance* b);

// Linux XP2 RVA 0x23de1a0
bool UnitGoodyHutReference::operator<(const GameEffects::UnitGoodyHutReference & other) const {
    return ComponentID_LessThan(Unit, other.Unit) && eGoodyHut < other.eGoodyHut;
}

} // namespace GameEffects
