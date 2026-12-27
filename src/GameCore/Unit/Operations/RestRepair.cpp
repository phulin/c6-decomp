#include "GameCore/Unit/Operations/RestRepair.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Religion.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/GetImprovementDefinitions.hpp"
#include "GameCore/DomainTypes.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Map/CityPlots.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Resource/Manager.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Rules/Movement/Functions.hpp"
#include "GameCore/Rules/Movement/Instance.hpp"
#include "GameCore/TerritoryTypes.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"
#include "GameCore/Unit/HealthReligionModifiers.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Operations/ProcessingData.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "GameCore/UnitActivityTypes.hpp"
#include "Localization/Functions.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Unit/Operations/RestRepair.cpp.h"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2daaa80
void RestRepair::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2daaab0
RestRepair * RestRepair::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_RestRepair.cpp",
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

} // namespace GameCore::Unit::Operations
