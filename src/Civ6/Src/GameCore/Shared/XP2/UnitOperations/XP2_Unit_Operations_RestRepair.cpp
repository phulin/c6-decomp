#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Shared/XP2/UnitOperations/XP2_Unit_Operations_RestRepair.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/GetImprovementDefinitions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_CityPlots.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Resource_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Movement/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Movement.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthReligionModifiers.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthModifiers.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitOperations.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "au/GameCore/Unit/Operations/XP2/RestRepair.cpp.h"

namespace GameCore::Unit::Operations::XP2 {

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
