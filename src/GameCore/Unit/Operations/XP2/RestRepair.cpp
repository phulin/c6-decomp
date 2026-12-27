#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/XP2/RestRepair.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Religion.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/GetImprovementDefinitions.hpp"
#include "GameCore/DomainTypes.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Governor/Instance.hpp"
#include "GameCore/Map/CityPlots.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Resource/Manager.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Rules/Movement/Functions.hpp"
#include "GameCore/Rules/Movement/Instance.hpp"
#include "GameCore/TerritoryTypes.hpp"
#include "GameCore/Unit/HealthReligionModifiers.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Operations/Types/TypeHash.hpp"
#include "Localization/Functions.hpp"
#include "au/GameCore/Unit/Operations/XP2/RestRepair.cpp.h"

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc7fa0
UnitOperationTypes RestRepair::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dc8000
bool RestRepair::CanStart(const GameCore::Unit::Instance * pkUnit,
    const GameCore::Unit::Operations::Operation &, const GameCore::Map::Plot::Instance * pkPlot,
    bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const {
    if (!pkUnit || pkUnit->IsGreatPerson() || pkUnit->GetDamage() == 0 || pkUnit->IsWaiting()) {
        return false;
    }
    if (pkUnit->GetDomain() == GameCore::DomainTypes::DOMAIN_LAND && !pkUnit->IsEmbarked() &&
        pkUnit->GetCombat(false) > 0) {
        return false;
    }
    if (bIsExclusionTest) return true;

    const auto & player = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
    const auto * resource = pkUnit->GetDefinition()->GetStrategicResourceReference();
    if (resource) {
        player.GetResources();
        if (!GameCore::Map::Resource::Manager::CanAccessResourceForUnitHealing(
                player, static_cast<GameCore::ResourceTypes>(resource->GetCollectionIndex()))) {
            if (pkResults) {
                auto text = Localization::Lookup("LOC_UNITOPERATIONS_CANNOT_REPAIR_RESOURCE_REQUIRED");
                text << resource->GetName();
                GameCore::Reporting::AddString(*pkResults, 0x87150719u, text);
            }
            return false;
        }
    }
    if (CannotHealThisTerritory(pkUnit)) {
        if (pkResults) {
            auto text = Localization::Lookup("LOC_UNITOPERATIONS_CANNOT_REPAIR_BLOCKED_BY_POLICY");
            GameCore::Reporting::AddString(*pkResults, 0x87150719u, text);
        }
        return false;
    }

    const auto territory = GameCore::Rules::Movement::Get().GetDiplomaticTerritory(
        pkUnit->GetOwner(), pkUnit->GetPlot());
    int healRate;
    if (pkUnit->GetReligion().GetReligiousStrength() <= 0) {
        healRate = 0;
        if (territory == GameCore::TerritoryTypes::FRIENDLY_TERRITORY) {
            const auto domain = pkUnit->GetDomain();
            const auto * parameters = GameCore::Context::Globals::GetParameters();
            healRate = domain == GameCore::DomainTypes::DOMAIN_SEA
                ? parameters->COMBAT_HEAL_NAVAL_FRIENDLY() : parameters->COMBAT_HEAL_LAND_FRIENDLY();
            healRate += pkUnit->GetHealthModifiers().GetExtraFriendlyHeal();
        } else if (territory == GameCore::TerritoryTypes::NEUTRAL_TERRITORY) {
            if (!pkUnit->IsEmbarked()) {
                const auto domain = pkUnit->GetDomain();
                const auto * parameters = GameCore::Context::Globals::GetParameters();
                healRate = domain == GameCore::DomainTypes::DOMAIN_SEA
                    ? parameters->COMBAT_HEAL_NAVAL_NEUTRAL() : parameters->COMBAT_HEAL_LAND_NEUTRAL();
                healRate += pkUnit->GetHealthModifiers().GetExtraNeutralHeal();
            }
            if (pkResults && healRate <= 0) {
                auto text = Localization::Lookup("LOC_UNITOPERATION_CANNOT_HEAL_OUTSIDE_FRIENDLY_TERRITORY");
                GameCore::Reporting::AddString(*pkResults, 0x87150719u, text);
            }
        } else if (territory == GameCore::TerritoryTypes::ENEMY_TERRITORY) {
            if (!pkUnit->IsEmbarked()) {
                const auto domain = pkUnit->GetDomain();
                const auto * parameters = GameCore::Context::Globals::GetParameters();
                healRate = domain == GameCore::DomainTypes::DOMAIN_SEA
                    ? parameters->COMBAT_HEAL_NAVAL_ENEMY() : parameters->COMBAT_HEAL_LAND_ENEMY();
                healRate += pkUnit->GetHealthModifiers().GetExtraEnemyHeal();
            }
            if (pkResults && healRate <= 0) {
                auto text = Localization::Lookup("LOC_UNITOPERATION_CANNOT_HEAL_IN_ENEMY_TERRITORY");
                GameCore::Reporting::AddString(*pkResults, 0x87150719u, text);
            }
        }
    } else {
        const int districtHealRate = player.GetDistricts().GetReligionHealRate(pkPlot);
        int improvementHealRate = 0;
        if (pkPlot->GetOwner() == pkUnit->GetOwner() &&
            pkPlot->GetImprovementType() != static_cast<GameCore::ImprovementTypes>(-1) &&
            !pkPlot->IsImprovementPillaged()) {
            const auto * improvement = GameCore::Definitions::GetImprovementDefinitions().At(
                static_cast<uint>(pkPlot->GetImprovementType()));
            if (improvement && improvement->GetReligiousUnitHealRate() > 0) {
                improvementHealRate = improvement->GetReligiousUnitHealRate();
            }
        }
        healRate = districtHealRate > improvementHealRate ? districtHealRate : improvementHealRate;
        if (territory == GameCore::TerritoryTypes::FRIENDLY_TERRITORY) {
            healRate += pkUnit->GetHealthReligionModifiers().GetExtraFriendlyHealReligion();
        } else if (territory == GameCore::TerritoryTypes::NEUTRAL_TERRITORY) {
            healRate += pkUnit->GetHealthReligionModifiers().GetExtraNeutralHealReligion();
        } else if (territory == GameCore::TerritoryTypes::ENEMY_TERRITORY) {
            healRate += pkUnit->GetHealthReligionModifiers().GetExtraEnemyHealReligion();
        }
        if (pkPlot->GetOwner() == pkUnit->GetOwner()) {
            const auto * city = GameCore::Context::Globals::GetMap()->GetCityPlots().GetPurchasedByCity(
                pkPlot->GetLocation());
            if (city) healRate += city->GetReligion().GetExtraReligiousHeal();
        }
    }

    if (pkPlot->GetOwner() == pkUnit->GetOwner()) {
        const auto * city = GameCore::Context::Globals::GetMap()->GetCityPlots().GetPurchasedByCity(
            pkPlot->GetLocation());
        if (city) {
            const auto & governors = GameCore::Player::Governors::Get(
                GameCore::Context::Globals::GetPlayer(city->GetOwner()));
            const auto * governor = governors.GetAssignedGovernor(city);
            if (governor && governor->IsEstablished()) healRate += governor->GetExtraHeal();
        }
    }
    return healRate > 0;
}

} // namespace GameCore::Unit::Operations::XP2
