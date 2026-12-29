#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_ActivateGreatPerson.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Requirement_Results.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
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
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d7c160
void ActivateGreatPerson::Register() {
    Manager{}.Edit().Register(Create());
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
    if (pkUnit->GetGreatPerson().GetActionCharges() <= 0) {
        const auto greatPersonIndividual = pkUnit->GetGreatPerson().GetIndividual();
        kCulture.AddGreatWorkToTile(pkUnit, greatPersonIndividual, pkUnit->GetLocation());
        bUnitExpended = !kCulture.CanAddGreatWork(
            pkUnit->GetGreatPerson().GetIndividual());
    } else {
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
    }

    GameCore::Game::Instance* pGame = GameCore::Context::Globals::GetGame();
    if (pGame) {
        auto& greatPersonActivatedEvent = pGame->GetSignals().OnGreatPersonActivated;
        greatPersonActivatedEvent.Dispatch(
            pkUnit, pkUnit->GetGreatPerson().GetIndividual());
    }
    if (GameCore::Context::Globals::ObserverCanSeePlayer(pkUnit->GetOwner())) {
        GameCore::Reporting::Event::Send(
            0xb6b48d9cu, pkUnit->GetX(), pkUnit->GetY());
    }
    if (GameCore::Context::Globals::GetLocalPlayerVisibility().IsVisible(
            pkUnit->GetLocation())) {
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0x981a9186u, 0x124a351fu),
            pkUnit->GetComponentID());
    }
    if (bUnitExpended) {
        GameCore::Reporting::Event::Send(
            0xc1300ee7u, pkUnit->GetComponentID(), 0);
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

// Linux XP2 RVA 0x2d7c1e0
ActivateGreatPerson* ActivateGreatPerson::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_COMMANDS("Unit_Commands_ActivateGreatPerson.cpp"),
        38, 51, 0) ActivateGreatPerson();
}

// Linux XP2 RVA 0x2d7c220
ActivateGreatPerson::ActivateGreatPerson() {
    m_uiCommandTypeHash = Types::ACTIVATE_GREAT_PERSON;
}

} // namespace GameCore::Unit::Commands

#include <utility>

// Linux XP2 RVA 0x2d7d0f0
template Localization::String& operator<<(Localization::String&, const char (&)[20]);
// Linux XP2 RVA 0x2d7d110
template Localization::String& operator<<(Localization::String&, const char (&)[21]);
// Linux XP2 RVA 0x2d7d0d0
template Localization::String& operator<<(Localization::String&, const char (&)[29]);
