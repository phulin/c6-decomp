#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_RestRepair.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/GetImprovementDefinitions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Core/Common/Map_CityPlots.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Resource_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Movement/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Movement.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2daaa80
void RestRepair::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2daab50
bool RestRepair::CanStart(const Unit::Instance * pkUnit, const Operation &,
    const Map::Plot::Instance * pkPlot, bool bIsExclusionTest, ResultsType * pkResults) const {
    if (!pkUnit || pkUnit->IsGreatPerson() || pkUnit->GetDamage() == 0 || pkUnit->IsWaiting()) {
        return false;
    }
    if (pkUnit->GetDomain() == DomainTypes::DOMAIN_LAND && !pkUnit->IsEmbarked() &&
        pkUnit->GetCombat(false) > 0) {
        return false;
    }
    if (bIsExclusionTest) return true;

    const auto & player = Context::Globals::GetPlayer(pkUnit->GetOwner());
    const auto * resource = pkUnit->GetDefinition()->GetStrategicResourceReference();
    if (resource) {
        player.GetResources();
        if (!Map::Resource::Manager::CanAccessResourceForUnitHealing(
                player, static_cast<ResourceTypes>(resource->GetCollectionIndex()))) {
            if (pkResults) {
                auto text = Localization::Lookup("LOC_UNITOPERATIONS_CANNOT_REPAIR_RESOURCE_REQUIRED");
                text << resource->GetName();
                Reporting::AddString(*pkResults, 0x87150719u, text);
            }
            return false;
        }
    }
    if (CannotHealThisTerritory(pkUnit)) {
        if (pkResults) {
            auto text = Localization::Lookup("LOC_UNITOPERATIONS_CANNOT_REPAIR_BLOCKED_BY_POLICY");
            Reporting::AddString(*pkResults, 0x87150719u, text);
        }
        return false;
    }

    const auto territory = Rules::Movement::Get().GetDiplomaticTerritory(pkUnit->GetOwner(), pkUnit->GetPlot());
    int healRate = 0;
    if (pkUnit->GetReligion().GetReligiousStrength() > 0) {
        const int districtHealRate = player.GetDistricts().GetReligionHealRate(pkPlot);
        int improvementHealRate = 0;
        if (pkPlot->GetOwner() == pkUnit->GetOwner() &&
            pkPlot->GetImprovementType() != static_cast<ImprovementTypes>(-1) && !pkPlot->IsImprovementPillaged()) {
            const auto * improvement = Definitions::GetImprovementDefinitions().At(
                static_cast<uint>(pkPlot->GetImprovementType()));
            if (improvement && improvement->GetReligiousUnitHealRate() > 0) {
                improvementHealRate = improvement->GetReligiousUnitHealRate();
            }
        }
        healRate = districtHealRate > improvementHealRate ? districtHealRate : improvementHealRate;
        if (territory == TerritoryTypes::FRIENDLY_TERRITORY) {
            healRate += pkUnit->GetHealthReligionModifiers().GetExtraFriendlyHealReligion();
        } else if (territory == TerritoryTypes::NEUTRAL_TERRITORY) {
            healRate += pkUnit->GetHealthReligionModifiers().GetExtraNeutralHealReligion();
        } else if (territory == TerritoryTypes::ENEMY_TERRITORY) {
            healRate += pkUnit->GetHealthReligionModifiers().GetExtraEnemyHealReligion();
        }

        if (pkPlot->GetOwner() == pkUnit->GetOwner()) {
            const auto * city = Context::Globals::GetMap()->GetCityPlots().GetPurchasedByCity(pkPlot->GetLocation());
            if (city) healRate += city->GetReligion().GetExtraReligiousHeal();
        }
    } else if (territory == TerritoryTypes::FRIENDLY_TERRITORY) {
        const auto domain = pkUnit->GetDomain();
        const auto * parameters = Context::Globals::GetParameters();
        healRate = domain == DomainTypes::DOMAIN_SEA
            ? parameters->COMBAT_HEAL_NAVAL_FRIENDLY() : parameters->COMBAT_HEAL_LAND_FRIENDLY();
        healRate += pkUnit->GetHealthModifiers().GetExtraFriendlyHeal();
    } else if (territory == TerritoryTypes::NEUTRAL_TERRITORY) {
        if (!pkUnit->IsEmbarked()) {
            const auto domain = pkUnit->GetDomain();
            const auto * parameters = Context::Globals::GetParameters();
            healRate = domain == DomainTypes::DOMAIN_SEA
                ? parameters->COMBAT_HEAL_NAVAL_NEUTRAL() : parameters->COMBAT_HEAL_LAND_NEUTRAL();
            healRate += pkUnit->GetHealthModifiers().GetExtraNeutralHeal();
        }
        if (pkResults && healRate <= 0) {
            auto text = Localization::Lookup("LOC_UNITOPERATION_CANNOT_HEAL_OUTSIDE_FRIENDLY_TERRITORY");
            Reporting::AddString(*pkResults, 0x87150719u, text);
        }
    } else if (territory == TerritoryTypes::ENEMY_TERRITORY) {
        if (!pkUnit->IsEmbarked()) {
            const auto domain = pkUnit->GetDomain();
            const auto * parameters = Context::Globals::GetParameters();
            healRate = domain == DomainTypes::DOMAIN_SEA
                ? parameters->COMBAT_HEAL_NAVAL_ENEMY() : parameters->COMBAT_HEAL_LAND_ENEMY();
            healRate += pkUnit->GetHealthModifiers().GetExtraEnemyHeal();
        }
        if (pkResults && healRate <= 0) {
            auto text = Localization::Lookup("LOC_UNITOPERATION_CANNOT_HEAL_IN_ENEMY_TERRITORY");
            Reporting::AddString(*pkResults, 0x87150719u, text);
        }
    }

    return healRate > 0;
}

// Linux XP2 RVA 0x2daafe0
void RestRepair::Start(Unit::Instance * pkUnit, const Node &, StartData &) {
    Reporting::Event::Send(Reporting::Event::Type(0x3d4006f2u, GetHash()),
        pkUnit->GetComponentID());
}

// Linux XP2 RVA 0x2dab030
bool RestRepair::Update(Unit::Instance * pkUnit, const Node &, ProcessingData & kCallerData) {
    if (pkUnit->GetDamage() > 0) {
        pkUnit->FinishMoves();
    }
    kCallerData.bDone = false;
    return false;
}

// Linux XP2 RVA 0x2dab060
bool RestRepair::CheckComplete(Unit::Instance * pkUnit, const Node &, ProcessingData & kCallerData) {
    if (pkUnit->GetDamage() > 0 && !CannotHealThisTerritory(pkUnit)) {
        kCallerData.bDone = false;
        return true;
    }
    kCallerData.bDone = true;
    Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_AWAKE);
    return false;
}

// Linux XP2 RVA 0x2dab0c0
bool RestRepair::TurnStartCheck(Unit::Instance * pkUnit) {
    if (pkUnit->GetDamage() > 0 && !CannotHealThisTerritory(pkUnit)) {
        return false;
    }
    Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_AWAKE);
    return true;
}

// Linux XP2 RVA 0x2dab130
bool RestRepair::CannotHealThisTerritory(const Unit::Instance * pkUnit) const {
    const auto & player = Context::Globals::GetPlayer(pkUnit->GetOwner());
    const auto territory = Rules::Movement::Get().GetDiplomaticTerritory(pkUnit->GetOwner(), pkUnit->GetPlot());
    if (territory == TerritoryTypes::ENEMY_TERRITORY && player.GetUnits().IsNoForeignHeal()) {
        return true;
    }
    if (territory == TerritoryTypes::NEUTRAL_TERRITORY && player.GetUnits().IsNoNeutralHeal()) {
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2daaab0
RestRepair * RestRepair::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_OPERATIONS("Unit_Operations_RestRepair.cpp"),
        33, 51, 0) RestRepair();
}

// Linux XP2 RVA 0x2daaaf0
UnitOperationTypes RestRepair::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2daab20
RestRepair::RestRepair() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2dab110
Request RestRepair::MakeRequest() {
    return Request(GetOperationType());
}

} // namespace GameCore::Unit::Operations
