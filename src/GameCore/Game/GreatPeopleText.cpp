#include "GameCore/Optional.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Definition/GreatWork.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Culture.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameEffects/DatabaseUtility.hpp"
#include "GameEffects/IModifierDefinition.hpp"
#include "GameEffects/Instance.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "au/GameCore/Game/GreatPeopleText.cpp.h"

namespace GameCore::Game {

// Linux XP2 RVA 0x29d0fb0
void GreatPeople::GetActionUsageText(GreatPersonIndividualTypes eIndividual, String::Basic& sText,
                                     bool bIncludePastGreatWorks) const {
    sText = "";
    if (eIndividual == static_cast<GreatPersonIndividualTypes>(-1)) return;

    const auto* pkGame = Context::Globals::GetGame();
    const auto* pkIndividual = Definitions::GetGreatPersonIndividualDefinitions().At(static_cast<uint>(eIndividual));
    if (!pkGame || !pkIndividual) return;
    const auto* pkClass = pkIndividual->GetGreatPersonClassReference();
    if (!pkClass) return;
    const auto* pkUnit = pkClass->GetUnitReference();
    if (!pkUnit) return;

    if (pkUnit->IsFoundReligion()) {
        sText += Localization::Lookup("LOC_GREATPERSON_ACTION_USAGE_FOUND_RELIGION").toUTF8();
        return;
    }
    if (pkIndividual->GetGreatWorkCollection().GetCount()) {
        if (bIncludePastGreatWorks || Culture::Get().CanAddGreatWork(eIndividual))
            sText += Localization::Lookup("LOC_GREATPERSON_ACTION_USAGE_CREATE_GREAT_WORK").toUTF8();
        return;
    }
    if (pkIndividual->GetActionCharges() > 0) {
        if (pkIndividual->IsActionRequiresUnownedTile()) {
            if (sText != "") sText += " ";
            sText += Localization::Lookup("LOC_GREATPERSON_ACTION_USAGE_ON_UNOWNED_TILE").toUTF8();
        } else if (!pkIndividual->IsActionRequiresOwnedTile()) {
            if (sText != "") sText += " ";
            sText += Localization::Lookup("LOC_GREATPERSON_ACTION_USAGE_DOES_NOT_NEED_OWNED_TILE").toUTF8();
        }
        if (pkIndividual->IsActionRequiresEnemyTerritory()) {
            if (sText != "") sText += " ";
            sText += Localization::Lookup("LOC_GREATPERSON_ACTION_USAGE_ENEMY_TERRITORY").toUTF8();
        }
        if (pkIndividual->IsActionRequiresNonHostileTerritory()) {
            if (sText != "") sText += " ";
            sText += Localization::Lookup("LOC_GREATPERSON_ACTION_USAGE_NONHOSTILE_TERRITORY").toUTF8();
        }
        if (pkIndividual->IsActionRequiresCityStateTerritory()) {
            if (sText != "") sText += " ";
            sText += Localization::Lookup("LOC_GREATPERSON_ACTION_USAGE_CITY_STATE_TERRITORY").toUTF8();
        }
        if (pkIndividual->IsActionRequiresSuzerainTerritory()) {
            if (sText != "") sText += " ";
            sText += Localization::Lookup("LOC_GREATPERSON_ACTION_USAGE_SUZERAIN_TERRITORY").toUTF8();
        }
        if (pkIndividual->IsActionRequiresAdjacentBarbarianUnit()) {
            if (sText != "") sText += " ";
            sText += Localization::Lookup("LOC_GREATPERSON_ACTION_USAGE_ADJACENT_BARBARIAN_UNIT").toUTF8();
        }
        if (pkIndividual->IsActionRequiresAdjacentMountain()) {
            if (sText != "") sText += " ";
            sText += Localization::Lookup("LOC_GREATPERSON_ACTION_USAGE_ADJACENT_MOUNTAIN").toUTF8();
        }
        if (pkIndividual->IsActionRequiresAdjacentOwnedTile()) {
            if (sText != "") sText += " ";
            sText += Localization::Lookup("LOC_GREATPERSON_ACTION_USAGE_ADJACENT_TO_OWNED_TILE").toUTF8();
        }
        if (pkIndividual->GetActionRequiresCityGreatWorkObjectType() && pkIndividual->GetActionRequiresCityGreatWorkObjectTypeReference()) {
            if (sText != "") sText += " ";
            auto kText = Localization::Lookup("LOC_GREATPERSON_ACTION_USAGE_CITY_GREAT_WORK_OBJECT");
            kText << pkIndividual->GetActionRequiresCityGreatWorkObjectTypeReference()->GetName();
            kText << pkIndividual->GetActionRequiresCityGreatWorkObjectTypeReference()->GetIconString();
            sText += kText.toUTF8();
        }
        if (pkIndividual->GetActionRequiresCompletedDistrictType() && pkIndividual->GetActionRequiresCompletedDistrictReference()) {
            if (sText != "") sText += " ";
            auto kText = Localization::Lookup("LOC_GREATPERSON_ACTION_USAGE_ON_COMPLETED_DISTRICT");
            kText << pkIndividual->GetActionRequiresCompletedDistrictReference()->GetName();
            sText += kText.toUTF8();
        }
        if (pkIndividual->IsActionRequiresIncompleteSpaceRaceProject()) {
            if (sText != "") sText += " ";
            sText += Localization::Lookup("LOC_GREATPERSON_ACTION_USAGE_ON_INCOMPLETE_SPACE_RACE_PROJECT").toUTF8();
        }
        if (pkIndividual->IsActionRequiresIncompleteWonder()) {
            if (sText != "") sText += " ";
            sText += Localization::Lookup("LOC_GREATPERSON_ACTION_USAGE_ON_INCOMPLETE_WONDER").toUTF8();
        }
        if (pkIndividual->GetActionRequiresMilitaryUnitDomain()) {
            if (sText != "") sText += " ";
            const auto eDomain = Definition::Utility::NameToDomainType(pkIndividual->GetActionRequiresMilitaryUnitDomainHash());
            if (eDomain == static_cast<DomainTypes>(2)) {
                sText += Localization::Lookup("LOC_GREATPERSON_ACTION_USAGE_ON_MILITARY_LAND_UNIT").toUTF8();
            } else if (eDomain == static_cast<DomainTypes>(1)) {
                sText += Localization::Lookup("LOC_GREATPERSON_ACTION_USAGE_ON_MILITARY_AIR_UNIT").toUTF8();
            } else if (eDomain == static_cast<DomainTypes>(0)) {
                sText += Localization::Lookup("LOC_GREATPERSON_ACTION_USAGE_ON_MILITARY_SEA_UNIT").toUTF8();
            }
        }
        if (pkIndividual->IsActionRequiresNoMilitaryUnit()) {
            if (sText != "") sText += " ";
            sText += Localization::Lookup("LOC_GREATPERSON_ACTION_USAGE_NO_MILITARY_UNIT").toUTF8();
        }
        if (pkIndividual->GetActionRequiresOnOrAdjacentFeatureType() && pkIndividual->GetActionRequiresOnOrAdjacentFeatureTypeReference()) {
            if (sText != "") sText += " ";
            auto kText = Localization::Lookup("LOC_GREATPERSON_ACTION_USAGE_ON_OR_ADJACENT_TO_FEATURE");
            kText << pkIndividual->GetActionRequiresOnOrAdjacentFeatureTypeReference()->GetName();
            sText += kText.toUTF8();
        }
        if (pkIndividual->IsActionRequiresOnOrAdjacentNaturalWonder()) {
            if (sText != "") sText += " ";
            sText += Localization::Lookup("LOC_GREATPERSON_ACTION_USAGE_ON_OR_ADJACENT_TO_NATURAL_WONDER").toUTF8();
        }
        if (pkIndividual->GetActionRequiresUnitMilitaryFormation()) {
            if (sText != "") sText += " ";
            const auto eFormation = Definition::Utility::NameToMilitaryFormationType(pkIndividual->GetActionRequiresUnitMilitaryFormationHash());
            const auto eDomain = Definition::Utility::NameToDomainType(pkIndividual->GetActionRequiresMilitaryUnitDomainHash());
            if (eDomain != static_cast<DomainTypes>(0)) {
                switch (eFormation) {
                case static_cast<MilitaryFormationTypes>(0):
                    sText += Localization::Lookup("LOC_GREATPERSON_ACTION_USAGE_ON_UNIT_STANDARD_MILITARY_FORMATION").toUTF8();
                    break;
                case static_cast<MilitaryFormationTypes>(1):
                    sText += Localization::Lookup("LOC_GREATPERSON_ACTION_USAGE_ON_UNIT_CORPS_MILITARY_FORMATION").toUTF8();
                    break;
                case static_cast<MilitaryFormationTypes>(2):
                    sText += Localization::Lookup("LOC_GREATPERSON_ACTION_USAGE_ON_UNIT_ARMY_MILITARY_FORMATION").toUTF8();
                    break;
                }
            } else {
                switch (eFormation) {
                case static_cast<MilitaryFormationTypes>(0):
                    sText += Localization::Lookup("LOC_GREATPERSON_ACTION_USAGE_ON_UNIT_STANDARD_MILITARY_FORMATION_SEA").toUTF8();
                    break;
                case static_cast<MilitaryFormationTypes>(1):
                    sText += Localization::Lookup("LOC_GREATPERSON_ACTION_USAGE_ON_UNIT_CORPS_MILITARY_FORMATION_SEA").toUTF8();
                    break;
                case static_cast<MilitaryFormationTypes>(2):
                    sText += Localization::Lookup("LOC_GREATPERSON_ACTION_USAGE_ON_UNIT_ARMY_MILITARY_FORMATION_SEA").toUTF8();
                    break;
                }
            }
        }
        if (pkIndividual->GetActionRequiresLandMilitaryUnitWithinXTiles()) {
            if (sText != "") sText += " ";
            sText += Localization::Lookup("LOC_UNITCOMMAND_ACTIVATE_GREAT_PERSON_REQUIRES_NEARBY_VALID_UNIT").toUTF8();
        }
        if (pkIndividual->GetActionRequiresNearbyUnitWithTagA() || pkIndividual->GetActionRequiresNearbyUnitWithTagB()) {
            if (sText != "") sText += " ";
            sText += Localization::Lookup("LOC_UNITCOMMAND_ACTIVATE_GREAT_PERSON_REQUIRES_NEARBY_VALID_UNIT").toUTF8();
        }
        if (pkIndividual->IsActionRequiresVisibleLuxury()) {
            if (sText != "") sText += " ";
            sText += Localization::Lookup("LOC_GREATPERSON_ACTION_USAGE_ON_LUXURY_RESOURCE").toUTF8();
        }
        if (pkIndividual->IsActionRequiresPlayerRelicSlot()) {
            if (sText != "") sText += " ";
            sText += Localization::Lookup("LOC_GREATPERSON_ACTION_USAGE_OPEN_PLAYER_RELIC_SLOT").toUTF8();
        }
        if (pkIndividual->GetActionRequiresMissingBuildingType() && pkIndividual->GetActionRequiresMissingBuildingTypeReference()) {
            if (sText != "") sText += " ";
            auto kText = Localization::Lookup("LOC_GREATPERSON_ACTION_USAGE_ON_MISSING_BUILDING");
            kText << pkIndividual->GetActionRequiresMissingBuildingTypeReference()->GetName();
            sText += kText.toUTF8();
        }
        if (sText == "") sText += Localization::Lookup("LOC_GREATPERSON_ACTION_USAGE_ANYWHERE").toUTF8();
        if (pkIndividual->GetActionRequiresGoldCost().IsValid()) {
            if (sText != "") sText += " ";
            auto kText = Localization::Lookup("LOC_GREATPERSON_ACTION_USAGE_GOLD_COST");
            kText << pkIndividual->GetActionRequiresGoldCost().Get();
            sText += kText.toUTF8();
        }
    }
}

// Linux XP2 RVA 0x29d20e0
void GreatPeople::GetPassiveNameText(GreatPersonIndividualTypes eIndividual, String::Basic& sText) const {
    sText = "";
    if (eIndividual == static_cast<GreatPersonIndividualTypes>(-1)) return;

    auto* pkGame = Context::Globals::GetGame();
    const auto* pkIndividual = Definitions::GetGreatPersonIndividualDefinitions().At(static_cast<uint>(eIndividual));
    if (!pkGame || !pkIndividual) return;

    if (pkIndividual->GetBirthNameTextOverride()) {
        sText = Localization::Lookup(pkIndividual->GetBirthNameTextOverride()).toUTF8();
        return;
    }
    auto* pkEffects = pkGame->GetGameEffects();
    if (!pkEffects) return;

    auto& kDatabase = pkEffects->GetDatabaseUtility();
    const char* pszQuery = GameEffects::DatabaseUtility::GetGreatPersonIndividualBirthModifiersSql();
    const auto kModifiers = kDatabase.GetModifierDefinitions(pszQuery, pkIndividual->GetGreatPersonIndividualType());
    if (!kModifiers.empty()) sText = Localization::Lookup("LOC_GREATPERSON_PASSIVE_NAME_DEFAULT").toUTF8();
}

} // namespace GameCore::Game
