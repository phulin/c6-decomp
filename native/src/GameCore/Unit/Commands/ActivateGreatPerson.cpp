#include "GameCore/Unit/GreatPersonAccess.inl"
#include "GameCore/Unit/IInstance.inl"
#include "GameCore/Unit/GreatPerson.inl"
#include "GameCore/Unit/Commands/ActivateGreatPerson.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Culture.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/LayeredPlotCoord.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Requirements/Results.hpp"
#include "GameCore/Unit/GreatPerson.hpp"
#include "GameCore/Unit/IInstance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "GameCore/Message/Signal.inl"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "FixedPointT.inl"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d7c160
void ActivateGreatPerson::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d7c1e0
ActivateGreatPerson* ActivateGreatPerson::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_ActivateGreatPerson.cpp",
        38, 51, 0) ActivateGreatPerson();
}

// Linux XP2 RVA 0x2d7c220
ActivateGreatPerson::ActivateGreatPerson() {
    m_uiCommandTypeHash = Types::ACTIVATE_GREAT_PERSON;
}

// Linux XP2 RVA 0x2d7c240
bool ActivateGreatPerson::CanStart(const GameCore::Unit::Instance* pkUnit,
                                   const Command&,
                                   bool bIsExclusionTest,
                                   ResultsType* pkResults) {
    if (!pkUnit) return false;
    if (!pkUnit->GetFormation()) return false;
    if (!pkUnit->GetPlot()) return false;
    if (!pkUnit->IsGreatPerson()) return false;
    if (!pkUnit->CanMove()) return false;
    if (!pkUnit->GetDefinition()) return false;
    if (pkUnit->GetDefinition()->IsFoundReligion()) return false;

    const auto& kMap = GameCore::Context::Globals::GetMap()->GetUnits();
    const auto& kPlotUnits = kMap.GetUnits(pkUnit->GetLayeredLocation());
    const auto iFriendlyUnits = GameCore::Unit::Placement::GetFriendlyUnitsOfTypeCount(
        pkUnit->GetFormation(), kPlotUnits, false);
    const auto iPlotUnitLimit = GameCore::Context::Globals::GetParameters()->PLOT_UNIT_LIMIT();
    if (iFriendlyUnits > iPlotUnitLimit) return false;

    if (pkResults) {
        GameCore::Game::Instance* pkGame = GameCore::Context::Globals::GetGame();
        if (pkGame) {
            String::Basic s;
            GameCore::Game::GreatPeople::Get().GetActionNameText(
                pkUnit->GetGreatPerson().GetIndividual(), s, false);
            pkResults->SetVariant(0x1f6eef50u, s.c_str());

            GameCore::Game::GreatPeople::Get().GetActionEffectText(
                pkUnit->GetGreatPerson().GetIndividual(), s, false);
            GameCore::Reporting::AddString(
                *pkResults, 0xa3540d8du, Localization::String(s.c_str()));
        }
        if (pkUnit->GetBuildCharges() > 0) {
            const auto szString = Localization::Lookup(
                "LOC_HUD_UNIT_ACTION_GREAT_PERSON_WILL_INVALIDATE_BUILDS");
            GameCore::Reporting::AddString(*pkResults, 0xa3540d8du, szString);
        }
    }

    GameCore::Requirements::Results kResults;
    const auto* pkGreatPerson = &pkUnit->GetGreatPerson();
    const auto* pkPlot = pkUnit->GetPlot();
    bool bCanStart = true;
    if (pkGreatPerson->CanActivate(pkPlot->GetLocation(), kResults)) return bCanStart;
    bCanStart = !kResults.FullFailure && bIsExclusionTest;
    if (bCanStart) return bCanStart;
    if (!pkResults) return false;

    if (kResults.NeedsOwnTile) {
        const auto szString = Localization::Lookup(
            "LOC_UNITCOMMAND_ACTIVATE_GREAT_PERSON_REQUIRES_OWN_TILE");
        GameCore::Reporting::AddString(*pkResults, 0x87150719u, szString);
    }
    if (kResults.NeedsUnownedTile) {
        const auto szString = Localization::Lookup(
            "LOC_UNITCOMMAND_ACTIVATE_GREAT_PERSON_REQUIRES_UNOWNED_TILE");
        GameCore::Reporting::AddString(*pkResults, 0x87150719u, szString);
    }
    if (kResults.NeedsEnemyTerritory) {
        const auto szString = Localization::Lookup(
            "LOC_UNITCOMMAND_ACTIVATE_GREAT_PERSON_REQUIRES_ENEMY_TERRITORY");
        GameCore::Reporting::AddString(*pkResults, 0x87150719u, szString);
    }
    if (kResults.NeedsNonHostileTerritory) {
        const auto szString = Localization::Lookup(
            "LOC_UNITCOMMAND_ACTIVATE_GREAT_PERSON_REQUIRES_NONHOSTILE_TERRITORY");
        GameCore::Reporting::AddString(*pkResults, 0x87150719u, szString);
    }
    if (kResults.NeedsCityStateTerritory) {
        const auto szString = Localization::Lookup(
            "LOC_UNITCOMMAND_ACTIVATE_GREAT_PERSON_REQUIRES_CITY_STATE_TERRITORY");
        GameCore::Reporting::AddString(*pkResults, 0x87150719u, szString);
    }
    if (kResults.NeedsSuzerainTerritory) {
        const auto szString = Localization::Lookup(
            "LOC_UNITCOMMAND_ACTIVATE_GREAT_PERSON_REQUIRES_SUZERAIN_TERRITORY");
        GameCore::Reporting::AddString(*pkResults, 0x87150719u, szString);
    }
    if (kResults.NeedsAdjacentBarbarian) {
        const auto szString = Localization::Lookup(
            "LOC_UNITCOMMAND_ACTIVATE_GREAT_PERSON_REQUIRES_ADJACENT_BARBARIAN_UNIT");
        GameCore::Reporting::AddString(*pkResults, 0x87150719u, szString);
    }
    if (kResults.NeedsAdjacentMountain) {
        const auto szString = Localization::Lookup(
            "LOC_UNITCOMMAND_ACTIVATE_GREAT_PERSON_REQUIRES_ADJACENT_MOUNTAIN");
        GameCore::Reporting::AddString(*pkResults, 0x87150719u, szString);
    }
    if (kResults.NeedsAdjacentOwnedTile) {
        const auto szString = Localization::Lookup(
            "LOC_UNITCOMMAND_ACTIVATE_GREAT_PERSON_REQUIRES_ADJACENT_TO_OWNED_TILE");
        GameCore::Reporting::AddString(*pkResults, 0x87150719u, szString);
    }
    if (kResults.NeedsCityGreatWorkObjectType != static_cast<GameCore::GreatWorkObjectTypes>(-1)) {
        auto szString = Localization::Lookup(
            "LOC_UNITCOMMAND_ACTIVATE_GREAT_PERSON_REQUIRES_CITY_GREAT_WORK_OBJECT_TYPE");
        const auto* greatWorkObjectTypeDef =
            GameCore::Definitions::GetGreatWorkObjectTypeDefinitions().Find(
                static_cast<uint32_t>(kResults.NeedsCityGreatWorkObjectType));
        if (greatWorkObjectTypeDef) {
            szString << greatWorkObjectTypeDef->GetName();
            szString << greatWorkObjectTypeDef->GetIconString();
        } else {
            szString << "INVALID_GREATWORKOBJECT_TYPE";
        }
        GameCore::Reporting::AddString(*pkResults, 0x87150719u, szString);
    }
    if (kResults.NeededDistrict != static_cast<GameCore::DistrictTypes>(-1)) {
        const auto* pkDistrictInfo = GameCore::Definitions::GetDistrictDefinitions().At(
            static_cast<uint32_t>(kResults.NeededDistrict));
        if (pkDistrictInfo) {
            auto szString = Localization::Lookup(
                "LOC_UNITCOMMAND_ACTIVATE_GREAT_PERSON_INVALID_DISTRICT");
            szString << pkDistrictInfo->GetName();
            GameCore::Reporting::AddString(*pkResults, 0x87150719u, szString);
        }
    }
    if (kResults.NeedsIncompleteSpaceRaceProject) {
        const auto szString = Localization::Lookup(
            "LOC_UNITCOMMAND_ACTIVATE_GREAT_PERSON_REQUIRES_INCOMPLETE_SPACE_RACE_PROJECT");
        GameCore::Reporting::AddString(*pkResults, 0x87150719u, szString);
    }
    if (kResults.NeedsIncompleteWonder) {
        const auto szString = Localization::Lookup(
            "LOC_UNITCOMMAND_ACTIVATE_GREAT_PERSON_REQUIRES_INCOMPLETE_WONDER");
        GameCore::Reporting::AddString(*pkResults, 0x87150719u, szString);
    }
    if (kResults.NeedsMilitaryUnit || kResults.NeededDomainType != static_cast<GameCore::DomainTypes>(-1)) {
        auto szString = Localization::Lookup(
            "LOC_UNITCOMMAND_ACTIVATE_GREAT_PERSON_REQUIRES_MILITARY_UNIT");
        if (kResults.NeededDomainType != static_cast<GameCore::DomainTypes>(-1)) {
            {
                const auto replacement = Localization::Lookup(
                    "LOC_UNITCOMMAND_ACTIVATE_GREAT_PERSON_REQUIRES_DOMAIN_TYPE");
                szString = replacement;
            }
            if (kResults.NeededDomainType != static_cast<GameCore::DomainTypes>(0)) {
                if (kResults.NeededDomainType == static_cast<GameCore::DomainTypes>(2)) {
                    const auto replacement = Localization::Lookup(
                        "LOC_UNITCOMMAND_ACTIVATE_GREAT_PERSON_REQUIRES_DOMAIN_TYPE_LAND");
                    szString = replacement;
                }
            } else {
                const auto replacement = Localization::Lookup(
                    "LOC_UNITCOMMAND_ACTIVATE_GREAT_PERSON_REQUIRES_DOMAIN_TYPE_SEA");
                szString = replacement;
            }
        }
        GameCore::Reporting::AddString(*pkResults, 0x87150719u, szString);
    }
    if (kResults.NeedsUnitCanGainExperience) {
        const auto szString = Localization::Lookup(
            "LOC_UNITCOMMAND_ACTIVATE_GREAT_PERSON_REQUIRES_EXPERIENCE_UNIT");
        GameCore::Reporting::AddString(*pkResults, 0x87150719u, szString);
    }
    if (kResults.NeedsMilitaryUnitWithinXTiles >= 0) {
        auto szString = Localization::Lookup(
            "LOC_GREATPERSON_ACTION_USAGE_ON_MILITARY_LAND_UNIT_WITHIN_RANGE");
        szString << kResults.NeedsMilitaryUnitWithinXTiles;
        GameCore::Reporting::AddString(*pkResults, 0x87150719u, szString);
    }
    if (kResults.NeedsNearbyValidUnit) {
        const auto szString = Localization::Lookup(
            "LOC_UNITCOMMAND_ACTIVATE_GREAT_PERSON_REQUIRES_NEARBY_VALID_UNIT");
        GameCore::Reporting::AddString(*pkResults, 0x87150719u, szString);
    }
    if (kResults.NeedsNoMilitaryUnit) {
        const auto szString = Localization::Lookup(
            "LOC_UNITCOMMAND_ACTIVATE_GREAT_PERSON_REQUIRES_NO_MILITARY_UNIT");
        GameCore::Reporting::AddString(*pkResults, 0x87150719u, szString);
    }
    if (kResults.NeedsOnOrAdjacentFeatureType != static_cast<GameCore::FeatureTypes>(-1)) {
        auto szString = Localization::Lookup(
            "LOC_UNITCOMMAND_ACTIVATE_GREAT_PERSON_REQUIRES_ON_OR_ADJACENT_FEATURE_TYPE");
        const auto* featureDef = GameCore::Definitions::GetFeatureDefinitions().Find(
            static_cast<uint32_t>(kResults.NeedsOnOrAdjacentFeatureType));
        if (featureDef) {
            szString << featureDef->GetName();
        } else {
            szString << "INVALD_FEATURE_TYPE";
        }
        GameCore::Reporting::AddString(*pkResults, 0x87150719u, szString);
    }
    if (kResults.NeedsOnOrAdjacentNaturalWonder) {
        const auto szString = Localization::Lookup(
            "LOC_UNITCOMMAND_ACTIVATE_GREAT_PERSON_REQUIRES_ON_OR_ADJACENT_NATURAL_WONDER");
        GameCore::Reporting::AddString(*pkResults, 0x87150719u, szString);
    }
    switch (static_cast<int>(kResults.NeededMilitaryFormationType)) {
    case -1:
        break;
    case 0: {
        const auto szString = Localization::Lookup(
            "LOC_UNITCOMMAND_ACTIVATE_GREAT_PERSON_REQUIRES_STANDARD_MILITARY_FORMATION");
        GameCore::Reporting::AddString(*pkResults, 0x87150719u, szString);
        break;
    }
    case 1: {
        const auto szString = Localization::Lookup(
            "LOC_UNITCOMMAND_ACTIVATE_GREAT_PERSON_REQUIRES_CORPS_MILITARY_FORMATION");
        GameCore::Reporting::AddString(*pkResults, 0x87150719u, szString);
        break;
    }
    case 2: {
        const auto szString = Localization::Lookup(
            "LOC_UNITCOMMAND_ACTIVATE_GREAT_PERSON_REQUIRES_ARMY_MILITARY_FORMATION");
        GameCore::Reporting::AddString(*pkResults, 0x87150719u, szString);
        break;
    }
    default:
        {
            const auto szString = Localization::Lookup(
                "LOC_UNITCOMMAND_ACTIVATE_GREAT_PERSON_REQUIRES_UNIT_WITH_MILITARY_FORMATION");
            GameCore::Reporting::AddString(*pkResults, 0x87150719u, szString);
        }
        break;
    }
    if (kResults.NeedsVisibleLuxury) {
        const auto szString = Localization::Lookup(
            "LOC_UNITCOMMAND_ACTIVATE_GREAT_PERSON_REQUIRES_VISIBLE_LUXURY");
        GameCore::Reporting::AddString(*pkResults, 0x87150719u, szString);
    }
    if (kResults.NeededGold > GameCore::FixedPoint(0)) {
        auto szString = Localization::Lookup(
            "LOC_UNITCOMMAND_ACTIVATE_GREAT_PERSON_INSUFFICIENT_GOLD");
        szString << kResults.NeededGold.Ceil();
        GameCore::Reporting::AddString(*pkResults, 0x87150719u, szString);
    }
    if (kResults.NeedsGreatWorkBuilding) {
        const auto szString = Localization::Lookup(
            "LOC_UNITCOMMAND_ACTIVATE_GREAT_PERSON_NO_GREATWORK_SLOT");
        GameCore::Reporting::AddString(*pkResults, 0x87150719u, szString);
    }
    if (kResults.NeedsPlayerRelicSlot) {
        const auto szString = Localization::Lookup(
            "LOC_UNITCOMMAND_ACTIVATE_GREAT_PERSON_REQUIRES_OPEN_PLAYER_RELIC_SLOT");
        GameCore::Reporting::AddString(*pkResults, 0x87150719u, szString);
    }
    if (kResults.NeededMissingBuilding != static_cast<GameCore::BuildingTypes>(-1)) {
        auto szString = Localization::Lookup(
            "LOC_UNITCOMMAND_ACTIVATE_GREAT_PERSON_REQUIRES_ON_MISSING_BUILDING");
        const auto* buildingDef = GameCore::Definitions::GetBuildingDefinitions().At(
            static_cast<uint32_t>(kResults.NeededMissingBuilding));
        if (buildingDef) {
            szString << buildingDef->GetName();
        } else {
            szString << "INVALD_BUILDING_TYPE";
        }
        GameCore::Reporting::AddString(*pkResults, 0x87150719u, szString);
    }
    return false;
}

// Linux XP2 RVA 0x2d7cce0
void ActivateGreatPerson::Start(GameCore::Unit::Instance* pkUnit, const Command& kCommand) {
    GameCore::Game::Culture& kCulture = GameCore::Game::Culture::Edit();
    GameCore::Player::Instance& kPlayer =
        GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());

    GameCore::Reporting::Event::Type greatPersonActivatedEvent(0x0379681du);
    {
        const auto unitComponentID = pkUnit->GetComponentID();
        const auto greatPersonClass = pkUnit->GetGreatPerson().GetClass();
        const auto greatPersonIndividual = pkUnit->GetGreatPerson().GetIndividual();
        GameCore::Reporting::Event::Send(greatPersonActivatedEvent, unitComponentID,
                                         static_cast<int>(greatPersonClass),
                                         static_cast<int>(greatPersonIndividual));
    }

    GameCore::Interfaces::ILogFile1* pLog =
        GameCore::Context::Globals::GetLogging()->GetLogFile(0xcfaa18f0u);
    if (pLog) {
        pLog->Message("%d, Great Person Activated, %s, %s, %s, %d",
                      GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(),
                      pkUnit->GetGreatPerson().GetIndividualDefinition()
                          ->GetGreatPersonIndividualType(),
                      pkUnit->GetGreatPerson().GetClassDefinition()
                          ->GetGreatPersonClassType(),
                      "Era TBD", kPlayer.GetID());
    }

    bool bUnitExpended;
    if (pkUnit->GetGreatPerson().GetActionCharges() > 0) {
        const auto* pkIndividualInfo =
            pkUnit->GetGreatPerson().GetIndividualDefinition();
        if (pkIndividualInfo) {
            if (pkIndividualInfo->GetActionRequiresGoldCost().IsValid()) {
                const GameCore::FixedPoint activationGoldNeeded(
                    pkIndividualInfo->GetActionRequiresGoldCost().Get());
                auto& treasury = kPlayer.EditTreasury();
                treasury.ChangeGoldBalance(-activationGoldNeeded);
            }
        }
        pkUnit->EditGreatPerson().ChangeActionCharges(-1);
        bUnitExpended = pkUnit->GetGreatPerson().GetActionCharges() <= 0;
    } else {
        const auto greatPersonIndividual = pkUnit->GetGreatPerson().GetIndividual();
        kCulture.AddGreatWorkToTile(pkUnit, greatPersonIndividual, pkUnit->GetLocation());
        bUnitExpended = !kCulture.CanAddGreatWork(
            pkUnit->GetGreatPerson().GetIndividual());
    }

    GameCore::Game::Instance* pGame = GameCore::Context::Globals::GetGame();
    if (pGame) {
        auto& greatPersonActivatedEvent = pGame->GetSignals().OnGreatPersonActivated;
        greatPersonActivatedEvent.Dispatch(
            pkUnit, pkUnit->GetGreatPerson().GetIndividual());
    }
    if (GameCore::Context::Globals::ObserverCanSeePlayer(pkUnit->GetOwner())) {
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0xb6b48d9cu), pkUnit->GetX(), pkUnit->GetY());
    }
    if (GameCore::Context::Globals::GetLocalPlayerVisibility().IsVisible(
            pkUnit->GetLocation())) {
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0x981a9186u, 0x124a351fu),
            pkUnit->GetComponentID());
    }
    if (bUnitExpended) {
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0xc1300ee7u), pkUnit->GetComponentID(), 0);
        kPlayer.EditUnits().DelayedDestroy(pkUnit);
    } else {
        pkUnit->FinishMoves();
    }
    GameCore::Unit::Commands::BaseHandler::Start(pkUnit, kCommand);
}

// Linux XP2 RVA 0x2d7d070
Request ActivateGreatPerson::MakeRequest() {
    Request request;
    request.eCommand = Manager::Get().GetHandlerIDFromHash(Types::ACTIVATE_GREAT_PERSON);
    return request;
}

} // namespace GameCore::Unit::Commands
