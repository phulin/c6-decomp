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
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Movement/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Movement.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthModifiers.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthReligionModifiers.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/Unit/Operations/RestRepair.cpp.h"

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

} // namespace GameCore::Unit::Operations
