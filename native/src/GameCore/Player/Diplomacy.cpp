#include "GameCore/Player/IncursionData.inl"
#include "GameCore/Player/DiplomaticModifierTracker.hpp"
#include "AutoVariable/Functions.hpp"
#include "FAutoArchiveClassContainer.inl"
#include "FAutoVariableConstructor.inl"
#include "Types/VectorLifetime.inl"
#include "FixedPointT.inl"
#include "FAutoVariableAccess.inl"
#include "FAutoVariableDestructor.inl"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/DiplomaticModifierTracker.hpp"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Message/Signal.inl"
#include "Types/Vector.inl"
#include "GameCore/Player/DiplomacyPlayerAccess.inl"
#include "GameCore/Game/Gossip/TurnVisibility.inl"
#include "RecycledIDContainer.inl"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/Unit/FormationAccess.inl"

namespace GameCore::Player {

// Linux XP2 RVA 0x2aa7200
static bool WarTypeNeedsDenouncement(WarTypes type) {
    switch (type) {
    case WarTypes::DEFENSIVE_PACT:
    case WarTypes::NO_WAR:
    case WarTypes::EMERGENCY_WAR:
    case WarTypes::JOINT_WAR:
    case WarTypes::SURPRISE_WAR:
    case WarTypes::SUZERAIN_WAR:
        return false;
    default:
        return true;
    }
}

} // namespace GameCore::Player

#include "GameCore/Player/BannedDiploActionsSpecificCivilizations.hpp"
#include "GameCore/Player/DiploActionPrereqOverride.hpp"
#include "GameCore/Player/DiplomaticCombatModifier.hpp"
#include "GameCore/Player/DiplomaticMovementModifier.hpp"
#include "GameCore/Player/DiploVisibilityAddition.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/AI/DiplomaticActions.hpp"
#include "GameCore/Diplomacy/Deal/Item/ActionTypes.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Population.inl"
#include "GameCore/City/Religion.hpp"
#include "GameCore/Combat/Manager.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Context/Parameters.inl"
#include "GameCore/Context/Logging.inl"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Discussion.hpp"
#include "GameCore/Definition/DiplomaticActionReference.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySource.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySource_XP1.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Diplomacy/Deal/Item/Instance.hpp"
#include "GameCore/Diplomacy/AI/AiStateInformation.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Trade/Manager.hpp"
#include "GameCore/Diplomacy/Statement/DeclareFriend.hpp"
#include "GameCore/Diplomacy/Statement/DeclareWar.hpp"
#include "GameCore/Diplomacy/Statement/Defeat.hpp"
#include "GameCore/Diplomacy/Statement/Delegation.hpp"
#include "GameCore/Diplomacy/Statement/Denounce.hpp"
#include "GameCore/Diplomacy/Statement/Embassy.hpp"
#include "GameCore/Diplomacy/Statement/FirstMeeting.hpp"
#include "GameCore/Diplomacy/Statement/Greeting.hpp"
#include "GameCore/Diplomacy/Statement/Instance.hpp"
#include "GameCore/Diplomacy/Statement/MakeAlliance.hpp"
#include "GameCore/Diplomacy/Statement/MakeDeal.inl"
#include "GameCore/Diplomacy/Statement/MakePeace.hpp"
#include "GameCore/Diplomacy/Statement/OpenBorders.hpp"
#include "GameCore/Diplomacy/Statement/ProposeAction.hpp"
#include "GameCore/Diplomacy/Statement/RenewAlliance.hpp"
#include "GameCore/Diplomacy/Statement/Response.hpp"
#include "GameCore/Diplomacy/Statement/Warning.hpp"
#include "GameCore/Messages/DiplomacyDeal.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/CityWarWeariness.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Player/Functions.hpp"
#include "GameCore/Player/IncursionData.inl"
#include "GameCore/Player/IncursionMadeList.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Governor/Instance.hpp"
#include "GameCore/Player/MessageData.hpp"
#include "GameCore/Player/NotificationID.hpp"
#include "GameCore/Player/PlayerDiploInitParameters.hpp"
#include "GameCore/Player/PromiseData.hpp"
#include "GameCore/PromiseTypes.hpp"
#include "GameCore/Player/PromiseTypeMadeList.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Eras.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Emergency/Instance.inl"
#include "GameCore/BoostSource.hpp"
#include "GameCore/Boost/Manager.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Reporting/Notification/PlayerNotifications.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Reporting/Notification/DiplomacySession.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Rules/Players/Functions.hpp"
#include "GameCore/Rules/Players/Instance.hpp"
#include "GameCore/Unit/Operations/SkipTurn.hpp"
#include "Localization/Functions.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Manager.inl"
#include "GameCore/City/Manager.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/DiplomaticAction_XP1.hpp"
#include "GameCore/Definition/DiplomaticAction_XP2.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/Alliance.hpp"
#include "GameCore/Definition/CommemorationType.hpp"
#include "GameCore/Definition/DiplomaticState.hpp"
#include "GameCore/Definition/DiplomaticStateAction.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Government.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Utilities/Functions.hpp"

#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "GameCore/Reporting/Value.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Map/ComponentIDFixedVector.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "GameCore/UnitActivityTypes.hpp"
#include "GameCore/Map/Region/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Gossip/Manager.hpp"
#include "GameCore/Game/ReligionData.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/GrievanceLogItem.hpp"
#include "GameCore/Game/Signals.inl"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Rules/Espionage/Functions.hpp"
#include "GameCore/Rules/Espionage/Instance.hpp"
#include "GameCore/Player/Congress.hpp"
#include "GameCore/Player/Treasury.hpp"
#include <EASTL/algorithm.h>
#include <EASTL/sort.h>
#include <algorithm>
#include <cstring>
#include <functional>

// The population read at 0x2aa3292 has no cleanup in ApplyWarWeariness.
// Instantiate the underlying accessor before Clang emits GetPopulation.
template const int& FAutoVariable<int, GameCore::City::Instance>::get() const;

// Player_Diplomacy.cpp emits vector::begin at 0x2ad8de0. Its definition lets
// ProcessPromises call vector_map::begin without an unwind edge.
template eastl::pair<GameCore::PromiseTypes, GameCore::Player::PromiseData>*
eastl::vector<eastl::pair<GameCore::PromiseTypes, GameCore::Player::PromiseData>>::begin();

namespace GameCore::AI {
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_PROTECTORATE_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_FORMAL_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_GOLDEN_AGE_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_LIBERATION_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_HOLY_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_TERRITORIAL_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_RECONQUEST_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_IDEOLOGICAL_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_COLONIAL_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_WAR_MINOR_CIV;
} // namespace GameCore::AI

namespace GameCore::Player {

// Linux XP2 RVA 0x2a9eae0
Diplomacy::Diplomacy()
    : m_syncArchive(*this, "PlayerDiplomacy", AutoVariable::GetSyncManager()),
      m_pPlayer(),
      m_diplomaticVisibility("m_diplomaticVisibility", m_syncArchive),
      m_visibilitySource("m_visibilitySource", m_syncArchive),
      m_GossipReportMap("m_GossipReportMap", m_syncArchive),
      m_aDynamicBonuses("m_aDynamicBonuses", m_syncArchive),
      m_bHadFriendlyMeeting("m_bHadFriendlyMeeting", m_syncArchive),
      m_bHasDelegation("m_bHasDelegation", m_syncArchive),
      m_bHasEmbassy("m_bHasEmbassy", m_syncArchive),
      m_bCanEnforceBorders("m_bCanEnforceBorders", m_syncArchive),
      m_iOpenBordersFromCount("m_iOpenBordersFromCount", m_syncArchive),
      m_iOpenBordersEndedTurn("m_iOpenBordersEndedTurn", m_syncArchive),
      m_iDenounced("m_iDenounced", m_syncArchive),
      m_iCitiesRazed("m_iCitiesRazed", m_syncArchive),
      m_iCitiesLiberated("m_iCitiesLiberated", m_syncArchive),
      m_iTilesCultureBombed("m_iTilesCultureBombed", m_syncArchive),
      m_iNukesUsedAgainstYou("m_iNukesUsedAgainstYou", m_syncArchive),
      m_bConvertedCity("m_bConvertedCity", m_syncArchive),
      m_bOccupiesOriginalCity("m_bOccupiesOriginalCity", m_syncArchive),
      m_iOfferedDeal("m_iOfferedDeal", m_syncArchive),
      m_iWarWeariness("m_iWarWeariness", m_syncArchive),
      m_iWarmongerModifier("m_iWarmongerModifier", m_syncArchive),
      m_iEraPlayerMet("m_iEraPlayerMet", m_syncArchive),
      m_aYieldPerDelegation("m_aYieldPerDelegation", m_syncArchive),
      m_aYieldPerEmbassy("m_aYieldPerEmbassy", m_syncArchive),
      m_iEnemyWarWearinessMultiplier("m_iEnemyWarWearinessMultiplier", m_syncArchive),
      m_iDomesticWarWearinessMultiplier("m_iDomesticWarWearinessMultiplier", m_syncArchive),
      m_iOverallWarWearinessMultiplier("m_iOverallWarWearinessMultiplier", m_syncArchive),
      m_iJointWarExperienceRange("m_iJointWarExperienceRange", m_syncArchive),
      m_iJointWarPlunderMultiplier("m_iJointWarPlunderMultiplier", m_syncArchive),
      m_iAlliedWarWarmongerDiscount("m_iAlliedWarWarmongerDiscount", m_syncArchive),
      m_iMaxWarmongerPercent("m_iMaxWarmongerPercent", m_syncArchive),
      m_iAlliancePointsForModifier("m_iAlliancePointsForModifier", m_syncArchive),
      m_iAlliancePointsForTradeModifier("m_iAlliancePointsForTradeModifier", m_syncArchive),
      m_iAlliancePointsForCommonEnemyModifier("m_iAlliancePointsForCommonEnemyModifier", m_syncArchive),
      m_xWarmongerScalingMultiplier("m_xWarmongerScalingMultiplier", m_syncArchive),
      m_bNoOccupationPenalties("m_bNoOccupationPenalties", m_syncArchive),
      m_bAllAlliancesProvideSharedVis("m_bAllAlliancesProvideSharedVis", m_syncArchive),
      m_iGrievanceGenerationModifier("m_iGrievanceGenerationModifier", m_syncArchive),
      m_iGrievanceDecayModifier("m_iGrievanceDecayModifier", m_syncArchive),
      m_bGrievanceDecayDisabled("m_bGrievanceDecayDisabled", m_syncArchive),
      m_blackboard("m_blackboard", m_syncArchive),
      m_aWarWearinessAllocations("m_aWarWearinessAllocations", m_syncArchive),
      m_aCasusBelliAvailable("m_aCasusBelliAvailable", m_syncArchive),
      m_aDiplomaticYieldModifiers("m_aDiplomaticYieldModifiers", m_syncArchive),
      m_aDiplomaticMovementModifiers("m_aDiplomaticMovementModifiers", m_syncArchive),
      m_aDiplomaticCombatModifiers("m_aDiplomaticCombatModifiers", m_syncArchive),
      m_aDiploActionOverrides("m_aDiploActionOverrides", m_syncArchive),
      m_aBannedDiploActionsSpecificCivilizations("m_aBannedDiploActionsSpecificCivilizations", m_syncArchive),
      m_iTurnLastWarInitiated("m_iTurnLastWarInitiated", m_syncArchive),
      m_iTurnLastWarReceived("m_iTurnLastWarReceived", m_syncArchive),
      m_iTurnLastCityLiberated("m_iTurnLastCityLiberated", m_syncArchive),
      m_iTurnLastSurpriseWarInitiated("m_iTurnLastSurpriseWarInitiated", m_syncArchive),
      m_iTurnLastLiberationWarInitiated("m_iTurnLastLiberationWarInitiated", m_syncArchive),
      m_iTurnLastProtectorateWarInitiated("m_iTurnLastProtectorateWarInitiated", m_syncArchive),
      m_iTurnLastTerritorialWarInitiated("m_iTurnLastTerritorialWarInitiated", m_syncArchive),
      m_iTurnLastCityCaptured("m_iTurnLastCityCaptured", m_syncArchive),
      m_iNumWarsDeclared("m_iNumWarsDeclared", m_syncArchive),
      m_iNumSurpriseWarsDeclared("m_iNumSurpriseWarsDeclared", m_syncArchive),
      m_iAlliancePointsPerPlayer("m_iAlliancePointsPerPlayer", m_syncArchive),
      m_aiBannedDiploActions("m_aiBannedDiploActions", m_syncArchive),
      m_bAvailableCongressDiscussions("m_bAvailableCongressDiscussions", m_syncArchive),
      m_AllianceScienceMultiplier("m_AllianceScienceMultiplier", m_syncArchive),
      m_AllianceTourismMultiplier("m_AllianceTourismMultiplier", m_syncArchive),
      m_AllianceCultureMultiplier("m_AllianceCultureMultiplier", m_syncArchive),
      m_AllianceFaithPerCitizen("m_AllianceFaithPerCitizen", m_syncArchive),
      m_AllianceReligiousPressureMultiplier("m_AllianceReligiousPressureMultiplier", m_syncArchive),
      m_AllianceEnvoysMultiplier("m_AllianceEnvoysMultiplier", m_syncArchive),
      m_AllianceResearchTurns("m_AllianceResearchTurns", m_syncArchive),
      m_iFavorPerDelegation("m_iFavorPerDelegation", m_syncArchive),
      m_iFavorPerEmbassy("m_iFavorPerEmbassy", m_syncArchive),
      m_heldMessages("m_heldMessages", m_syncArchive),
      m_PromisesMadeMap("m_PromisesMadeMap", m_syncArchive),
      m_LastPromisesMadeMap("m_LastPromisesMadeMap", m_syncArchive),
      m_IncursionsMadeMap("m_IncursionsMadeMap", m_syncArchive),
      m_abUnitsBlockedEntry("m_abUnitsBlockedEntry", m_syncArchive) {
    Context::Globals::GetLogging()->SetLogFileName(
        0xa0cff10cu, L"Player_WarWeariness.csv", 0,
        "Player,FromPlayer,Delta,New Total Weariness,Reason");
    Context::Globals::GetLogging()->SetTypeEnabled(0xa0cff10cu, true);
}

// Linux XP2 RVA 0x2aa0ef0
void Diplomacy::Initialize(GameCore::Player::Instance * pPlayer,
                           const GameCore::Player::PlayerDiploInitParameters & kParams) {
    m_pPlayer = pPlayer;
    if (pPlayer->IsParticipant()) {
        ComponentID id(GetPlayer().GetID(), 0, ComponentID::PLAYER_DIPLOMACY);
        m_syncArchive.SetID(id.GetBits());
    } else {
        m_syncArchive.SetID(0xffffffffu);
    }
    m_syncArchive.SetDebugFullPayloadDeltaUnion(true);
    if (!pPlayer->IsScratch()) {
        GameCore::Game::Signals & gameSignals = Context::Globals::GetGame()->GetSignals();
        m_playerMetHandle = gameSignals.OnPlayersMet.Subscribe(
            Message::Slot(this, &Diplomacy::OnPlayersMet));
        m_playerDestroyedHandle = gameSignals.OnPlayerDestroyed.Subscribe(
            Message::Slot(this, &Diplomacy::OnPlayerDestroyed));
        m_startTradeRouteHandle = gameSignals.OnTradeRouteStarted.Subscribe(
            Message::Slot(this, &Diplomacy::StartTradeRouteFrom));
        m_endTradeRoutedHandle = gameSignals.OnTradeRouteEnded.Subscribe(
            Message::Slot(this, &Diplomacy::EndTradeRouteFrom));
        m_techResearchedHandle = gameSignals.OnTechnologyResearched.Subscribe(
            Message::Slot(this, &Diplomacy::TechResearched));
        m_civicCulturevatedHandle = gameSignals.OnCivicCulturevated.Subscribe(
            Message::Slot(this, &Diplomacy::CivicCulturevated));
        m_playerTurnStartedHandle = gameSignals.OnPlayerTurnStarted.Subscribe(
            Message::Slot(this, &Diplomacy::OnPlayerTurnStart));
        m_cityBuiltHandle = gameSignals.OnCityBuilt.Subscribe(
            Message::Slot(this, &Diplomacy::OnCityBuilt));
        m_nukeUsedHandle = gameSignals.OnNuclearWeaponDetonated.Subscribe(
            Message::Slot(this, &Diplomacy::OnNukeUsed));
        m_cityOccupiedHandle = gameSignals.OnCityOccupied.Subscribe(
            Message::Slot(this, &Diplomacy::OnCityOccupied));
        m_lastCityOccupiedHandle = gameSignals.OnLastCityOccupied.Subscribe(
            Message::Slot(this, &Diplomacy::OnLastCityOccupied));
        m_cityLiberatedHandle = gameSignals.OnCityLiberated.Subscribe(
            Message::Slot(this, &Diplomacy::OnCityLiberated));
        m_cityCededHandle = gameSignals.OnCityCeded.Subscribe(
            Message::Slot(this, &Diplomacy::OnCityCeded));
        m_cityRazedHandle = gameSignals.OnCityRazed.Subscribe(
            Message::Slot(this, &Diplomacy::OnCityRazed));
        m_cityReturnedHandle = gameSignals.OnCityReturned.Subscribe(
            Message::Slot(this, &Diplomacy::OnCityReturned));
        m_playerConnectedHandle = gameSignals.OnPlayerConnected.Subscribe(
            Message::Slot(this, &Diplomacy::OnPlayerConnected));
        m_blackboard.edit().Initialize(pPlayer, kParams);
    }
    m_aDynamicBonuses.edit().clear();
    m_heldMessages.edit().clear();
    Reset(kParams);
    Reporting::Event::Send(Reporting::Event::Type(0x52e2805cu),
                           static_cast<int>(GetPlayer().GetID()), 1);
}

// Linux XP2 RVA 0x2a9db60
void Diplomacy::Reset(const PlayerDiploInitParameters& kParams) {
    m_diplomaticVisibility.edit().resize(64, DiplomaticVisibilityTypes(0));
    std::fill(m_diplomaticVisibility.edit().begin(), m_diplomaticVisibility.edit().end(),
              DiplomaticVisibilityTypes(0));
    m_visibilitySource.edit().resize(64, static_cast<DiplomaticVisibilitySources>(-1));
    m_iAlliancePointsPerPlayer.edit().resize(64, 0);
    const uint32_t DiploCount = Definitions::GetDiplomaticActionDefinitions().GetCount();
    m_aiBannedDiploActions.edit().clear();
    m_aiBannedDiploActions.edit().resize(DiploCount, 0);
    std::fill(m_visibilitySource.edit().begin(), m_visibilitySource.edit().end(),
              static_cast<DiplomaticVisibilitySources>(-1));
    m_GossipReportMap.edit().clear();
    m_aDynamicBonuses.edit().clear();
    m_PromisesMadeMap.edit().clear();
    m_LastPromisesMadeMap.edit().clear();
    m_IncursionsMadeMap.edit().clear();
    m_aDiplomaticYieldModifiers.edit().clear();
    m_aDiplomaticMovementModifiers.edit().clear();
    m_aDiplomaticCombatModifiers.edit().clear();
    m_aDiploActionOverrides.edit().clear();
    m_aBannedDiploActionsSpecificCivilizations.edit().clear();
    m_bCanEnforceBorders = false;

    for (uint i = 0; i < 64; ++i) {
        m_bHadFriendlyMeeting.edit()[i] = false;
        m_bHasDelegation.edit()[i] = false;
        m_bHasEmbassy.edit()[i] = false;
        m_iOpenBordersFromCount.edit()[i] = 0;
        m_iDenounced.edit()[i] = -1;
        m_iCitiesRazed.edit()[i] = 0;
        m_iCitiesLiberated.edit()[i] = 0;
        m_iTilesCultureBombed.edit()[i] = 0;
        m_iNukesUsedAgainstYou.edit()[i] = 0;
        m_bConvertedCity.edit()[i] = false;
        m_bOccupiesOriginalCity.edit()[i] = false;
        m_iEraPlayerMet.edit()[i] = -1;
        m_iAlliancePointsPerPlayer.edit()[i] = 0;
        m_aCasusBelliAvailable.edit()[i].m_bColonialWar = false;
        m_aCasusBelliAvailable.edit()[i].m_bHolyWar = false;
        m_aCasusBelliAvailable.edit()[i].m_bLiberationWar = false;
        m_aCasusBelliAvailable.edit()[i].m_bProtectorateWar = false;
        m_aCasusBelliAvailable.edit()[i].m_bReconquestWar = false;
        m_aCasusBelliAvailable.edit()[i].m_bTerritorialWar = false;
        m_aCasusBelliAvailable.edit()[i].m_bGoldenAgeWar = false;
        m_aCasusBelliAvailable.edit()[i].m_bRetributionWar = false;
        m_aCasusBelliAvailable.edit()[i].m_bIdeologicalWar = false;
        m_bAvailableCongressDiscussions.edit()[i].Reset(false);
    }

    m_iOpenBordersEndedTurn.edit().fill(-1);
    m_aYieldPerDelegation.edit().Reset(0);
    m_aYieldPerEmbassy.edit().Reset(0);
    std::fill(m_iOfferedDeal.edit().begin(), m_iOfferedDeal.edit().end(), 0);
    std::fill(m_iWarWeariness.edit().begin(), m_iWarWeariness.edit().end(), 0);
    std::fill(m_iWarmongerModifier.edit().begin(), m_iWarmongerModifier.edit().end(), 0);
    m_iEnemyWarWearinessMultiplier = 0;
    m_iDomesticWarWearinessMultiplier = 0;
    m_iOverallWarWearinessMultiplier = 0;
    m_iJointWarExperienceRange = 0;
    m_iJointWarPlunderMultiplier = 0;
    m_iAlliedWarWarmongerDiscount = 0;
    m_iMaxWarmongerPercent = INT32_MAX;
    m_iAlliancePointsForModifier = 0;
    m_iAlliancePointsForTradeModifier = 0;
    m_iAlliancePointsForCommonEnemyModifier = 0;
    m_xWarmongerScalingMultiplier = FixedPointT<8>(1);
    m_bNoOccupationPenalties = false;
    m_bAllAlliancesProvideSharedVis = false;
    m_iGrievanceGenerationModifier = 0;
    m_iGrievanceDecayModifier = 0;
    m_bGrievanceDecayDisabled = false;
    m_AllianceScienceMultiplier = 0;
    m_AllianceTourismMultiplier = 0;
    m_AllianceCultureMultiplier = 0;
    m_AllianceFaithPerCitizen = 0;
    m_AllianceReligiousPressureMultiplier = 0;
    m_AllianceEnvoysMultiplier = 0;
    m_AllianceResearchTurns = 0;
    m_iFavorPerDelegation = 0;
    m_iFavorPerEmbassy = 0;
    m_iTurnLastWarInitiated = 0;
    m_iTurnLastWarReceived = 0;
    m_iTurnLastCityLiberated = 0;
    m_iTurnLastSurpriseWarInitiated = 0;
    m_iTurnLastLiberationWarInitiated = 0;
    m_iTurnLastProtectorateWarInitiated = 0;
    m_iTurnLastTerritorialWarInitiated = 0;
    m_iTurnLastCityCaptured = 0;
    m_iNumWarsDeclared = 0;
    m_iNumSurpriseWarsDeclared = 0;

    m_blackboard.edit().Uninitialize();
    m_blackboard.edit().Initialize(m_pPlayer.edit(), kParams);
    m_aWarWearinessAllocations.edit().clear();
    m_heldMessages.edit().clear();
    const int iUnitCount = Definitions::GetUnitDefinitions().GetCount();
    m_abUnitsBlockedEntry.edit().clear();
    m_abUnitsBlockedEntry.edit().resize(iUnitCount, false);
}

// Linux XP2 RVA 0x2421780
void Diplomacy::SetNoOccupationPenalties(bool value) {
    m_bNoOccupationPenalties = value;
}

// Linux XP2 RVA 0x2429200
void Diplomacy::SetAllianceTourismMultiplier(int rate) { m_AllianceTourismMultiplier = rate; }

// Linux XP2 RVA 0x281a2f0
void Diplomacy::ChangeNumCitiesLiberated(GameCore::PlayerTypes other, int delta) {
    auto& count = m_iCitiesLiberated.edit()[static_cast<long>(other)];
    count = int(unsigned(count) + unsigned(delta));
}

// Linux XP2 RVA 0x281a3d0
void Diplomacy::ChangeNumCitiesRazed(GameCore::PlayerTypes other, int delta) {
    auto& count = m_iCitiesRazed.edit()[static_cast<long>(other)];
    count = int(unsigned(count) + unsigned(delta));
}

// Linux XP2 RVA 0x2aac210
void Diplomacy::SetOccupyingOriginalCity(GameCore::PlayerTypes other, bool value) {
    if (unsigned(other) < 64) m_bOccupiesOriginalCity.edit()[static_cast<long>(other)] = value;
}

// Linux XP2 RVA 0x2aaec30
GameCore::AI::DiplomaticStates Diplomacy::GetDiplomaticState(GameCore::PlayerTypes eOtherPlayer) const {
    return static_cast<AI::DiplomaticStates>(m_pPlayer->GetDiplomaticAI().GetDiplomaticStateIndex(eOtherPlayer));
}

// Linux XP2 RVA 0x2aa0a90
Diplomacy::~Diplomacy() = default;

// Linux XP2 RVA 0x206dec0
GameCore::DiplomaticVisibilityTypes Diplomacy::GetVisibilityOn(GameCore::PlayerTypes player) const {
    return m_diplomaticVisibility.get()[static_cast<size_t>(player)];
}

// Linux XP2 RVA 0x206df80
int Diplomacy::NukesUsedAgainstMe(GameCore::PlayerTypes ePlayer) const {
    return m_iNukesUsedAgainstYou.get()[static_cast<size_t>(ePlayer)];
}

// Linux XP2 RVA 0x2421510
void Diplomacy::ChangeAlliedWarWarmongerDiscount(int iDelta) {
    m_iAlliedWarWarmongerDiscount = m_iAlliedWarWarmongerDiscount.get() + iDelta;
}

// Linux XP2 RVA 0x24216e0
void Diplomacy::ChangeJointWarExperienceRange(int iDelta) {
    m_iJointWarExperienceRange = m_iJointWarExperienceRange.get() + iDelta;
}

// Linux XP2 RVA 0x2421710
void Diplomacy::ChangeJointWarPlunderMultiplier(int iDelta) {
    m_iJointWarPlunderMultiplier = m_iJointWarPlunderMultiplier.get() + iDelta;
}

// Linux XP2 RVA 0x2421750
void Diplomacy::SetMaxWarmongerPercent(int iValue) {
    m_iMaxWarmongerPercent = iValue;
}

// Linux XP2 RVA 0x2423240
void Diplomacy::ChangeEnemyWarWearinessMultiplier(int iDelta) {
    m_iEnemyWarWearinessMultiplier = m_iEnemyWarWearinessMultiplier.get() + iDelta;
}

// Linux XP2 RVA 0x2423260
void Diplomacy::ChangeDomesticWarWearinessMultiplier(int iDelta) {
    m_iDomesticWarWearinessMultiplier = m_iDomesticWarWearinessMultiplier.get() + iDelta;
}

// Linux XP2 RVA 0x2423280
void Diplomacy::ChangeOverallWarWearinessMultiplier(int iDelta) {
    m_iOverallWarWearinessMultiplier = m_iOverallWarWearinessMultiplier.get() + iDelta;
}

// Linux XP2 RVA 0x2423670
int Diplomacy::GetNumSurpriseWarsDeclared() const {
    return m_iNumSurpriseWarsDeclared.get();
}

// Linux XP2 RVA 0x2423680
int Diplomacy::GetTurnLastSurpriseWarInitiated() const {
    return m_iTurnLastSurpriseWarInitiated.get();
}

// Linux XP2 RVA 0x2425080
int Diplomacy::GetNumTilesCultureBombed(GameCore::PlayerTypes ePlayer) const {
    return m_iTilesCultureBombed.get()[static_cast<size_t>(ePlayer)];
}

// Linux XP2 RVA 0x2426310
int Diplomacy::GetWarmongerModifierWith(GameCore::PlayerTypes ePlayer) const {
    return GetGrievancesFromPlayer(ePlayer);
}

// Linux XP2 RVA 0x24289f0
void Diplomacy::ChangeAlliancePointsForCommonEnemyModifier(int iChange) {
    m_iAlliancePointsForCommonEnemyModifier = m_iAlliancePointsForCommonEnemyModifier.get() + iChange;
}

// Linux XP2 RVA 0x2428a20
void Diplomacy::ChangeAlliancePointsModifier(int iChange) {
    m_iAlliancePointsForModifier = m_iAlliancePointsForModifier.get() + iChange;
}

// Linux XP2 RVA 0x2428a50
void Diplomacy::ChangeAlliancePointsForTradeModifier(int iChange) {
    m_iAlliancePointsForTradeModifier = m_iAlliancePointsForTradeModifier.get() + iChange;
}

// Linux XP2 RVA 0x2428a80
void Diplomacy::SetAlliancesProvideSharedVis(bool bNewValue) {
    m_bAllAlliancesProvideSharedVis = bNewValue;
}

// Linux XP2 RVA 0x2429110
void Diplomacy::SetAllianceCultureMultiplier(int multiplier) {
    m_AllianceCultureMultiplier = multiplier;
}

// Linux XP2 RVA 0x2429140
void Diplomacy::SetAllianceEnvoysIncrease(int multiplier) {
    m_AllianceEnvoysMultiplier = multiplier;
}

// Linux XP2 RVA 0x2429170
void Diplomacy::SetAllianceReligiousPressureIncrease(int multiplier) {
    m_AllianceReligiousPressureMultiplier = multiplier;
}

// Linux XP2 RVA 0x24291a0
void Diplomacy::SetAllianceResearchTurns(int turns) {
    m_AllianceResearchTurns = turns;
}

// Linux XP2 RVA 0x24291d0
void Diplomacy::SetAllianceScienceMultiplier(int multiplier) {
    m_AllianceScienceMultiplier = multiplier;
}

// Linux XP2 RVA 0x2429230
void Diplomacy::SetAllianceFaithFromCitizens(int multiplier) {
    m_AllianceFaithPerCitizen = multiplier;
}

// Linux XP2 RVA 0x2429320
int Diplomacy::GetNumWarsDeclared() const {
    return m_iNumWarsDeclared.get();
}

// Linux XP2 RVA 0x2429330
int Diplomacy::GetTurnLastWarInitiated() const {
    return m_iTurnLastWarInitiated.get();
}

// Linux XP2 RVA 0x2429340
int Diplomacy::GetTurnLastWarReceived() const {
    return m_iTurnLastWarReceived.get();
}

// Linux XP2 RVA 0x2429b10
int Diplomacy::GetNumCitiesLiberated(GameCore::PlayerTypes ePlayer) const {
    return m_iCitiesLiberated.get()[static_cast<size_t>(ePlayer)];
}

// Linux XP2 RVA 0x2429bc0
int Diplomacy::GetNumCitiesRazed(GameCore::PlayerTypes ePlayer) const {
    return m_iCitiesRazed.get()[static_cast<size_t>(ePlayer)];
}

// Linux XP2 RVA 0x242bd80
void Diplomacy::ChangeGrievanceDecayModifier(int iDelta) {
    m_iGrievanceDecayModifier = m_iGrievanceDecayModifier.get() + iDelta;
}

// Linux XP2 RVA 0x242bdb0
void Diplomacy::ChangeGrievanceGenerationModifier(int iDelta) {
    m_iGrievanceGenerationModifier = m_iGrievanceGenerationModifier.get() + iDelta;
}

// Linux XP2 RVA 0x242d3e0
void Diplomacy::SetGrievanceDecayDisabled(bool bNewValue) {
    m_bGrievanceDecayDisabled = bNewValue;
}

// Linux XP2 RVA 0x242d6e0
void Diplomacy::ChangeFavorPerDelegation(int iNewValue) {
    m_iFavorPerDelegation = m_iFavorPerDelegation.get() + iNewValue;
}

// Linux XP2 RVA 0x242d710
void Diplomacy::ChangeFavorPerEmbassy(int iNewValue) {
    m_iFavorPerEmbassy = m_iFavorPerEmbassy.get() + iNewValue;
}

// Linux XP2 RVA 0x289be70
bool Diplomacy::IsNoOccupationPenalties() const {
    return m_bNoOccupationPenalties.get();
}

// Linux XP2 RVA 0x28e1290
int Diplomacy::GetOverallWarWearinessMultiplier() const {
    return m_iOverallWarWearinessMultiplier.get();
}

// Linux XP2 RVA 0x28e12a0
int Diplomacy::GetEnemyWarWearinessMultiplier() const {
    return m_iEnemyWarWearinessMultiplier.get();
}

// Linux XP2 RVA 0x28e12b0
int Diplomacy::GetDomesticWarWearinessMultiplier() const {
    return m_iDomesticWarWearinessMultiplier.get();
}

// Linux XP2 RVA 0x2988100
int Diplomacy::GetAllianceResearchTurns() const {
    return m_AllianceResearchTurns.get();
}

// Linux XP2 RVA 0x2988420
bool Diplomacy::IsAlliancesProvideSharedVis() const {
    return m_bAllAlliancesProvideSharedVis.get();
}

// Linux XP2 RVA 0x2988790
int Diplomacy::GetAlliancePointsForTradeModifier() const {
    return m_iAlliancePointsForTradeModifier.get();
}

// Linux XP2 RVA 0x29887a0
int Diplomacy::GetAlliancePointsForCommonEnemyModifier() const {
    return m_iAlliancePointsForCommonEnemyModifier.get();
}

// Linux XP2 RVA 0x29887c0
int Diplomacy::GetAlliancePointsModifier() const {
    return m_iAlliancePointsForModifier.get();
}

// Linux XP2 RVA 0x2988960
bool Diplomacy::IsGrievanceDecayDisabled() const {
    return m_bGrievanceDecayDisabled.get();
}

// Linux XP2 RVA 0x2988a10
int Diplomacy::GetGrievanceDecayModifier() const {
    return m_iGrievanceDecayModifier.get();
}

// Linux XP2 RVA 0x2aa73f0
bool Diplomacy::HasCityConvertedBy(GameCore::PlayerTypes ePlayer) const {
    return m_bConvertedCity.get()[static_cast<size_t>(ePlayer)];
}

// Linux XP2 RVA 0x2aa86f0
bool Diplomacy::HasDelegationAt(GameCore::PlayerTypes ePlayer) const {
    return m_bHasDelegation.get()[static_cast<size_t>(ePlayer)];
}

// Linux XP2 RVA 0x2aa8710
bool Diplomacy::HasEmbassyAt(GameCore::PlayerTypes ePlayer) const {
    return m_bHasEmbassy.get()[static_cast<size_t>(ePlayer)];
}

// Linux XP2 RVA 0x2aaa100
bool Diplomacy::HadFriendlyMeeting(GameCore::PlayerTypes ePlayer) const {
    return m_bHadFriendlyMeeting.get()[static_cast<size_t>(ePlayer)];
}

// Linux XP2 RVA 0x2aaa120
void Diplomacy::SetHadFriendlyMeeting(GameCore::PlayerTypes ePlayer, bool bNewValue) {
    m_bHadFriendlyMeeting.edit()[static_cast<size_t>(ePlayer)] = bNewValue;
}

// Linux XP2 RVA 0x2aaae60
int Diplomacy::GetDenouncedTurn(GameCore::PlayerTypes ePlayer) const {
    return m_iDenounced.get()[static_cast<size_t>(ePlayer)];
}

// Linux XP2 RVA 0x2ab7400
int Diplomacy::GetGrievanceGenerationModifier() const {
    return m_iGrievanceGenerationModifier.get();
}

// Linux XP2 RVA 0x2ab7420
int Diplomacy::GetMaxWarmongerPercent() const {
    return m_iMaxWarmongerPercent.get();
}

// Linux XP2 RVA 0x2ab76e0
void Diplomacy::SetVisibilitySource(GameCore::PlayerTypes player, int newSrc) {
    m_visibilitySource.edit()[static_cast<size_t>(player)] = static_cast<DiplomaticVisibilitySources>(newSrc);
}

// Linux XP2 RVA 0x2ab7710
GameCore::DiplomaticVisibilitySources Diplomacy::GetVisibilitySource(GameCore::PlayerTypes player) const {
    return m_visibilitySource.get()[static_cast<size_t>(player)];
}

// Linux XP2 RVA 0x2ab8ad0
int Diplomacy::GetFavorPerDelegation() const {
    return m_iFavorPerDelegation.get();
}

// Linux XP2 RVA 0x2ab8ae0
int Diplomacy::GetFavorPerEmbassy() const {
    return m_iFavorPerEmbassy.get();
}

// Linux XP2 RVA 0x2be5b50
void Diplomacy::ChangeNumTilesCultureBombed(GameCore::PlayerTypes ePlayer, int iDelta) {
    m_iTilesCultureBombed.edit()[static_cast<size_t>(ePlayer)] += iDelta;
}

// Linux XP2 RVA 0x2428e40
void Diplomacy::SetWarmongerScalingMultiplier(GameCore::FixedPoint xNewValue) {
    m_xWarmongerScalingMultiplier = xNewValue;
}

// Linux XP2 RVA 0x2aa7290
bool Diplomacy::HasDenounced(GameCore::PlayerTypes ePlayer) const {
    return m_iDenounced.get()[static_cast<size_t>(ePlayer)] >= 0;
}

// Linux XP2 RVA 0x2aa7410
bool Diplomacy::IsOccupyingOriginalCity(GameCore::PlayerTypes ePlayer) const {
    const auto index = static_cast<unsigned>(ePlayer);
    return index < static_cast<unsigned>(PlayerTypes::MAX_PLAYERS) ? m_bOccupiesOriginalCity.get()[static_cast<long>(ePlayer)] : 0;
}

// Linux XP2 RVA 0x2aa7920
void Diplomacy::NeverMakePeaceWith(GameCore::PlayerTypes eRecipient) {
    EditPlayer().GetDiplomaticAI().SetExcludedItem(eRecipient, 0x8bbf84ccu, 0x209afa81u);
}

// Linux XP2 RVA 0x2aa7950
bool Diplomacy::IsDiplomaticActionValidIgnoringNotifications(GameCore::AI::DiplomaticActions action, GameCore::PlayerTypes eTargetPlayer, bool forcePathUpdate, bool assumeDenouncement, bool assumeCorrectState, ::Data::TypedVariantMap * pkResults) const {
    return IsDiplomaticActionValid(action, eTargetPlayer, false, assumeDenouncement, assumeCorrectState, pkResults, false);
}

// Linux XP2 RVA 0x2aa8d50
bool Diplomacy::HasPendingNotificationForAction(GameCore::AI::DiplomaticActions action,
                                                GameCore::PlayerTypes eTargetPlayer) const {
    const auto hAIAction = static_cast<AI::DiplomaticActions>(Types::GetHash(action));
    if (hAIAction == AI::DiplomaticActions::DIPLOACTION_VIEW_TRADE ||
        hAIAction == AI::DiplomaticActions::DIPLOACTION_VIEW_DEMAND_TRIBUTE) {
        if (HasPendingNotificationForAction(action, GetPlayer().GetID(), eTargetPlayer) &&
            HasPendingNotificationForAction(action, eTargetPlayer, GetPlayer().GetID()))
            return true;
    } else {
        if (HasPendingNotificationForAction(action, GetPlayer().GetID(), eTargetPlayer) ||
            HasPendingNotificationForAction(action, eTargetPlayer, GetPlayer().GetID()))
            return true;
    }
    return false;
}

// XP2 helper at 0x2aa8b60
static unsigned int ConvertAIDiplomaticActionID(GameCore::AI::DiplomaticActions action);

// Linux XP2 RVA 0x2aa8e00
bool Diplomacy::HasPendingNotificationForAction(GameCore::AI::DiplomaticActions action,
                                                GameCore::PlayerTypes eThisPlayer,
                                                GameCore::PlayerTypes eOtherPlayer) const {
    auto hAIAction = static_cast<AI::DiplomaticActions>(Types::GetHash(action));
    auto hAction = static_cast<GameCore::Diplomacy::Action::Types::Type>(ConvertAIDiplomaticActionID(hAIAction));
    bool bHasPendingDeal = false;
    bool bHasPendingDemand = false;
    if (Manager::GetInstance().IsValid(eThisPlayer)) {
        const auto& playerNotifications = Reporting::Notification::Manager::Get().GetPlayerNotifications(eThisPlayer);
        const auto& notifications = playerNotifications.GetList();
        for (auto* const notification : notifications) {
            if (static_cast<unsigned int>(notification->GetType()) == 0xe661da67u &&
                !notification->IsLocked() && !notification->IsDismissed() && !notification->IsExpired()) {
                const auto* session = static_cast<const Reporting::Notification::DiplomacySession*>(notification);
                if (eOtherPlayer == PlayerTypes::NO_PLAYER || session->GetOtherPlayer() == eOtherPlayer) {
                    auto statement = session->CreateStatement();
                    if (statement.get() != nullptr) {
                        if (statement->GetActionType() == GameCore::Diplomacy::Action::Types::Type::MAKE_DEAL &&
                            statement->ActionRequiresResponse()) {
                            if (hAIAction != AI::DiplomaticActions::DIPLOACTION_VIEW_TRADE &&
                                hAIAction != AI::DiplomaticActions::DIPLOACTION_VIEW_DEMAND_TRIBUTE) {
                                return true;
                            }
                            const auto dealAction = static_cast<const GameCore::Diplomacy::Statement::MakeDeal*>(
                                statement.get())->GetDealAction();
                            if (dealAction == GameCore::Diplomacy::Deal::ProposalAction::DEMANDED)
                                bHasPendingDemand = true;
                            else
                                bHasPendingDeal = true;
                        }
                        if (statement->GetActionType() == hAction) {
                            if (statement->ActionRequiresResponse()) return true;
                        }
                    }
                }
            }
        }
    }
    switch (hAIAction) {
    case AI::DiplomaticActions::DIPLOACTION_VIEW_TRADE:
        return !bHasPendingDeal;
    case AI::DiplomaticActions::DIPLOACTION_VIEW_DEMAND_TRIBUTE:
        return !bHasPendingDemand;
    default:
        break;
    }
    return false;
}

// Linux XP2 RVA 0x2aa9280
void Diplomacy::RemovePendingNotificationsForAction(GameCore::AI::DiplomaticActions action,
                                                    GameCore::PlayerTypes eOtherPlayer) {
    RemovePendingNotificationsForAction(action, GetPlayer().GetID(), eOtherPlayer,
                                         GameCore::Player::NotificationID());
    RemovePendingNotificationsForAction(action, eOtherPlayer, GetPlayer().GetID(),
                                         GameCore::Player::NotificationID());
}

// Linux XP2 RVA 0x2aa9300
void Diplomacy::RemoveOlderPendingNotificationsForAction(
    GameCore::AI::DiplomaticActions action, GameCore::PlayerTypes eOtherPlayer,
    GameCore::Player::NotificationID kNotificationID) {
    RemovePendingNotificationsForAction(action, GetPlayer().GetID(), eOtherPlayer, kNotificationID);
    RemovePendingNotificationsForAction(action, eOtherPlayer, GetPlayer().GetID(), kNotificationID);
}

// Linux XP2 RVA 0x2aa9090
void Diplomacy::RemovePendingNotificationsForAction(
    GameCore::AI::DiplomaticActions action, GameCore::PlayerTypes eThisPlayer,
    GameCore::PlayerTypes eOtherPlayer, GameCore::Player::NotificationID kNotificationID) {
    const unsigned int actionType = ConvertAIDiplomaticActionID(action);
    const auto& notifications = Reporting::Notification::Manager::Get()
                                    .GetPlayerNotifications(eThisPlayer)
                                    .GetList();
    for (const Reporting::Notification::Instance* notification : notifications) {
        if (!kNotificationID.IsValid() || notification->GetID() != kNotificationID) {
            if (static_cast<unsigned int>(notification->GetType()) != 0xe661da67u ||
                notification->IsExpired() || notification->IsDismissed()) {
                continue;
            }
            const auto* session =
                static_cast<const Reporting::Notification::DiplomacySession*>(notification);
            if (session->GetOtherPlayer() != eOtherPlayer) continue;
            std::unique_ptr<GameCore::Diplomacy::Statement::Instance> statement =
                session->CreateStatement();
            if (statement && static_cast<unsigned int>(statement->GetActionType()) == actionType &&
                statement->ActionRequiresResponse()) {
                Reporting::Notification::Manager::Edit().Dismiss(notification->GetID());
                break;
            }
        }
    }
}

// Linux XP2 RVA 0x2aaae30
void Diplomacy::ResetDenouncement(GameCore::PlayerTypes ePlayer) {
    if (ePlayer != PlayerTypes::NO_PLAYER) m_iDenounced.edit()[static_cast<size_t>(ePlayer)] = -1;
}

// Linux XP2 RVA 0x2aac1a0
int Diplomacy::GetLastTurnOfferedDeal(GameCore::PlayerTypes ePlayer) const {
    const auto index = static_cast<unsigned>(ePlayer);
    return index < static_cast<unsigned>(PlayerTypes::MAX_PLAYERS) ? m_iOfferedDeal.get()[static_cast<long>(ePlayer)] : 0;
}

// Linux XP2 RVA 0x2aac1f0
int Diplomacy::GetWarWearinessFrom(GameCore::PlayerTypes ePlayer) const {
    const auto index = static_cast<unsigned>(ePlayer);
    return index < static_cast<unsigned>(PlayerTypes::MAX_PLAYERS) ? m_iWarWeariness.get()[static_cast<long>(ePlayer)] : 0;
}

// Linux XP2 RVA 0x2aae9b0
void Diplomacy::AddDynamicVisibility(int iValue, GameCore::DiplomaticVisibilitySources eSource, GameCore::DiplomaticSourceTypes eSourceType) {
    const DiploVisibilityAddition entry{iValue, eSource, eSourceType};
    m_aDynamicBonuses.edit().push_back(entry);
}

// Linux XP2 RVA 0x2aae9e0
void Diplomacy::RemoveDynamicVisibility(DiplomaticVisibilitySources source) {
    eastl::vector<DiploVisibilityAddition, eastl::allocator> dynamicBonuses;
    dynamicBonuses = m_aDynamicBonuses.get();
    m_aDynamicBonuses.edit().clear();
    auto bonus = dynamicBonuses.begin();
    while (bonus != dynamicBonuses.end()) {
        if (bonus->m_eSource != source) m_aDynamicBonuses.edit().push_back(*bonus);
        ++bonus;
    }
}

// Linux XP2 RVA 0x2aaf630
void Diplomacy::AddDiplomaticMovementModifier(GameCore::DiplomaticYieldSources eSource, int iTurnsActive, int iExtraMoves) {
    const DiplomaticMovementModifier entry{eSource, iTurnsActive, iExtraMoves};
    m_aDiplomaticMovementModifiers.edit().push_back(entry);
}

// Linux XP2 RVA 0x2aaf780
void Diplomacy::AddDiplomaticCombatModifier(GameCore::DiplomaticYieldSources eSource, int iTurnsActive, int iCombatBonus, bool bReligiousOnly) {
    const DiplomaticCombatModifier entry{eSource, iTurnsActive, iCombatBonus, bReligiousOnly};
    m_aDiplomaticCombatModifiers.edit().push_back(entry);
}

// Linux XP2 RVA 0x2aaf7c0
void Diplomacy::AddDiploActionPrereqOverride(GameCore::AI::DiplomaticActions eAction, GameCore::CivicTypes eCivic, GameCore::TechTypes eTech) {
    const DiploActionPrereqOverride entry{eAction, eCivic, eTech};
    m_aDiploActionOverrides.edit().push_back(entry);
}

// Linux XP2 RVA 0x2aaf7f0
void Diplomacy::AddBannedDiploActionsSpecificCivilizations(GameCore::AI::DiplomaticActions eAction, GameCore::CivilizationTypes eCiv) {
    const BannedDiploActionsSpecificCivilizations entry{eAction, eCiv};
    m_aBannedDiploActionsSpecificCivilizations.edit().push_back(entry);
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2166c40
bool GameCore::Player::Diplomacy::CanEnforceBorders() const { return m_bCanEnforceBorders.get(); }

namespace GameCore::Player {

// Linux XP2 RVA 0x2aa6f90
int Diplomacy::GetAtWarChangeTurn(PlayerTypes ePlayer) const {
    return Game::DiplomaticRelations::Get().GetWarChangedTurn(GetPlayer().GetID(), ePlayer);
}

// Linux XP2 RVA 0x2aa72b0
bool Diplomacy::HasDefensivePact(PlayerTypes ePlayer) const {
    return Game::DiplomaticRelations::Get().IsInDefensivePact(GetPlayer().GetID(), ePlayer);
}

// Linux XP2 RVA 0x2aa7860
bool Diplomacy::HasDeclaredFriendship(PlayerTypes ePlayer) const {
    return Game::DiplomaticRelations::Get().HasDeclaredFriendship(GetPlayer().GetID(), ePlayer);
}

// Linux XP2 RVA 0x2aa78a0
bool Diplomacy::HasAllied(PlayerTypes ePlayer) const {
    return Game::DiplomaticRelations::Get().IsAllied(GetPlayer().GetID(), ePlayer);
}

// Linux XP2 RVA 0x2aa78e0
bool Diplomacy::HasPermanentAlliance(PlayerTypes ePlayer) const {
    return Game::DiplomaticRelations::Get().IsPermanentlyAllied(GetPlayer().GetID(), ePlayer);
}

// Linux XP2 RVA 0x2aa8780
TechTypes Diplomacy::GetResearchAgreementTech(PlayerTypes ePlayer) const {
    return Game::DiplomaticRelations::Get().GetResearchAgreementTech(GetPlayer().GetID(), ePlayer);
}

// Linux XP2 RVA 0x2aab100
AllianceTypes Diplomacy::GetAllianceType(PlayerTypes ePlayer) const {
    return Game::DiplomaticRelations::Get().GetAllianceType(GetPlayer().GetID(), ePlayer);
}

// Linux XP2 RVA 0x2aac4e0
int Diplomacy::GetGrievancesFromPlayer(PlayerTypes ePlayer) const {
    return Game::DiplomaticRelations::Get().GetGrievanceScore(GetPlayer().GetID(), ePlayer);
}

// Linux XP2 RVA 0x2aaacc0
void Diplomacy::ApplyGrievancesFromPlayer(PlayerTypes ePlayer, int iDelta,
                                           const char* szDescriptionKey,
                                           const char* descriptArgKey, bool bAppend) {
    if (iDelta == 0) return;

    const int generationModifier = GetGrievanceGenerationModifier();
    const int otherGenerationModifier =
        Manager::GetInstance().GetPlayer(ePlayer).GetDiplomacy().GetGrievanceGenerationModifier();
    const unsigned int percent = unsigned(generationModifier) +
                                 unsigned(otherGenerationModifier) + 100u;
    const int adjustedDelta = static_cast<int>(
        static_cast<double>(static_cast<int>(percent * unsigned(iDelta))) * 0.01);

    Game::DiplomaticRelations::Edit().ChangeGrievanceAndTension(
        GetPlayer().GetID(), ePlayer, adjustedDelta);
    Reporting::Event::Send(Reporting::Event::Type(0x7989583fu),
                           static_cast<int>(GetPlayer().GetID()),
                           static_cast<int>(ePlayer));

    Game::GrievanceLogItem kLogItem;
    kLogItem.m_eTarget = GetPlayer().GetID();
    kLogItem.m_eInitiator = ePlayer;
    kLogItem.m_iGameTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    kLogItem.m_iAmount = adjustedDelta;
    kLogItem.m_szDescriptionKey = szDescriptionKey;
    kLogItem.m_szDescArgKey = descriptArgKey ? descriptArgKey : "";
    Game::DiplomaticRelations::Edit().AddGrievanceLogEntry(kLogItem, bAppend);
}

// Linux XP2 RVA 0x2aac520
void Diplomacy::ForgiveGrievancesFromPlayer(PlayerTypes ePlayer, int iGrievanceDrop,
                                             const char* szDescriptionKey,
                                             const char* descriptArgKey, bool bAppend) {
    const int generationModifier = GetGrievanceGenerationModifier();
    const int otherGenerationModifier =
        Manager::GetInstance().GetPlayer(ePlayer).GetDiplomacy().GetGrievanceGenerationModifier();
    int iMultiplier = int(unsigned(generationModifier) +
                          unsigned(otherGenerationModifier) + 100u);
    int adjustedDrop = static_cast<int>(static_cast<double>(
        static_cast<int>(unsigned(iMultiplier) * unsigned(iGrievanceDrop))) * 0.01);

    adjustedDrop = (std::min)(
        adjustedDrop,
        Game::DiplomaticRelations::Get().GetGrievanceScore(GetPlayer().GetID(), ePlayer));
    if (adjustedDrop <= 0) return;

    auto& relations = Game::DiplomaticRelations::Edit();
    const PlayerTypes currentPlayer = GetPlayer().GetID();
    adjustedDrop = -adjustedDrop;
    relations.ChangeGrievanceScore(currentPlayer, ePlayer, adjustedDrop);

    Game::GrievanceLogItem kLogItem;
    kLogItem.m_eTarget = GetPlayer().GetID();
    kLogItem.m_eInitiator = ePlayer;
    kLogItem.m_iGameTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    kLogItem.m_iAmount = adjustedDrop;
    kLogItem.m_szDescriptionKey = szDescriptionKey;
    kLogItem.m_szDescArgKey = descriptArgKey ? descriptArgKey : "";
    Game::DiplomaticRelations::Edit().AddGrievanceLogEntry(kLogItem, bAppend);
}

// Linux XP2 RVA 0x2aace40
int Diplomacy::GetDeclaredFriendshipTurn(PlayerTypes ePlayer) const {
    return Game::DiplomaticRelations::Get().GetDeclaredFriendshipTurn(GetPlayer().GetID(), ePlayer);
}

// Linux XP2 RVA 0x2aab140
void Diplomacy::RenewAlliance(PlayerTypes ePlayer) {
    Game::DiplomaticRelations::Edit().ResetAllianceDuration(GetPlayer().GetID(), ePlayer);
}

// Linux XP2 RVA 0x2aab180
void Diplomacy::SetPermanentAlliance(PlayerTypes ePlayer) {
    Game::DiplomaticRelations::Edit().SetPermanentAlliance(GetPlayer().GetID(), ePlayer);
}

// Linux XP2 RVA 0x2aabbc0
void Diplomacy::SetResearchAgreementTech(PlayerTypes ePlayer, TechTypes eTech) {
    Game::DiplomaticRelations::Edit().SetResearchAgreementTech(GetPlayer().GetID(), ePlayer, eTech);
}

// Linux XP2 RVA 0x2aab9e0
void Diplomacy::SetHasDefensivePact(PlayerTypes ePlayer, bool bNewValue) {
    Game::DiplomaticRelations::Edit().SetIsInDefensivePact(GetPlayer().GetID(), ePlayer, bNewValue);
}

// Linux XP2 RVA 0x2aabb30
void Diplomacy::SetFightingJointWar(PlayerTypes target, PlayerTypes partner) {
    Game::DiplomaticRelations::Edit().SetJointWarTarget(GetPlayer().GetID(), partner, target);
}

// Linux XP2 RVA 0x2aabb80
bool Diplomacy::IsFightingAnyJointWarWith(PlayerTypes partner) const {
    return Game::DiplomaticRelations::Get().GetJointWarTarget(GetPlayer().GetID(), partner) != PlayerTypes::NO_PLAYER;
}

// Linux XP2 RVA 0x2aa4bb0
bool Diplomacy::IsAtWarWith(PlayerTypes ePlayer) const {
    const auto* other = Manager::GetInstance().GetValidPlayer(ePlayer);
    return other && other->IsAlive() && Game::DiplomaticRelations::Get().IsAtWar(GetPlayer().GetID(), ePlayer);
}

// Linux XP2 RVA 0x2aa65a0
bool Diplomacy::HasMet(PlayerTypes ePlayer) const {
    if (!Manager::GetInstance().IsValid(ePlayer) || GetPlayer().GetID() == ePlayer) return false;
    return Game::DiplomaticRelations::Get().HasMet(GetPlayer().GetID(), ePlayer);
}

// Linux XP2 RVA 0x2aaa040
int Diplomacy::GetMetTurn(PlayerTypes ePlayer) const {
    if (!Manager::GetInstance().IsValid(ePlayer) || GetPlayer().GetID() == ePlayer) return -1;
    return Game::DiplomaticRelations::Get().GetMetTurn(GetPlayer().GetID(), ePlayer);
}

// Linux XP2 RVA 0x2aaa0b0
EraTypes Diplomacy::GetMetEra(PlayerTypes ePlayer) const {
    if (!Manager::GetInstance().IsValid(ePlayer) || GetPlayer().GetID() == ePlayer) return EraTypes(-1);
    return EraTypes(m_iEraPlayerMet.get()[static_cast<long>(ePlayer)]);
}

// Linux XP2 RVA 0x2aa8730
bool Diplomacy::HasOpenBordersFrom(PlayerTypes ePlayer) const {
    return m_iOpenBordersFromCount.get()[static_cast<long>(ePlayer)] != 0 || HasAllied(ePlayer) || HasPermanentAlliance(ePlayer);
}

// Linux XP2 RVA 0x2aaa150
void Diplomacy::SetHasOpenBordersFrom(PlayerTypes player, bool value) {
    int iCurrentCount = m_iOpenBordersFromCount.get()[static_cast<long>(player)];
    int iNewCount = iCurrentCount + (value ? 1 : -1);
    if (iNewCount < 0) iNewCount = 0;
    m_iOpenBordersFromCount.edit()[static_cast<long>(player)] = iNewCount;

    if (iNewCount == 0) {
        m_iOpenBordersEndedTurn.edit()[static_cast<long>(player)] =
            Context::Globals::GetGame()->GetCurrentGameTurn();
    }
    if (iNewCount == 1 && value) {
        Context::Globals::GetGame()->GetSignals().OnOpenBordersDeclared.Dispatch(
            &Manager::GetInstance().GetPlayer(GetPlayer().GetID()),
            &Manager::GetInstance().GetPlayer(player));
    } else if (iNewCount == 0) {
        ExpelFromTerritory(player, ExpelReason::BORDER_CLOSED, nullptr);
        Context::Globals::GetGame()->GetSignals().OnOpenBordersEnded.Dispatch(
            &Manager::GetInstance().GetPlayer(GetPlayer().GetID()),
            &Manager::GetInstance().GetPlayer(player));
    }

    Reporting::Event::Send(Reporting::Event::Type(0x52e2805cu), static_cast<int>(GetPlayer().GetID()), value);
}

// Linux XP2 RVA 0x2aa7240
bool Diplomacy::HasBeenDenouncedBy(PlayerTypes ePlayer) const {
    return Manager::GetInstance().GetPlayer(ePlayer).GetDiplomacy().HasDenounced(GetPlayer().GetID());
}

// Linux XP2 RVA 0x2aa9390
bool Diplomacy::IsDealItemValid(const GameCore::Diplomacy::Deal::Item::Instance& kItem) const {
    using GameCore::Diplomacy::Deal::Item::ActionTypes;
    using GameCore::Diplomacy::Deal::Item::Agreements;

    if (kItem.GetType() == static_cast<uint>(GameCore::Diplomacy::Deal::Item::Types::AGREEMENTS) &&
        Manager::GetInstance().IsValid(kItem.GetToPlayer())) {
        const Instance& recipient = Context::Globals::GetPlayer(kItem.GetToPlayer());
        const ActionTypes agreementType = static_cast<const Agreements&>(kItem).GetAgreementType();
        if (agreementType == ActionTypes::RESEARCH_AGREEMENT) {
            const TechTypes eTech = static_cast<TechTypes>(Types::GetIndex(
                static_cast<TechTypes>(static_cast<uint>(kItem.GetValueType()))));
            if (!recipient.GetTechs().HasBoostBeenTriggered(eTech) &&
                !m_pPlayer->GetTechs().HasBoostBeenTriggered(eTech) &&
                !recipient.GetTechs().HasTech(eTech) && !m_pPlayer->GetTechs().HasTech(eTech)) {
                if (recipient.GetTechs().CanResearch(eTech) ||
                    m_pPlayer->GetTechs().CanResearch(eTech)) {
                    for (auto* const player : Context::Globals::GetPlayerManager().GetAliveMajors()) {
                        if (GetResearchAgreementTech(player->GetID()) == eTech) return false;
                    }
                    return true;
                }
            }
        } else if (agreementType == ActionTypes::JOINT_WAR) {
            const PlayerTypes opponent = static_cast<PlayerTypes>(
                static_cast<uint>(kItem.GetValueType()));
            WarTypes warType = IsJointWarTypeAllowed(WarTypes::GOLDEN_AGE_WAR,
                                                     recipient.GetID(), opponent)
                ? WarTypes::GOLDEN_AGE_WAR
                : WarTypes::FORMAL_WAR;
            if (kItem.GetParameters().FindVariant(0xc9f3bfe3u)) {
                warType = static_cast<WarTypes>(static_cast<uint>(
                    kItem.GetParameters().GetVariant(0xc9f3bfe3u)));
            }

            if (!Manager::GetInstance().IsValid(opponent) ||
                !Manager::GetInstance().IsAlive(opponent) ||
                !Manager::GetInstance().IsMajor(opponent)) {
                return false;
            }
            if (GameCore::Rules::Players::Get().AreOnSameTeam(m_pPlayer->GetID(), opponent) ||
                GameCore::Rules::Players::Get().AreOnSameTeam(recipient.GetID(), opponent)) return false;
            if (HasAllied(opponent) || recipient.GetDiplomacy().HasAllied(opponent)) return false;
            if (HasDeclaredFriendship(opponent) ||
                recipient.GetDiplomacy().HasDeclaredFriendship(opponent)) return false;
            if (IsAtWarWith(opponent) || recipient.GetDiplomacy().IsAtWarWith(opponent)) return false;
            if (!HasMet(opponent) || !recipient.GetDiplomacy().HasMet(opponent)) {
                return false;
            }
            if (!IsJointWarTypeAllowed(warType, recipient.GetID(), opponent)) {
                return false;
            }
            if (CanDeclareWarOn(opponent, WarTypes::JOINT_WAR, true, false, -1, nullptr) &&
                recipient.GetDiplomacy().CanDeclareWarOn(opponent, WarTypes::JOINT_WAR, true, false, -1, nullptr)) {
                return true;
            }
        } else if (agreementType == ActionTypes::THIRD_PARTY_WAR) {
            const PlayerTypes opponent = static_cast<PlayerTypes>(
                static_cast<uint>(kItem.GetValueType()));
            WarTypes warType = IsThirdPartyWarTypeAllowed(WarTypes::GOLDEN_AGE_WAR,
                                                          recipient.GetID(), opponent)
                ? WarTypes::GOLDEN_AGE_WAR
                : WarTypes::FORMAL_WAR;
            if (kItem.GetParameters().FindVariant(0xc9f3bfe3u)) {
                warType = static_cast<WarTypes>(static_cast<uint>(
                    kItem.GetParameters().GetVariant(0xc9f3bfe3u)));
            }

            if (!Manager::GetInstance().IsValid(opponent) ||
                !Manager::GetInstance().IsAlive(opponent) ||
                !Manager::GetInstance().IsMajor(opponent)) {
                return false;
            }
            if (!recipient.GetDiplomacy().IsAtWarWith(opponent)) {
                return false;
            }
            if (GameCore::Rules::Players::Get().AreOnSameTeam(m_pPlayer->GetID(), opponent)) return false;
            if (HasAllied(opponent)) return false;
            if (HasDeclaredFriendship(opponent)) return false;
            if (IsAtWarWith(opponent)) return false;
            if (!HasMet(opponent) || !recipient.GetDiplomacy().HasMet(opponent)) {
                return false;
            }
            if (!IsThirdPartyWarTypeAllowed(warType, recipient.GetID(), opponent)) {
                return false;
            }
            if (CanDeclareWarOn(opponent, WarTypes::JOINT_WAR, true, false, -1, nullptr)) {
                return true;
            }
        } else if (agreementType == ActionTypes::ALLIANCE) {
            if (HasAllied(recipient.GetID())) return false;
            const AllianceTypes alliance = static_cast<AllianceTypes>(
                static_cast<uint>(kItem.GetValueType()));
            if (GetPlayerWithAllianceType(alliance) != PlayerTypes::NO_PLAYER ||
                recipient.GetDiplomacy().GetPlayerWithAllianceType(alliance) != PlayerTypes::NO_PLAYER) {
                return false;
            }
            return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2aa99f0
bool Diplomacy::IsJointWarTypeAllowed(WarTypes warType, PlayerTypes partner,
                                      PlayerTypes opponent) const {
    const auto* enemyPlayer = Manager::GetInstance().GetValidPlayer(opponent);
    const auto* otherPlayer = Manager::GetInstance().GetValidPlayer(partner);
    if (!enemyPlayer || !otherPlayer || !otherPlayer->IsMajor() || !enemyPlayer->IsMajor() ||
        !otherPlayer->IsAlive() || !enemyPlayer->IsAlive()) return false;

    switch (warType) {
    case WarTypes::FORMAL_WAR:
        return IsDiplomaticActionValidIgnoringNotifications(AI::INDEX_DIPLOACTION_DECLARE_FORMAL_WAR, opponent, false, false, false, nullptr) ||
               otherPlayer->GetDiplomacy().IsDiplomaticActionValidIgnoringNotifications(
                   AI::INDEX_DIPLOACTION_DECLARE_FORMAL_WAR, opponent, false, false, false, nullptr);
    case WarTypes::HOLY_WAR:
        return IsDiplomaticActionValidIgnoringNotifications(AI::INDEX_DIPLOACTION_DECLARE_HOLY_WAR, opponent, false, false, false, nullptr) ||
               otherPlayer->GetDiplomacy().IsDiplomaticActionValidIgnoringNotifications(
                   AI::INDEX_DIPLOACTION_DECLARE_HOLY_WAR, opponent, false, false, false, nullptr);
    case WarTypes::COLONIAL_WAR:
        return IsDiplomaticActionValidIgnoringNotifications(AI::INDEX_DIPLOACTION_DECLARE_COLONIAL_WAR, opponent, false, false, false, nullptr) ||
               otherPlayer->GetDiplomacy().IsDiplomaticActionValidIgnoringNotifications(
                   AI::INDEX_DIPLOACTION_DECLARE_COLONIAL_WAR, opponent, false, false, false, nullptr);
    case WarTypes::LIBERATION_WAR:
        return IsDiplomaticActionValidIgnoringNotifications(AI::INDEX_DIPLOACTION_DECLARE_LIBERATION_WAR, opponent, false, false, false, nullptr) ||
               otherPlayer->GetDiplomacy().IsDiplomaticActionValidIgnoringNotifications(
                   AI::INDEX_DIPLOACTION_DECLARE_LIBERATION_WAR, opponent, false, false, false, nullptr);
    case WarTypes::PROTECTORATE_WAR:
        return IsDiplomaticActionValidIgnoringNotifications(AI::INDEX_DIPLOACTION_DECLARE_PROTECTORATE_WAR, opponent, false, false, false, nullptr) ||
               otherPlayer->GetDiplomacy().IsDiplomaticActionValidIgnoringNotifications(
                   AI::INDEX_DIPLOACTION_DECLARE_PROTECTORATE_WAR, opponent, false, false, false, nullptr);
    case WarTypes::RECONQUEST_WAR:
        return IsDiplomaticActionValidIgnoringNotifications(AI::INDEX_DIPLOACTION_DECLARE_RECONQUEST_WAR, opponent, false, false, false, nullptr) ||
               otherPlayer->GetDiplomacy().IsDiplomaticActionValidIgnoringNotifications(
                   AI::INDEX_DIPLOACTION_DECLARE_RECONQUEST_WAR, opponent, false, false, false, nullptr);
    case WarTypes::TERRITORIAL_WAR:
        return IsDiplomaticActionValidIgnoringNotifications(AI::INDEX_DIPLOACTION_DECLARE_TERRITORIAL_WAR, opponent, false, false, false, nullptr) ||
               otherPlayer->GetDiplomacy().IsDiplomaticActionValidIgnoringNotifications(
                   AI::INDEX_DIPLOACTION_DECLARE_TERRITORIAL_WAR, opponent, false, false, false, nullptr);
    case WarTypes::GOLDEN_AGE_WAR:
        return IsDiplomaticActionValidIgnoringNotifications(AI::INDEX_DIPLOACTION_DECLARE_GOLDEN_AGE_WAR, opponent, false, false, false, nullptr) ||
               otherPlayer->GetDiplomacy().IsDiplomaticActionValidIgnoringNotifications(
                   AI::INDEX_DIPLOACTION_DECLARE_GOLDEN_AGE_WAR, opponent, false, false, false, nullptr);
    case WarTypes::WAR_OF_RETRIBUTION:
        return IsDiplomaticActionValidIgnoringNotifications(AI::INDEX_DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION, opponent, false, false, false, nullptr) ||
               otherPlayer->GetDiplomacy().IsDiplomaticActionValidIgnoringNotifications(
                   AI::INDEX_DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION, opponent, false, false, false, nullptr);
    case WarTypes::IDEOLOGICAL_WAR:
        return IsDiplomaticActionValidIgnoringNotifications(AI::INDEX_DIPLOACTION_DECLARE_IDEOLOGICAL_WAR, opponent, false, false, false, nullptr) ||
               otherPlayer->GetDiplomacy().IsDiplomaticActionValidIgnoringNotifications(
                   AI::INDEX_DIPLOACTION_DECLARE_IDEOLOGICAL_WAR, opponent, false, false, false, nullptr);
    default:
        return false;
    }
}

// Linux XP2 RVA 0x2aa9bb0
bool Diplomacy::IsThirdPartyWarTypeAllowed(WarTypes warType, PlayerTypes partner,
                                           PlayerTypes opponent) const {
    const auto* enemyPlayer = Manager::GetInstance().GetValidPlayer(opponent);
    const auto* otherPlayer = Manager::GetInstance().GetValidPlayer(partner);
    if (!enemyPlayer || !otherPlayer) return false;
    if (!otherPlayer->IsMajor()) return false;
    if (!enemyPlayer->IsMajor()) return false;
    if (!otherPlayer->IsAlive()) return false;
    const bool enemyIsAlive = enemyPlayer->IsAlive();
    if (warType == WarTypes::SURPRISE_WAR) return false;
    if (!enemyIsAlive) return false;

    if (Game::DiplomaticRelations::Get().GetWarType(partner, opponent) == warType) return true;

    if (warType == WarTypes::FORMAL_WAR) {
        return IsDiplomaticActionValid(AI::INDEX_DIPLOACTION_DECLARE_FORMAL_WAR, opponent, false,
                                       true, true, nullptr, false);
    }
    if (warType == WarTypes::RECONQUEST_WAR) {
        return IsDiplomaticActionValid(
            AI::INDEX_DIPLOACTION_DECLARE_RECONQUEST_WAR, opponent, false, false, false, nullptr,
            false);
    }

    switch (warType) {
        case WarTypes::PROTECTORATE_WAR:
            return IsDiplomaticActionValid(
                AI::INDEX_DIPLOACTION_DECLARE_PROTECTORATE_WAR, opponent, false, false, false,
                nullptr, false);
        case WarTypes::GOLDEN_AGE_WAR:
            return IsDiplomaticActionValid(
                AI::INDEX_DIPLOACTION_DECLARE_GOLDEN_AGE_WAR, opponent, false, false, false,
                nullptr, false);
        case WarTypes::WAR_OF_RETRIBUTION:
            return IsDiplomaticActionValid(
                AI::INDEX_DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION, opponent, false, false, false,
                nullptr, false);
        case WarTypes::LIBERATION_WAR:
            return IsDiplomaticActionValid(
                AI::INDEX_DIPLOACTION_DECLARE_LIBERATION_WAR, opponent, false, false, false,
                nullptr, false);
        case WarTypes::HOLY_WAR:
            return IsDiplomaticActionValid(
                AI::INDEX_DIPLOACTION_DECLARE_HOLY_WAR, opponent, false, false, false, nullptr,
                false);
        case WarTypes::TERRITORIAL_WAR:
            return IsDiplomaticActionValid(
                AI::INDEX_DIPLOACTION_DECLARE_TERRITORIAL_WAR, opponent, false, false, false,
                nullptr, false);
        case WarTypes::IDEOLOGICAL_WAR:
            return IsDiplomaticActionValid(
                AI::INDEX_DIPLOACTION_DECLARE_IDEOLOGICAL_WAR, opponent, false, false, false,
                nullptr, false);
        case WarTypes::COLONIAL_WAR:
            return IsDiplomaticActionValid(
                AI::INDEX_DIPLOACTION_DECLARE_COLONIAL_WAR, opponent, false, false, false,
                nullptr, false);
        default:
            return false;
    }
}

// Linux XP2 RVA 0x2aa6fd0
bool Diplomacy::AreTeamsFriendly(PlayerTypes otherPlayer) const {
    if (!Manager::Get().IsValid(otherPlayer)) return false;

    const TeamTypes eDeclaringTeam = m_pPlayer->GetTeam();
    const TeamTypes eRecipientTeam = Context::Globals::GetPlayer(otherPlayer).GetTeam();
    if (eDeclaringTeam == TeamTypes(-1) || eRecipientTeam == TeamTypes(-1)) {
        return HasDeclaredFriendship(otherPlayer) || HasAllied(otherPlayer) || HasPermanentAlliance(otherPlayer);
    }

    for (auto* const pDeclarePlayer : Context::Globals::GetPlayerManager().GetAlive()) {
        if (pDeclarePlayer->GetTeam() == eDeclaringTeam) {
            for (auto* const pRecipientPlayer : Context::Globals::GetPlayerManager().GetAlive()) {
                if (pDeclarePlayer->GetID() == pRecipientPlayer->GetID()) continue;
                if (pRecipientPlayer->GetTeam() == eRecipientTeam) {
                    if (pDeclarePlayer->GetDiplomacy().HasDeclaredFriendship(pRecipientPlayer->GetID()))
                        return true;
                    if (pDeclarePlayer->GetDiplomacy().HasAllied(pRecipientPlayer->GetID()))
                        return true;
                    if (pDeclarePlayer->GetDiplomacy().HasPermanentAlliance(pRecipientPlayer->GetID()))
                        return true;
                }
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x2aa4de0
void Diplomacy::DeclareWarOn(PlayerTypes eRecipient, WarTypes warType,
                             bool overrideChecks, bool assumeDenouncement,
                             bool bIsJointWar) {
    if (eRecipient == PlayerTypes::NO_PLAYER) return;

    const TeamTypes eDeclaringTeam = m_pPlayer->GetTeam();
    const TeamTypes eRecipientTeam = Context::Globals::GetPlayer(eRecipient).GetTeam();
    if (!overrideChecks &&
        !CanDeclareWarOn(eRecipient, warType, assumeDenouncement, false, -1, nullptr)) {
        return;
    }

    if (eDeclaringTeam == TeamTypes(-1) || eRecipientTeam == TeamTypes(-1)) {
        IndividualDeclareWarOn(eRecipient, warType, overrideChecks, bIsJointWar);
        return;
    }

    Game::DiplomaticRelations::Edit().LogTeamWarDeclaration(
        m_pPlayer.get(), eRecipientTeam, warType, true);
    for (Instance* const pDeclarePlayer : Context::Globals::GetPlayerManager().GetAlive()) {
        if (pDeclarePlayer->GetTeam() != eDeclaringTeam) continue;
        for (Instance* const pRecipientPlayer : Context::Globals::GetPlayerManager().GetAlive()) {
            if (pDeclarePlayer->GetID() == pRecipientPlayer->GetID()) continue;
            if (pRecipientPlayer->GetTeam() != eRecipientTeam) continue;
            pDeclarePlayer->EditDiplomacy().IndividualDeclareWarOn(
                pRecipientPlayer->GetID(), warType, true, bIsJointWar);
        }
    }
    Game::DiplomaticRelations::Edit().LogTeamWarDeclaration(
        m_pPlayer.get(), eRecipientTeam, warType, false);
}

// Linux XP2 RVA 0x2aa6610
void Diplomacy::MakePeaceWith(PlayerTypes recipient, bool overrideChecks) {
    const TeamTypes eDeclaringTeam = m_pPlayer->GetTeam();
    const TeamTypes eRecipientTeam = Context::Globals::GetPlayer(recipient).GetTeam();
    if (eDeclaringTeam == TeamTypes(-1) || eRecipientTeam == TeamTypes(-1)) {
        IndividualMakePeaceWith(recipient, overrideChecks);
        return;
    }

    if (!overrideChecks && !CanMakePeaceWith(recipient, false, nullptr)) return;
    for (auto* const pDeclarePlayer : Context::Globals::GetPlayerManager().GetAlive()) {
        if (pDeclarePlayer->GetTeam() != eDeclaringTeam) continue;
        for (auto* const pRecipientPlayer : Context::Globals::GetPlayerManager().GetAlive()) {
            if (pDeclarePlayer->GetID() == pRecipientPlayer->GetID()) continue;
            if (pRecipientPlayer->GetTeam() != eRecipientTeam) continue;
            pDeclarePlayer->EditDiplomacy().IndividualMakePeaceWith(pRecipientPlayer->GetID(),
                                                                   true);
        }
    }
}

// Linux XP2 RVA 0x2aa67b0
void Diplomacy::IndividualMakePeaceWith(PlayerTypes eRecipient, bool isTeamPeace) {
    const bool bIgnoreTurnLimit = GetPlayer().GetInfluence().HasSuzerain() | isTeamPeace;
    if (!CanMakePeaceWith(eRecipient, bIgnoreTurnLimit, nullptr)) return;

    Instance& recipient = Context::Globals::GetPlayer(eRecipient);
    Game::DiplomaticRelations::Edit().SetAtWar(
        GetPlayer().GetID(), eRecipient, static_cast<WarTypes>(-1));

    if (recipient.GetInfluence().CanReceiveInfluence()) {
        recipient.EditInfluence().UnblockInfluenceFrom(GetPlayer().GetID());
    }

    ResetOccupiedCities(eRecipient);
    recipient.EditDiplomacy().ResetOccupiedCities(m_pPlayer->GetID());

    const int iWarWearinessDrop =
        -Context::Globals::GetParameters()->WAR_WEARINESS_DECAY_PEACE_DECLARED();
    ChangeWarWearinessFrom(eRecipient, iWarWearinessDrop, "We Made Peace");
    recipient.EditDiplomacy().ChangeWarWearinessFrom(
        GetPlayer().GetID(), iWarWearinessDrop, "They Made Peace");

    Context::Globals::GetGame()->GetSignals().OnPeaceDeclared.Dispatch(
        m_pPlayer.edit(), &recipient);

    Localization::String szMessage =
        Localization::Lookup("LOC_NOTIFICATION_MAKE_PEACE_MESSAGE");
    Localization::String szSummary =
        Localization::Lookup("LOC_NOTIFICATION_MAKE_PEACE_SUMMARY");
    szSummary << GetPlayer().GetName();
    szSummary << recipient.GetName();

    for (Instance* curPlayer : Context::Globals::GetPlayerManager().GetAlive()) {
        const PlayerTypes curPlayerID = curPlayer->GetID();
        if (curPlayerID != GetPlayer().GetID() && curPlayerID != eRecipient &&
            (!curPlayer->GetDiplomacy().HasMet(GetPlayer().GetID()) ||
             !curPlayer->GetDiplomacy().HasMet(eRecipient))) {
            continue;
        }

        Reporting::Notification::Type eType(0x492b0432u);
        if (!recipient.IsMajor() || !m_pPlayer->IsMajor()) {
            eType = Reporting::Notification::Type(0xab7dbb2eu);
        }
        Reporting::Notification::Send(curPlayerID, eType, szMessage, szSummary,
            Reporting::Value(0xf06a2af2u, static_cast<int>(GetPlayer().GetID())),
            Reporting::Value(0x876d1a64u, static_cast<int>(eRecipient)));
    }

    Reporting::Event::Send(Reporting::Event::Type(0x41d2c9c0u),
                          static_cast<int>(GetPlayer().GetID()), static_cast<int>(eRecipient));
}

// Linux XP2 RVA 0x2aa6ba0
bool Diplomacy::CanMakePeaceWith(PlayerTypes recipient, bool ignoreTurnLimit,
                                 Data::TypedVariantMap* results) const {
    const auto& actions = Definitions::GetDiplomaticActionDefinitions();
    const auto* action = actions.Find(0x209afa81u);
    const char* actionName = action ? action->GetName() : "";

    if (Context::Globals::GetParameters()->DIPLOMACY_WAR_LAST_FOREVER()) {
        if (results) {
            Localization::String reason = Localization::Lookup(
                "LOC_DIPLOMACY_ACTION_FAILURE_REASON_WAR_WITHOUT_END");
            reason << actionName;
            GameCore::Reporting::AddString(*results, 0xbd03bdd8u, reason);
        }
        return false;
    }

    int minimumTurns = Rules::Economic::Get().AdjustForGameSpeed(
        Context::Globals::GetParameters()->DIPLOMACY_WAR_MIN_TURNS(),
        GameSpeed_ScalingTypes::SCALING_HALF);
    if (ignoreTurnLimit) minimumTurns = 0;

    const auto& otherPlayer = Context::Globals::GetPlayer(recipient);
    if (!otherPlayer.IsMajor()) {
        const PlayerTypes suzerain = otherPlayer.GetInfluence().GetSuzerain();
        if (suzerain != PlayerTypes(-1) && m_pPlayer->IsAtWarWith(suzerain)) return false;
    }

    const int warChangedTurn = GetAtWarChangeTurn(recipient);
    if (warChangedTurn == -1) return true;
    if (Game::DiplomaticRelations::Get().GetWarType(m_pPlayer->GetID(), recipient) ==
        WarTypes::SUZERAIN_WAR) {
        return true;
    }

    const int currentTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    const bool allowed = GetAtWarChangeTurn(recipient) + minimumTurns <= currentTurn;
    if (!allowed && results) {
        Localization::String reason = Localization::Lookup(
            "LOC_DIPLOMACY_ACTION_FAILURE_REASON_WAR_TOO_RECENT");
        reason << actionName;
        reason << minimumTurns;
        reason << (minimumTurns - currentTurn + GetAtWarChangeTurn(recipient));
        GameCore::Reporting::AddString(*results, 0xbd03bdd8u, reason);
    }
    return allowed;
}

// Linux XP2 RVA 0x2aaaba0
bool Diplomacy::IsEnforcingBorders(PlayerTypes ePlayer) const {
    const auto& other = Context::Globals::GetPlayer(ePlayer);
    return !HasOpenBordersFrom(other.GetID()) && other.GetDiplomacy().CanEnforceBorders();
}

// Linux XP2 RVA 0x2aaae80
void Diplomacy::SetHasAllied(PlayerTypes ePlayer, AllianceTypes eNewValue) {
    m_pPlayer->GetTeam();
    Context::Globals::GetPlayer(ePlayer).GetTeam();
    IndividualSetHasAllied(ePlayer, eNewValue);
}

// Linux XP2 RVA 0x2aaaec0
void Diplomacy::IndividualSetHasAllied(PlayerTypes player, AllianceTypes newAlliance) {
    Instance* otherPlayer = Manager::EditInstance().EditValidPlayer(player);
    if (!otherPlayer) return;

    const AllianceTypes oldAlliance = GetAllianceType(player);
    if (oldAlliance == newAlliance) return;

    Game::DiplomaticRelations::Edit().SetIsAllied(GetPlayer().GetID(), player, newAlliance);
    if (!HasPermanentAlliance(player)) {
        if (newAlliance != AllianceTypes::NO_ALLIANCE &&
            oldAlliance == AllianceTypes::NO_ALLIANCE) {
            SetHasOpenBordersFrom(player, true);
            otherPlayer->EditDiplomacy().SetHasOpenBordersFrom(GetPlayer().GetID(), true);
        } else if (newAlliance == AllianceTypes::NO_ALLIANCE &&
                   oldAlliance != AllianceTypes::NO_ALLIANCE) {
            SetHasOpenBordersFrom(player, false);
            otherPlayer->EditDiplomacy().SetHasOpenBordersFrom(GetPlayer().GetID(), false);
        }
    }

    for (auto& city : EditPlayer().EditCities()) {
        Rules::Espionage::Get().DisplaceSpiesOnAlliance(&city, otherPlayer->GetID());
    }
    for (auto& city : otherPlayer->EditCities()) {
        Rules::Espionage::Get().DisplaceSpiesOnAlliance(&city, EditPlayer().GetID());
    }
    RecheckVisibilityOn(player);
}

// Linux XP2 RVA 0x2aac1c0
void Diplomacy::SetLastTurnOfferedDeal(PlayerTypes ePlayer, int iTurn) {
    if (unsigned(ePlayer) < 64) m_iOfferedDeal.edit()[static_cast<long>(ePlayer)] = iTurn;
}

// Linux XP2 RVA 0x2aa1af0
void Diplomacy::StartTradeRouteFrom(const CityID & origin, const CityID & destination) {
    if (origin.GetOwner() == GetPlayer().GetID()) RecheckVisibilityOn(destination.GetOwner());
}

// Linux XP2 RVA 0x2aa1b40
void Diplomacy::EndTradeRouteFrom(const Instance * fromPlyr, const Instance * toPlyr, CityID cityID, CityID destinationCityID, bool successfulCompletion) {
    if (fromPlyr->GetID() == GetPlayer().GetID()) RecheckVisibilityOn(toPlyr->GetID());
}

// Linux XP2 RVA 0x2aa1db0
void Diplomacy::OnPlayerTurnStart(const Instance * player) {
    if (m_pPlayer.get() != player) return;
    ProcessPromises();
    UpdateIncursionData();
}

// Linux XP2 RVA 0x2aa2070
void Diplomacy::OnNukeUsed(const Instance * aggressor, const PlotCoord & target, const WMDTypes eWMD) {
    if (IsAtWarWith(aggressor->GetID())) ++m_iNukesUsedAgainstYou.edit()[static_cast<long>(aggressor->GetID())];
}

// Linux XP2 RVA 0x2aab2d0
int Diplomacy::GetAlliancePointsWithPlayer(PlayerTypes otherPlayer) const {
    const auto& points = m_iAlliancePointsPerPlayer.get();
    return unsigned(otherPlayer) < points.size() ? points[unsigned(otherPlayer)] : 0;
}

// Linux XP2 RVA 0x2aab310
void Diplomacy::ChangeAlliancePointsWithPlayer(PlayerTypes otherPlayer, int xChange) {
    if (unsigned(otherPlayer) < m_iAlliancePointsPerPlayer.get().size())
        m_iAlliancePointsPerPlayer.edit()[unsigned(otherPlayer)] += xChange;
}

// Linux XP2 RVA 0x2ab1010
bool Diplomacy::IsBlockedEntry(UnitTypes eUnit) const {
    return m_abUnitsBlockedEntry.get()[static_cast<long>(eUnit)];
}

// Linux XP2 RVA 0x2ab1030
void Diplomacy::SetBlockedEntry(UnitTypes eUnit, bool bNewValue) {
    m_abUnitsBlockedEntry.edit()[static_cast<long>(eUnit)] = bNewValue;
    if (!bNewValue) return;

    for (auto* pkPlayer : Manager::GetInstance().GetAlive()) {
        if (pkPlayer->GetID() == GetPlayer().GetID()) continue;
        if (!pkPlayer->IsAlive()) continue;

        PlotCoord kExpelPlot;
        const bool bExpelledOne = pkPlayer->EditDiplomacy().ExpelFromTerritory(
            GetPlayer().GetID(), ExpelReason::POLICY_CHANGE, &kExpelPlot);
        if (bExpelledOne) {
            Localization::String szMessage, szSummary;
            szSummary = Localization::Lookup(
                "LOC_NOTIFICATION_ROCK_BANDS_PROHIBITED_SUMMARY");
            szSummary << GetPlayer().GetName();
            szMessage = Localization::Lookup(
                "LOC_NOTIFICATION_ROCK_BANDS_PROHIBITED_MESSAGE");
            szMessage << GetPlayer().GetName();
            Reporting::Notification::Send(
                pkPlayer->GetID(), Reporting::Notification::Type(0x90fa1800u), kExpelPlot,
                szMessage, szSummary);
        }
    }
}

// Linux XP2 RVA 0x242b0a0
void Diplomacy::ChangeBannedDiploActions(AI::DiplomaticActions eAction, int iChange) {
    m_aiBannedDiploActions.edit()[unsigned(eAction)] += iChange;
}

// Linux XP2 RVA 0x2aa72f0
bool Diplomacy::GetBannedDiploActions(AI::DiplomaticActions eAction) const {
    if (int(eAction) == -1) return false;
    const auto* action = Definitions::GetDiplomaticActionDefinitions().Find(unsigned(eAction));
    return action && m_aiBannedDiploActions.get()[action->GetCollectionIndex()] > 0;
}

// Linux XP2 RVA 0x2aacbf0
int Diplomacy::AdjustCityWarmongerBySize(int iWarmongerPoints, const City::Instance * pkCity) const {
    const int size = pkCity->GetPopulation();
    const int average = City::Manager::GetGameAverageCitySize();
    if (size < average) iWarmongerPoints -= int(unsigned(average - size) * unsigned(iWarmongerPoints)) / average;
    return iWarmongerPoints;
}

// Linux XP2 RVA 0x2aac7b0
int Diplomacy::ComputeCityWarmongerPoints(const City::Instance* city,
                                          PlayerTypes otherPlayer,
                                          WarTypes warType, bool raze) const {
    if (Context::Globals::GetPlayer(otherPlayer).IsFreeCities()) return 0;

    if (warType == WarTypes::NO_WAR) {
        warType = Game::DiplomaticRelations::Get().GetWarType(city->GetOwner(), otherPlayer);
        if (warType == WarTypes::NO_WAR) {
            if (!Context::Globals::GetPlayer(otherPlayer).IsMajor()) {
                int points = Context::Globals::GetParameters()
                    ->GRIEVANCES_ALL_PLAYERS_CITY_STATE_CONQUEST();
                if (raze) {
                    points = points * Context::Globals::GetParameters()
                        ->WARMONGER_RAZE_PENALTY_PERCENT() / 100;
                }
                return points;
            }
            warType = WarTypes::SURPRISE_WAR;
        }
    }

    const Definition::DiplomaticActionCollection& actions =
        Definitions::GetDiplomaticActionDefinitions();
    const uint formalWar = 0x1379da9eu;
    int iWarmongerPercent = 0;
    Definition::DiplomaticActionReference actionRef = nullptr;
    switch (warType) {
    case WarTypes::JOINT_WAR:
        actionRef = actions.Find(0x236dda8au);
        break;
    case WarTypes::SURPRISE_WAR:
        actionRef = actions.Find(0x1b4d9d8fu);
        break;
    case WarTypes::FORMAL_WAR:
        actionRef = actions.Find(formalWar);
        break;
    case WarTypes::HOLY_WAR:
        actionRef = actions.Find(0x254de4eau);
        break;
    case WarTypes::RECONQUEST_WAR:
        if (city->GetOriginalOwner() == GetPlayer().GetID())
            actionRef = actions.Find(0xb79338fau);
        else
            actionRef = actions.Find(formalWar);
        break;
    case WarTypes::LIBERATION_WAR:
        {
            const PlayerTypes originalOwner = city->GetOriginalOwner();
            if (city->GetOwner() == originalOwner && (HasDeclaredFriendship(originalOwner) || HasAllied(originalOwner)))
                actionRef = actions.Find(0x3d16f838u);
            else
                actionRef = actions.Find(formalWar);
        }
        break;
    case WarTypes::PROTECTORATE_WAR:
        actionRef = actions.Find(0x49ec28f1u);
        break;
    case WarTypes::COLONIAL_WAR:
        actionRef = actions.Find(0x79083542u);
        break;
    case WarTypes::TERRITORIAL_WAR:
        actionRef = actions.Find(0x8ae1da02u);
        break;
    case WarTypes::GOLDEN_AGE_WAR:
        actionRef = actions.Find(0x15b9a4dbu);
        break;
    case WarTypes::WAR_OF_RETRIBUTION:
        actionRef = actions.Find(0x01d50f1cu);
        break;
    case WarTypes::IDEOLOGICAL_WAR:
        actionRef = actions.Find(0x64219cd1u);
        break;
    case WarTypes::EMERGENCY_WAR: {
        ::Types::Vector<const Emergency::Instance*, ::Types::LinearAlloc::Default<1, 0>> emergencies;
        Emergency::Manager::Get().GetCurrentEmergencies(emergencies);
        bool emergencyParticipant = false;
        for (const Emergency::Instance* emergency : emergencies) {
            if (emergency->GetTarget() == otherPlayer &&
                emergency->ContainsPlayerID(GetPlayer().GetID())) {
                emergencyParticipant = true;
                break;
            }
        }
        if (!emergencyParticipant) {
            actionRef = actions.Find(formalWar);
            break;
        }
    }
        [[fallthrough]];
    case WarTypes::SUZERAIN_WAR:
    case WarTypes::DEFENSIVE_PACT:
        if (raze || city->GetOriginalOwner() != city->GetOwner()) actionRef = actions.Find(formalWar);
        break;
    default:
        break;
    }

    if (actionRef) {
        iWarmongerPercent = raze ? actionRef->GetRazeWarmongerPercent()
                                 : actionRef->GetCaptureWarmongerPercent();
    }
    const int percent = Context::Globals::GetParameters()->WARMONGER_CITY_PERCENT_OF_DOW();
    return AdjustCityWarmongerBySize(iWarmongerPercent * percent / 100, city);
}

// Linux XP2 RVA 0x2aad070
eastl::vector<PlayerTypes, eastl::allocator> Diplomacy::GetJointWarExperiencePartners(PlayerTypes eOpponent, int & iRange) const {
    eastl::vector<PlayerTypes, eastl::allocator> aReturnList;
    int iMultiplier;
    return GetJointWarPartners(eOpponent, iMultiplier, iRange);
}

// Linux XP2 RVA 0x2aad0d0
eastl::vector<PlayerTypes, eastl::allocator> Diplomacy::GetJointWarPartners(
    PlayerTypes eOpponent, int& iMultiplier, int& iRange) const {
    PlayerTypes eJointWarBuffPlayer = PlayerTypes::NO_PLAYER;
    eastl::vector<PlayerTypes, eastl::allocator> aPartners;
    Manager& kPlayerManager = Manager::GetInstance();
    if (!kPlayerManager.IsValid(eOpponent) || Context::Globals::GetPlayer(eOpponent).IsBarbarian())
        return aPartners;

    for (auto* const& kPlayer : kPlayerManager.GetAliveMajors()) {
        if (!kPlayer->GetDiplomacy().IsAtWarWith(eOpponent)) continue;
        if (kPlayer->GetDiplomacy().GetJointWarExperienceRange() <= 0 &&
            kPlayer->GetDiplomacy().GetJointWarPlunderMultiplier() <= 0) continue;

        eJointWarBuffPlayer = kPlayer->GetID();
        iMultiplier = kPlayer->GetDiplomacy().GetJointWarPlunderMultiplier();
        iRange = kPlayer->GetDiplomacy().GetJointWarExperienceRange();
    }

    if (eJointWarBuffPlayer == PlayerTypes::NO_PLAYER) return aPartners;
    for (auto* const& kPlayer : kPlayerManager.GetAliveMajors()) {
        if (kPlayer->GetID() == eJointWarBuffPlayer) {
            aPartners.push_back(kPlayer->GetID());
            continue;
        }
        if (kPlayer->GetDiplomacy().HasAllied(eJointWarBuffPlayer) &&
            kPlayer->GetDiplomacy().IsAtWarWith(eOpponent)) {
            aPartners.push_back(kPlayer->GetID());
        }
    }
    return aPartners;
}

// Linux XP2 RVA 0x2aad2d0
eastl::vector<PlayerTypes, eastl::allocator> Diplomacy::GetJointWarPlunderPartners(PlayerTypes eOpponent, int & iMultiplier) const {
    eastl::vector<PlayerTypes, eastl::allocator> aReturnList;
    int iRange;
    return GetJointWarPartners(eOpponent, iMultiplier, iRange);
}

// Linux XP2 RVA 0x2aaf400
void Diplomacy::AddDiplomaticYieldModifier(DiplomaticYieldSources eSource, int iTurnsActive, YieldTypes eYield, int iYieldModifier, bool bStackWithOtherDiploYieldModifiers) {
    const DiplomaticYieldModifier modifier{eSource, iTurnsActive, eYield, iYieldModifier, bStackWithOtherDiploYieldModifiers};
    m_aDiplomaticYieldModifiers.edit().push_back(modifier);
}

// Linux XP2 RVA 0x2aaf440
void Diplomacy::RemoveDiplomaticYieldModifier(
    GameCore::DiplomaticYieldSources source, int turnsActive, GameCore::YieldTypes yield,
    int yieldModifier, bool stackWithOtherModifiers) {
    eastl::vector<DiplomaticYieldModifier, eastl::allocator> tempList =
        m_aDiplomaticYieldModifiers.edit();
    m_aDiplomaticYieldModifiers.edit().clear();

    for (auto& modifier : tempList) {
        if (modifier.m_eSource != source || modifier.m_iTurnsActive != turnsActive ||
            modifier.m_eYieldType != yield || modifier.m_iYieldModifier != yieldModifier ||
            modifier.m_bStackWithOtherDiploYieldModifiers != stackWithOtherModifiers) {
            m_aDiplomaticYieldModifiers.edit().push_back(modifier);
        }
    }
}

// Linux XP2 RVA 0x2aaf2a0
int Diplomacy::GetCurrentDiplomaticYieldModifier(GameCore::YieldTypes yield) const {
    int maxModifier = 0;
    int stackedModifier = 0;
    for (const auto& modifier : m_aDiplomaticYieldModifiers.get()) {
        if (modifier.m_eYieldType != yield) continue;

        const int currentTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
        int lastTurn = 0;
        switch (modifier.m_eSource) {
        case DiplomaticYieldSources::LIBERATION:
            lastTurn = m_iTurnLastCityLiberated.get();
            if (lastTurn <= 0) continue;
            break;
        case DiplomaticYieldSources::WAR_DECLARATION_INITIATED:
            lastTurn = m_iTurnLastWarInitiated.get();
            if (lastTurn <= 0) continue;
            break;
        case DiplomaticYieldSources::WAR_DECLARATION_RECEIVED:
            lastTurn = m_iTurnLastWarReceived.get();
            if (lastTurn <= 0) continue;
            break;
        case DiplomaticYieldSources::SURPRISE_WAR_INITIATED:
            lastTurn = m_iTurnLastSurpriseWarInitiated.get();
            if (lastTurn <= 0) continue;
            break;
        case DiplomaticYieldSources::LIBERATION_WAR_INITIATED:
            lastTurn = m_iTurnLastLiberationWarInitiated.get();
            if (lastTurn <= 0) continue;
            break;
        case DiplomaticYieldSources::TERRITORIAL_EXPANSION_WAR_INITIATED:
            lastTurn = m_iTurnLastTerritorialWarInitiated.get();
            if (lastTurn <= 0) continue;
            break;
        case DiplomaticYieldSources::CITY_CAPTURED:
            lastTurn = m_iTurnLastCityCaptured.get();
            if (lastTurn <= 0) continue;
            break;
        case DiplomaticYieldSources::PROTECTORATE_WAR_INITIATED:
            lastTurn = m_iTurnLastProtectorateWarInitiated.get();
            if (lastTurn <= 0) continue;
            break;
        default:
            continue;
        }

        if (lastTurn + modifier.m_iTurnsActive < currentTurn) continue;
        if (modifier.m_bStackWithOtherDiploYieldModifiers) {
            stackedModifier += modifier.m_iYieldModifier;
        } else if (modifier.m_iYieldModifier > maxModifier) {
            maxModifier = modifier.m_iYieldModifier;
        }
    }
    return stackedModifier + maxModifier;
}

// Linux XP2 RVA 0x2aafb80
int Diplomacy::GetYieldPerEmbassy(YieldTypes eYield) const {
    if (int(eYield) == -1) return 0;
    const auto* yield = Definitions::GetYieldDefinitions().Find(unsigned(eYield));
    const int index = yield->GetCollectionIndex();
    return m_aYieldPerEmbassy.get()[index];
}

// Linux XP2 RVA 0x2aaf9f0
int Diplomacy::GetYieldPerDelegation(YieldTypes eYield) const {
    if (int(eYield) == -1) return 0;
    const auto* yield = Definitions::GetYieldDefinitions().Find(unsigned(eYield));
    const int index = yield->GetCollectionIndex();
    return m_aYieldPerDelegation.get()[index];
}

// Linux XP2 RVA 0x2aa4c10
bool Diplomacy::IsAtWarWithHumans() const {
    for (const auto* player : Manager::GetInstance().GetAlive())
        if (player->GetID() != GetPlayer().GetID() && player->IsHuman() && IsAtWarWith(player->GetID())) return true;
    return false;
}

// Linux XP2 RVA 0x2aa4cb0
bool Diplomacy::IsAtWarWithAnyMajorCiv() const {
    for (const auto* player : Manager::GetInstance().GetAliveMajors())
        if (player->GetID() != GetPlayer().GetID() && IsAtWarWith(player->GetID())) return true;
    return false;
}

// Linux XP2 RVA 0x2aa4d40
int Diplomacy::NumMajorCivWars() const {
    int count = 0;
    for (const auto* player : Manager::GetInstance().GetAliveMajors())
        if (player->GetID() != GetPlayer().GetID() && IsAtWarWith(player->GetID())) ++count;
    return count;
}

// Linux XP2 RVA 0x2aace80
int Diplomacy::GetNumPlayersMet() const {
    int count = 0;
    for (const auto* player : Manager::GetInstance().GetAlive())
        if (player->GetID() != GetPlayer().GetID() && HasMet(player->GetID()) && !player->IsBarbarian()) ++count;
    return count;
}

// Linux XP2 RVA 0x2aacf30
int Diplomacy::GetNumMajorsMet() const {
    int count = 0;
    for (const auto* player : Manager::GetInstance().GetAliveMajors())
        if (player->GetID() != GetPlayer().GetID() && HasMet(player->GetID())) ++count;
    return count;
}

// Linux XP2 RVA 0x2aacfd0
int Diplomacy::GetNumMinorsMet() const {
    int count = 0;
    for (const auto* player : Manager::GetInstance().GetWasEverAliveMinors())
        if (player->GetID() != GetPlayer().GetID() && HasMet(player->GetID())) ++count;
    return count;
}

// Linux XP2 RVA 0x2aa8840
PlayerTypes Diplomacy::GetPlayerWithAllianceType(AllianceTypes eAlliance) const {
    const auto self = m_pPlayer->GetID();
    const auto& ids = Manager::GetInstance().GetAliveMajorIDs();
    const auto begin = ids.begin();
    const auto end = ids.end();
    for (auto it = begin; it != end; ++it)
        if (*it != self && Game::DiplomaticRelations::Get().GetAllianceType(self, *it) == eAlliance) return *it;
    return PlayerTypes::NO_PLAYER;
}

// Linux XP2 RVA 0x2aab1c0
int Diplomacy::GetNumAlliances() const {
    const auto self = m_pPlayer->GetID();
    int count = 0;
    const auto& ids = Manager::GetInstance().GetAliveMajorIDs();
    const auto begin = ids.begin();
    const auto end = ids.end();
    for (auto it = begin; it != end; ++it)
        if (*it != self && int(Game::DiplomaticRelations::Get().GetAllianceType(self, *it)) != -1) ++count;
    return count;
}

// Linux XP2 RVA 0x2aab950
FixedPoint Diplomacy::GetEnvoyPointsBonusFromAlliances() const {
    const auto ally = GetPlayerWithAllianceType(Types::GetIndex(AllianceTypes(0x5ede01e0u)));
    if (ally == PlayerTypes::NO_PLAYER || !m_AllianceEnvoysMultiplier.get()) return FixedPoint(0);
    const FixedPoint multiplier(m_AllianceEnvoysMultiplier.get());
    return FixedPoint(Context::Globals::GetPlayer(ally).GetInfluence().CountTributaries()) * multiplier;
}

// Linux XP2 RVA 0x2aad3b0
int Diplomacy::GetNumGossipReports(PlayerTypes ePlayer, GossipTypes eGossipType) const {
    const auto& reports = m_GossipReportMap.get();
    const auto row = reports.find(ePlayer);
    if (row == reports.end()) return 0;
    const auto entry = row->second.find(eGossipType);
    return entry == row->second.end() ? 0 : int(entry->second);
}

// Linux XP2 RVA 0x2aa9f10
void Diplomacy::SetHasMet(PlayerTypes ePlayer) {
    if (GetPlayer().IsMajor() && Context::Globals::GetPlayer(ePlayer).IsMajor()) {
        const auto& aReports = m_GossipReportMap.get();
        const auto iter = aReports.find(ePlayer);
        if (iter == aReports.end()) {
            const eastl::vector_map<GossipTypes, unsigned> empty;
            m_GossipReportMap.edit()[ePlayer] = empty;
        }
    }
    RecheckVisibilityOn(ePlayer);
    Game::DiplomaticRelations::Edit().SetHasMet(GetPlayer().GetID(), ePlayer);
}

// Linux XP2 RVA 0x2aafcc0
void Diplomacy::ChangeYieldPerEmbassy(int iAmount, YieldTypes eYield) {
    if (int(eYield) == -1) return;
    const int index = Definitions::GetYieldDefinitions().Find(unsigned(eYield))->GetCollectionIndex();
    m_aYieldPerEmbassy.edit()[index] = iAmount;
}

// Linux XP2 RVA 0x2aafbd0
int Diplomacy::CalculateYieldPerEmbassy(YieldTypes eYield) const {
    if (int(eYield) == -1) return 0;
    const int index = Definitions::GetYieldDefinitions().Find(unsigned(eYield))->GetCollectionIndex();
    const int rate = GetYieldPerEmbassy(YieldTypes(index));
    if (rate <= 0) return 0;
    int count = 0;
    const auto& players = Manager::GetInstance().GetAliveMajors();
    const auto begin = players.begin();
    const auto end = players.end();
    for (auto it = begin; it != end; ++it)
        if ((*it)->GetID() != GetPlayer().GetID() && (*it)->GetDiplomacy().HasEmbassyAt(GetPlayer().GetID()))
            ++count;
    return count * rate;
}

// Linux XP2 RVA 0x2ab0f50
int Diplomacy::CalculateFavorPerEmbassy() const {
    const int rate = GetFavorPerEmbassy();
    if (rate <= 0) return 0;
    int count = 0;
    const auto& players = Manager::GetInstance().GetAliveMajors();
    const auto begin = players.begin();
    const auto end = players.end();
    for (auto it = begin; it != end; ++it)
        if ((*it)->GetID() != GetPlayer().GetID() && (*it)->GetDiplomacy().HasEmbassyAt(GetPlayer().GetID()))
            ++count;
    return count * rate;
}

// Linux XP2 RVA 0x2aafb30
void Diplomacy::ChangeYieldPerDelegation(int iAmount, YieldTypes eYield) {
    if (int(eYield) == -1) return;
    const int index = Definitions::GetYieldDefinitions().Find(unsigned(eYield))->GetCollectionIndex();
    m_aYieldPerDelegation.edit()[index] = iAmount;
}

// Linux XP2 RVA 0x2aafa40
int Diplomacy::CalculateYieldPerDelegation(YieldTypes eYield) const {
    if (int(eYield) == -1) return 0;
    const int index = Definitions::GetYieldDefinitions().Find(unsigned(eYield))->GetCollectionIndex();
    const int rate = GetYieldPerDelegation(YieldTypes(index));
    if (rate <= 0) return 0;
    int count = 0;
    const auto& players = Manager::GetInstance().GetAliveMajors();
    const auto begin = players.begin();
    const auto end = players.end();
    for (auto it = begin; it != end; ++it)
        if ((*it)->GetID() != GetPlayer().GetID() && (*it)->GetDiplomacy().HasDelegationAt(GetPlayer().GetID()))
            ++count;
    return count * rate;
}

// Linux XP2 RVA 0x2ab0e90
int Diplomacy::CalculateFavorPerDelegation() const {
    const int rate = GetFavorPerDelegation();
    if (rate <= 0) return 0;
    int count = 0;
    const auto& players = Manager::GetInstance().GetAliveMajors();
    const auto begin = players.begin();
    const auto end = players.end();
    for (auto it = begin; it != end; ++it)
        if ((*it)->GetID() != GetPlayer().GetID() && (*it)->GetDiplomacy().HasDelegationAt(GetPlayer().GetID()))
            ++count;
    return count * rate;
}

// Linux XP2 RVA 0x2aa2b80
void Diplomacy::Uninitialize() {
    m_syncArchive.SetID(UINT32_MAX);
    m_playerMetHandle.Unsubscribe();
    m_playerDestroyedHandle.Unsubscribe();
    m_startTradeRouteHandle.Unsubscribe();
    m_endTradeRoutedHandle.Unsubscribe();
    m_techResearchedHandle.Unsubscribe();
    m_civicCulturevatedHandle.Unsubscribe();
    m_playerTurnStartedHandle.Unsubscribe();
    m_cityBuiltHandle.Unsubscribe();
    m_nukeUsedHandle.Unsubscribe();
    m_cityOccupiedHandle.Unsubscribe();
    m_lastCityOccupiedHandle.Unsubscribe();
    m_cityLiberatedHandle.Unsubscribe();
    m_cityCededHandle.Unsubscribe();
    m_cityRazedHandle.Unsubscribe();
    m_cityReturnedHandle.Unsubscribe();
    m_playerConnectedHandle.Unsubscribe();
    m_blackboard.edit().Uninitialize();
}

// Linux XP2 RVA 0x2aa2e80
void Diplomacy::DoWarWearinessDecay() {
    const auto& others = Manager::GetInstance().GetAliveMajors();
    const auto begin = others.begin();
    const auto end = others.end();
    for (auto it = begin; it != end; ++it) {
        if (!HasMet((*it)->GetID()) || GetWarWearinessFrom((*it)->GetID()) <= 0) continue;
        const bool war = IsAtWarWith((*it)->GetID());
        const auto id = (*it)->GetID();
        const auto* parameters = Context::Globals::GetParameters();
        if (war)
            ChangeWarWearinessFrom(id, static_cast<int>(0u - parameters->WAR_WEARINESS_DECAY_TURN_AT_WAR()), "At War Decay");
        else
            ChangeWarWearinessFrom(id, static_cast<int>(0u - parameters->WAR_WEARINESS_DECAY_TURN_AT_PEACE()), "At Peace Decay");
    }
}

// Linux XP2 RVA 0x2aaa920
void Diplomacy::SetCanEnforceBorders(bool value) {
    if (!(m_bCanEnforceBorders != value)) return;
    m_bCanEnforceBorders = value;
    for (auto* pkPlayer : Manager::GetInstance().GetAlive()) {
        const auto id = pkPlayer->GetID();
        if (id == GetPlayer().GetID() || !pkPlayer->IsAlive()) continue;
        PlotCoord kExpelPlot;
        const bool bExpelledOne = pkPlayer->EditDiplomacy().ExpelFromTerritory(
            GetPlayer().GetID(), ExpelReason::BORDER_CLOSED, &kExpelPlot);
        if (bExpelledOne) {
            Localization::String szMessage, szSummary;
            szSummary = static_cast<const Localization::String&>(Localization::Lookup("LOC_NOTIFICATION_BORDERS_NOW_ENFORCED_SUMMARY"));
            szSummary << GetPlayer().GetName();
            szMessage = static_cast<const Localization::String&>(Localization::Lookup("LOC_NOTIFICATION_BORDERS_NOW_ENFORCED_MESSAGE"));
            szMessage << GetPlayer().GetName();
            Reporting::Notification::Send(pkPlayer->GetID(), Reporting::Notification::Type(0x84ad28f0u), kExpelPlot, szMessage, szSummary);
        }
    }
    Reporting::Event::Send(Reporting::Event::Type(0x52e2805cu), static_cast<int>(GetPlayer().GetID()), !value);
}

// Linux XP2 RVA 0x2aaa300
bool Diplomacy::ExpelFromTerritory(PlayerTypes territoryOwner, ExpelReason eReason,
                                   PlotCoord * pkExpelPlot) {
    if (eReason != ExpelReason::WAR_DECLARED &&
        eReason != ExpelReason::PEACE_DECLARED &&
        eReason != ExpelReason::POLICY_CHANGE &&
        (HasOpenBordersFrom(territoryOwner) || IsAtWarWith(territoryOwner)))
        return false;

    bool bExpelledOneUnit = false;
    std::function<bool(const Map::Plot::Instance *, const Unit::Instance *,
                       const Definition::Unit *)> pFunc =
        // Linux XP2 RVA 0x2ab17a0
        [territoryOwner, eReason](const Map::Plot::Instance * plot,
                                  const Unit::Instance * unit,
                                  const Definition::Unit * definition) {
            bool bCanEnterTerritory = false;
            if (plot->GetOwner() == territoryOwner) {
                bCanEnterTerritory = true;
                if (definition &&
                    (definition->IsSpy() || definition->IsMakeTradeRoute() ||
                     unit->GetMovementModifiers().IsEnterForeignLands() ||
                     eReason == ExpelReason::POLICY_CHANGE))
                    bCanEnterTerritory = false;
            }
            return bCanEnterTerritory;
        };

    for (auto & unit : EditPlayer().EditUnits()) {
        if (!unit.GetPlot()) continue;
        if (unit.GetPlot()->GetOwner() != territoryOwner) continue;

        PlotCoord alternateLocation;
        const auto result = Unit::Placement::IsValidLocation(
            unit.GetFormation(), unit.GetLocation(), 0x10, &alternateLocation,
            0x7fffffff, pFunc);
        if (result != 2) continue;

        Unit::Placement::Set(unit.EditFormation(), alternateLocation, 1, 0);
        if (pkExpelPlot) *pkExpelPlot = alternateLocation;
        Unit::Operations::Manager::Edit().Clear(&unit);
        bExpelledOneUnit = true;
        Unit::Operations::Manager::Edit().SetActivityType(
            &unit, UnitActivityTypes::ACTIVITY_AWAKE);
    }
    return bExpelledOneUnit;
}

// Linux XP2 RVA 0x2aaa5e0
bool Diplomacy::ExpelForeignUnitsFromTerritory(ExpelReason reason) {
    bool bExpelledOne = false;
    if (CanEnforceBorders()) {
        for (auto* pkPlayer : Manager::GetInstance().GetAlive()) {
            if (pkPlayer->GetID() == GetPlayer().GetID()) continue;
            if (!pkPlayer->IsAlive()) continue;
            if (pkPlayer->GetDiplomacy().HasOpenBordersFrom(GetPlayer().GetID())) continue;
            PlotCoord kExpelPlot;
            bExpelledOne = pkPlayer->EditDiplomacy().ExpelFromTerritory(
                GetPlayer().GetID(), reason, &kExpelPlot);
        }
    }
    return bExpelledOne;
}

// Linux XP2 RVA 0x2aaa710
bool Diplomacy::ExpelFromTile(ExpelReason eReason, const PlotCoord kFromPlot,
                              PlotCoord * pkFirstExpelPlot) {
    bool bExpelledOneUnit = false;
    const Map::Instance & kMap = Map::GetInstance();
    Map::ComponentIDFixedVector aPlotUnits = kMap.GetUnits().GetUnits(kFromPlot);
    const PlayerTypes ePlayer = GetPlayer().GetID();
    Units & kPlayerUnits = EditPlayer().EditUnits();

    for (ComponentID kUnitID : aPlotUnits) {
        if (kUnitID.GetPlayer() != ePlayer) continue;
        Unit::Instance * pkUnit = kPlayerUnits.Find(kUnitID.GetID());
        if (!pkUnit) continue;

        PlotCoord alternateLocation;
        if (Unit::Placement::IsValidLocation(
                pkUnit->GetFormation(), pkUnit->GetLocation(), 0x10, &alternateLocation,
                0x7fffffff, std::function<bool(const Map::Plot::Instance *,
                                               const Unit::Instance *,
                                               const Definition::Unit *)>()) != 2)
            continue;

        Unit::Placement::Set(pkUnit->EditFormation(), alternateLocation, 1, 0);
        if (pkFirstExpelPlot && !bExpelledOneUnit)
            *pkFirstExpelPlot = alternateLocation;
        bExpelledOneUnit = true;
    }
    return bExpelledOneUnit;
}

// Linux XP2 RVA 0x2aa7340
bool Diplomacy::GetBannedDiploActionsSpecificCivilizations(
    AI::DiplomaticActions action, CivilizationTypes civilization) const {
    if (action == AI::DiplomaticActions(-1)) return false;
    const auto* actionDefinition = Definitions::GetDiplomaticActionDefinitions().Find(
        static_cast<unsigned>(action));
    if (!actionDefinition) return false;
    const auto* civilizationDefinition = Definitions::GetCivilizationDefinitions().Find(
        static_cast<unsigned>(civilization));
    if (!civilizationDefinition) return false;
    for (const auto& ban : m_aBannedDiploActionsSpecificCivilizations.get()) {
        if (static_cast<unsigned>(ban.m_eDiploAction) == actionDefinition->GetCollectionIndex() &&
            static_cast<unsigned>(ban.m_eCivilization) == civilizationDefinition->GetCollectionIndex())
            return true;
    }
    return false;
}

// Linux XP2 RVA 0x2aa87c0
int Diplomacy::GetAllianceTurnsUntilEnd(PlayerTypes otherPlayer) const {
    const int currentTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    const int allianceLimit = Rules::Economic::Get().AdjustForGameSpeed(
        Context::Globals::GetParameters()->DIPLOMACY_ALLIANCE_TIME_LIMIT(),
        GameSpeed_ScalingTypes::SCALING_HALF);
    const int declaredTurn = Game::DiplomaticRelations::Get().GetDeclaredAllianceTurn(
        GetPlayer().GetID(), otherPlayer);
    return allianceLimit - currentTurn + declaredTurn;
}

// Linux XP2 RVA 0x2aa88e0
bool Diplomacy::IsPromiseMade(PlayerTypes otherPlayer, PromiseTypes promiseType,
                              int* outTurnPromiseMade, bool* outIsPromiseBroken,
                              bool* outIsPromiseSkipped) const {
    auto promisesItr = m_PromisesMadeMap.get().find(otherPlayer);
    if (promisesItr != m_PromisesMadeMap.get().end()) {
        auto* promise = promisesItr->second.find(promiseType);
        if (promise && promise != promisesItr->second.end()) {
            if (outTurnPromiseMade) *outTurnPromiseMade = promise->second.m_TurnMade;
            if (outIsPromiseBroken) *outIsPromiseBroken = promise->second.m_bPromiseBroken;
            if (outIsPromiseSkipped) *outIsPromiseSkipped = promise->second.m_bPromiseSkipped;
            return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2aa8aa0
bool Diplomacy::GetLastPromiseMade(PlayerTypes otherPlayer, PromiseTypes promiseType,
                                   int* outTurnPromiseMade,
                                   bool* outIsPromiseBroken) const {
    auto promisesItr = m_LastPromisesMadeMap.get().find(otherPlayer);
    if (promisesItr != m_LastPromisesMadeMap.get().end()) {
        auto* promise = promisesItr->second.find(promiseType);
        if (promise && promise != promisesItr->second.end()) {
            if (!promise->second.m_bPromiseSkipped) {
                if (outTurnPromiseMade) *outTurnPromiseMade = promise->second.m_TurnMade;
                if (outIsPromiseBroken) *outIsPromiseBroken = promise->second.m_bPromiseBroken;
                return true;
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x2aad7a0
DynamicBonusList Diplomacy::GetDynamicVisibility(DiplomaticVisibilitySources source) const {
    DynamicBonusList result;
    const auto& additions = m_aDynamicBonuses.get();
    for (auto addition = additions.begin(); addition != additions.end(); ++addition) {
        if (addition->m_eSource == source) result.push_back(*addition);
    }
    return result;
}

// Linux XP2 RVA 0x2aad560
bool Diplomacy::IsVisibilitySourceActive(PlayerTypes player,
                                         DiplomaticVisibilitySources source) const {
    const auto& kSources = Definitions::GetDiplomaticVisibilitySourceDefinitions();
    const auto* kSource = kSources.At(static_cast<unsigned>(source));
    if (kSource->GetPrereqTechReference()) {
        DynamicBonusList kList = GetDynamicVisibility(source);
        if (kList.size() != 0) return true;
    } else if (kSource->IsTrader()) {
        if (GameCore::Trade::Manager::Get().CountOutgoingRoutesTo(GetPlayer().GetID(), player) > 0)
            return true;
    } else if (kSource->IsDelegate()) {
        if (HasDelegationAt(player) || HasEmbassyAt(player)) return true;
    } else if (kSource->GetTraitReference()) {
        DynamicBonusList kList = GetDynamicVisibility(source);
        if (kList.size() != 0) return true;
    } else if (kSource->IsAlly()) {
        if (HasAllied(player)) return true;
    } else if (kSource->IsSpy()) {
        if (kSource->GetLevelRequired() == 0) {
            if (Context::Globals::GetPlayer(m_pPlayer->GetID()).GetEspionage().GetSpyingOnLevel(player) > 0)
                return true;
        } else {
            if (Context::Globals::GetPlayer(m_pPlayer->GetID()).GetEspionage().GetSpyingOnLevel(player) >=
                kSource->GetLevelRequired()) return true;
        }
    } else if (kSource->GetGreatPersonIndividualReference()) {
        DynamicBonusList kList = GetDynamicVisibility(source);
        if (kList.size() != 0) return true;
    }

    const auto& kSourcesXP1 = Definitions::GetDiplomaticVisibilitySource_XP1Definitions();
    const auto* kSourceXP1 = kSourcesXP1.Find(kSource->GetTypeHash());
    if (kSourceXP1 && kSourceXP1->GetTradePostTraitReference()) {
        DynamicBonusList kList = GetDynamicVisibility(source);
        if (kList.size() != 0) {
            if (GetPlayer().GetTrade().HasTradingPostInOpponentCity(player, false)) return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2aa63e0
void Diplomacy::RecheckVisibilityOn(PlayerTypes player) {
    if (Context::Globals::GetPlayer(player).GetLevel() !=
        CivilizationLevelTypes::CIVILIZATION_LEVEL_FULL_CIV) {
        return;
    }

    const auto& sources = Definitions::GetDiplomaticVisibilitySourceDefinitions();
    const auto& sourcesXP1 = Definitions::GetDiplomaticVisibilitySource_XP1Definitions();
    int visibility = 0;
    DiplomaticVisibilitySources visibilitySource =
        DiplomaticVisibilitySources::NO_DIPLO_VISIBILITY_SOURCE;

    for (auto* const& source : sources) {
        const auto visibilityType = static_cast<DiplomaticVisibilitySources>(
            source->GetCollectionIndex());

        if (IsVisibilitySourceActive(player, visibilityType)) {
            const auto* definitionXP1 = sourcesXP1.Find(source->GetTypeHash());
            if (source->GetPrereqTechReference() || source->GetTraitReference() ||
                source->GetGreatPersonIndividualReference() ||
                (definitionXP1 && definitionXP1->GetTradePostTraitReference())) {
                DynamicBonusList additions = GetDynamicVisibility(visibilityType);
                if (additions.size() != 0) {
                    visibility += additions[0].m_iAmount;
                    visibilitySource = visibilityType;
                }
            } else {
                ++visibility;
                visibilitySource = visibilityType;
            }
        }
    }

    SetVisibilityOn(player, static_cast<DiplomaticVisibilityTypes>(visibility));
    SetVisibilitySource(player, static_cast<int>(visibilitySource));
}

// Linux XP2 RVA 0x2aad820
void Diplomacy::RecheckVisibilityOnAll() {
    const auto& players = Context::Globals::GetPlayerManager().GetAliveIDs();
    for (const auto player : players) RecheckVisibilityOn(player);
}

// Linux XP2 RVA 0x2aad880
void Diplomacy::RecordVisibilityLevels() {
    for (auto* pkPlayer : Manager::GetInstance().GetAliveMajors()) {
        PlayerTypes ePlayer = pkPlayer->GetID();
        if (ePlayer == GetPlayer().GetID()) continue;
        ePlayer = pkPlayer->GetID();
        if (!HasMet(ePlayer)) continue;

        Game::Gossip::TurnVisibility kTurnVis;
        kTurnVis.SetViewingPlayer(GetPlayer().GetID());
        kTurnVis.SetViewedPlayer(pkPlayer->GetID());
        kTurnVis.SetTurn(Context::Globals::GetGame()->GetCurrentGameTurn());
        kTurnVis.SetVisibility(GetVisibilityOn(ePlayer));
        kTurnVis.SetSource(GetVisibilitySource(ePlayer));
        Game::Gossip::Manager::Edit().AddTurnVisibility(kTurnVis);
    }
}

// Linux XP2 RVA 0x2aaebc0
int Diplomacy::GetCityWarWeariness(const City::Instance* city) const {
    int total = 0;
    for (const auto& allocation : m_aWarWearinessAllocations.get()) {
        if (allocation.m_cityID == city->GetID()) total += allocation.m_iAmenitiesLost;
    }
    return total;
}

// Linux XP2 RVA 0x2aaa550
int Diplomacy::GetTurnsSinceOpenBordersEnded(PlayerTypes otherPlayer) const {
    int turnsSince = 0;
    if (m_iOpenBordersFromCount.get().at(static_cast<size_t>(otherPlayer)) == 0) {
        if (m_iOpenBordersEndedTurn.get().at(static_cast<size_t>(otherPlayer)) >= 0) {
            turnsSince = Context::Globals::GetGame()->GetCurrentGameTurn() -
                         m_iOpenBordersEndedTurn.get().at(static_cast<size_t>(otherPlayer));
        } else {
            turnsSince = -1;
        }
    }
    return turnsSince;
}

// Linux XP2 RVA 0x2aab250
int Diplomacy::GetAllianceLevelWithPlayer(PlayerTypes otherPlayer) const {
    const int points = GetAlliancePointsWithPlayer(otherPlayer);
    const auto* parameters = Context::Globals::GetParameters();
    int level = points >= 0;
    const int levelTwo = Rules::Economic::Get().AdjustForGameSpeed(
        parameters->ALLIANCE_LEVEL_TWO_XP());
    level += points >= levelTwo;
    const int levelThree = Rules::Economic::Get().AdjustForGameSpeed(
        parameters->ALLIANCE_LEVEL_THREE_XP());
    level += points >= levelThree;
    return level;
}

// Linux XP2 RVA 0x2aab350
FixedPoint Diplomacy::GetScienceMultiplierFromAlliances() const {
    const AllianceTypes allianceIndex = Types::GetIndex(AllianceTypes::ALLIANCE_RESEARCH);
    const PlayerTypes otherplayer = GetPlayerWithAllianceType(allianceIndex);
    if (otherplayer != PlayerTypes(-1)) {
        int amountMultiplier = m_AllianceScienceMultiplier.get();
        if (amountMultiplier != 0) {
            const Instance* pkOtherPlayer = Manager::Get().GetValidPlayer(otherplayer);
            if (pkOtherPlayer) {
                const Techs& otherTech = pkOtherPlayer->GetTechs();
                const Techs& myTech = GetPlayer().GetTechs();
                if ((myTech.GetResearchingTech() != TechTypes(-1) &&
                     otherTech.HasTech(myTech.GetResearchingTech())) ||
                    otherTech.GetResearchingTech() == myTech.GetResearchingTech() ||
                    (otherTech.GetResearchingTech() != TechTypes(-1) &&
                     myTech.HasTech(otherTech.GetResearchingTech())))
                    return FixedPoint(amountMultiplier);
            }
        }
    }
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2aabc10
int Diplomacy::ComputeResearchAgreementTurns(PlayerTypes player, TechTypes technology) const {
    const auto& techs = Definitions::GetTechnologyDefinitions();
    const int iPercent = Context::Globals::GetParameters()
                             ->DIPLOMACY_RESEARCH_AGREEMENT_BEAKER_PERCENTAGE();
    FixedPoint xMyScience = m_pPlayer->GetTechs().GetScienceYield();
    FixedPoint xTheirScience = Context::Globals::GetPlayer(player).GetTechs().GetScienceYield();
    const auto* technologyDefinition = techs.At(static_cast<unsigned>(technology));
    int iBoostAmount = 0;
    for (const auto& boost : technologyDefinition->GetBoostCollectionReference()) {
        if (boost) iBoostAmount += Boost::Manager::GetBoostValue(boost);
    }

    FixedPoint xReturnValue(100);
    if (xMyScience + xTheirScience > FixedPoint(0)) {
        FixedPoint xDivisor = FixedPoint(iPercent) * (xMyScience + xTheirScience);
        xReturnValue = (FixedPoint(100) * FixedPoint(iBoostAmount)) / xDivisor;
    }
    return xReturnValue.AsInt();
}

// Linux XP2 RVA 0x2aab450
FixedPoint Diplomacy::GetTourismFromAlliances() const {
    const AllianceTypes allianceIndex = Types::GetIndex(AllianceTypes::ALLIANCE_CULTURAL);
    const PlayerTypes otherplayer = GetPlayerWithAllianceType(allianceIndex);
    if (otherplayer != PlayerTypes(-1)) {
        int amountMultiplier = m_AllianceTourismMultiplier.get();
        if (amountMultiplier != 0) {
            FixedPoint fpAmount(amountMultiplier);
            const FixedPoint amountMultiplierFraction = fpAmount / FixedPoint(100);
            const Instance* pkOtherPlayer = Manager::Get().GetValidPlayer(otherplayer);
            if (pkOtherPlayer) {
                const Cities& otherCities = pkOtherPlayer->GetCities();
                FixedPoint outputamount(0);
                for (const auto& city : otherCities) {
                    outputamount +=
                        FixedPoint(city.GetCulture().GetTourism()) * amountMultiplierFraction;
                }
                return outputamount;
            }
        }
    }
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2aab5b0
FixedPoint Diplomacy::GetCultureFromAlliances() const {
    const AllianceTypes allianceIndex = Types::GetIndex(AllianceTypes::ALLIANCE_CULTURAL);
    const PlayerTypes otherplayer = GetPlayerWithAllianceType(allianceIndex);
    if (otherplayer != PlayerTypes(-1)) {
        int amountMultiplier = m_AllianceCultureMultiplier.get();
        if (amountMultiplier != 0) {
            FixedPoint fpAmount(amountMultiplier);
            const FixedPoint amountMultiplierFraction = fpAmount / FixedPoint(100);
            const Instance* pkOtherPlayer = Manager::Get().GetValidPlayer(otherplayer);
            if (pkOtherPlayer) {
                const Cities& otherCities = pkOtherPlayer->GetCities();
                FixedPoint outputamount(0);
                for (const auto& city : otherCities) {
                    outputamount += FixedPoint(city.GetCulture().GetCultureYield()) *
                                    amountMultiplierFraction;
                }
                return outputamount;
            }
        }
    }
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2aab710
FixedPoint Diplomacy::GetFaithBonusFromAlliances() const {
    const AllianceTypes allianceIndex = Types::GetIndex(AllianceTypes::ALLIANCE_RELIGIOUS);
    const PlayerTypes otherplayer = GetPlayerWithAllianceType(allianceIndex);
    if (otherplayer != PlayerTypes(-1)) {
        int amountMultiplier = m_AllianceFaithPerCitizen.get();
        if (amountMultiplier != 0) {
            FixedPoint fpAmount(amountMultiplier);
            FixedPoint outputamount(0);
            Game::ReligionData* otherReligion =
                Context::Globals::GetPlayer(otherplayer).GetReligion().GetReligionCreated();
            if (otherReligion) {
                const Cities& myCities = GetPlayer().GetCities();
                for (const auto& playerCity : myCities) {
                    outputamount += FixedPoint(playerCity.GetReligion().GetNumFollowers(
                                         otherReligion->m_eReligion)) * fpAmount;
                }
            }
            return outputamount;
        }
    }
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2aab860
FixedPoint Diplomacy::GetReligiousPressureIncreaseFromAlliances(
    const City::Religion& cityReligion) const {
    const AllianceTypes allianceIndex = Types::GetIndex(AllianceTypes::ALLIANCE_RELIGIOUS);
    const PlayerTypes otherplayer = GetPlayerWithAllianceType(allianceIndex);
    if (otherplayer != PlayerTypes(-1)) {
        int amountMultiplier = m_AllianceReligiousPressureMultiplier.get();
        if (amountMultiplier != 0) {
            FixedPoint fpAmount(amountMultiplier);
            const FixedPoint amountMultiplierFraction = fpAmount / FixedPoint(100);
            FixedPoint outputamount(0);
            if (Context::Globals::GetPlayer(otherplayer).GetReligion().GetReligionCreated()) {
                if (cityReligion.GetNumFollowers(
                        Context::Globals::GetPlayer(otherplayer).GetReligion().GetReligionTypeCreated()) == 0)
                    outputamount += amountMultiplierFraction;
            }
            return outputamount;
        }
    }
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2aad330
void Diplomacy::SetVisibilityOn(PlayerTypes player, DiplomaticVisibilityTypes newVisibility) {
    if (newVisibility >= DiplomaticVisibilityTypes(5)) newVisibility = DiplomaticVisibilityTypes(4);
    if (m_diplomaticVisibility.get()[static_cast<size_t>(player)] == newVisibility) return;
    m_diplomaticVisibility.edit()[static_cast<size_t>(player)] = newVisibility;
    Reporting::Event::Send(Reporting::Event::Type(0x3b09d4beu), static_cast<int>(GetPlayer().GetID()), static_cast<int>(player));
}

// Linux XP2 RVA 0x2aa61d0
void Diplomacy::SetHasDelegationAt(PlayerTypes player, bool value) {
    m_bHasDelegation.edit()[static_cast<size_t>(player)] = value;
    if (value) {
        Context::Globals::GetGame()->GetSignals().OnDelegationEstablished.Dispatch(
            &Manager::GetInstance().GetPlayer(GetPlayer().GetID()), &Manager::GetInstance().GetPlayer(player));
    } else {
        Context::Globals::GetGame()->GetSignals().OnDelegationEnded.Dispatch(
            &Manager::GetInstance().GetPlayer(GetPlayer().GetID()), &Manager::GetInstance().GetPlayer(player));
    }
}

// Linux XP2 RVA 0x2aa7440
bool Diplomacy::IsOccupyingOriginalFriendCity(PlayerTypes player) const {
    const auto* recipient = &Context::Globals::GetPlayer(player);
    const auto& others = Context::Globals::GetGame()->GetPlayerManager().GetAliveMajors();
    auto other = others.begin();
    const auto othersEnd = others.end();
    for (; other != othersEnd; ++other) {
        if (recipient->GetDiplomacy().HasDeclaredFriendship((*other)->GetID()) ||
            recipient->GetDiplomacy().HasAllied((*other)->GetID())) {
            if (IsOccupyingOriginalCity((*other)->GetID())) return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2aa7510
bool Diplomacy::IsWarOnAlliedCityState(PlayerTypes player) const {
    const auto& recipient = Context::Globals::GetPlayer(player);
    const auto& minors = Context::Globals::GetGame()->GetPlayerManager().GetAliveMinors();
    auto minor = minors.begin();
    const auto minorsEnd = minors.end();
    for (; minor != minorsEnd; ++minor) {
        if ((*minor)->GetInfluence().GetSuzerain() == m_pPlayer->GetID() &&
            recipient.IsAtWarWith((*minor)->GetID())) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2aa75c0
int Diplomacy::GetEraLeadOver(PlayerTypes player) const {
    const auto& currentEras = Definitions::GetEraDefinitions();
    const auto* currentDefinition = currentEras.At(
        static_cast<unsigned>(GetPlayer().GetEras().GetEra()));
    const int currentChronology = currentDefinition->GetChronologyIndex();
    const auto& otherEras = Definitions::GetEraDefinitions();
    const auto* otherDefinition = otherEras.At(static_cast<unsigned>(
        Context::Globals::GetPlayer(player).GetEras().GetEra()));
    return currentChronology - otherDefinition->GetChronologyIndex();
}

// Linux XP2 RVA 0x2aa7640
bool Diplomacy::AreAdjacentEmpires(PlayerTypes ePlayer) const {
    const int adjacentRange =
        Context::Globals::GetParameters()->DIPLOMACY_ADJACENT_EMPIRE_RANGE();
    const int requiredCities =
        Context::Globals::GetParameters()->DIPLOMACY_ADJACENT_EMPIRE_CITIES_REQUIRED();
    const Instance& otherPlayer = Context::Globals::GetPlayer(ePlayer);
    const auto& cities = GetPlayer().GetCities();
    int adjacentCityCount = 0;

    auto city = cities.begin();
    const auto citiesEnd = cities.end();
    for (; city != citiesEnd; ++city) {
        const auto& currentCity = *city;
        const auto& otherCities = otherPlayer.GetCities();
        int nearbyCityCount = 0;
        auto otherCity = otherCities.begin();
        const auto otherCitiesEnd = otherCities.end();
        for (; otherCity != otherCitiesEnd; ++otherCity) {
            const auto& currentOtherCity = *otherCity;
            const int distance = Context::Globals::GetMap()->GetPlotDistance(
                currentCity.GetLocation(), currentOtherCity.GetLocation());
            if (distance <= adjacentRange) ++nearbyCityCount;
        }
        if (nearbyCityCount >= 1) ++adjacentCityCount;
    }
    return adjacentCityCount >= requiredCities;
}

// Linux XP2 RVA 0x2aa77e0
bool Diplomacy::HasGoldenAgeWithCommemorationType(CommemorationTypes commemoration) const {
    auto* const pkGame = Context::Globals::GetGame();
    if (pkGame != nullptr && Game::Eras::Get().HasGoldenAge(m_pPlayer->GetID())) {
        if (Game::Eras::Get().HasActiveCommemoration(m_pPlayer->GetID(), commemoration))
            return true;
    }
    return false;
}

// Linux XP2 RVA 0x2aacc20
bool Diplomacy::HasConqueredMinor() const {
    const auto& cities = GetPlayer().GetCities();
    auto city = cities.begin();
    const auto citiesEnd = cities.end();
    for (; city != citiesEnd; ++city) {
        const auto& currentCity = *city;
        if (currentCity.GetOwner() == currentCity.GetOriginalOwner()) continue;
        if (Context::Globals::GetPlayer(currentCity.GetOriginalOwner()).IsMajor()) continue;
        if (Context::Globals::GetPlayer(currentCity.GetOriginalOwner()).IsBarbarian()) continue;
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2aacd00
bool Diplomacy::HasActiveDOWOnMinor() const {
    const auto& players = Manager::GetInstance().GetAlive();
    auto player = players.begin();
    const auto playersEnd = players.end();
    for (; player != playersEnd; ++player) {
        const auto* other = *player;
        if (other->GetID() == GetPlayer().GetID()) continue;
        if (!IsAtWarWith(other->GetID())) continue;
        if (other->IsBarbarian()) continue;
        if (other->IsMajor()) continue;
        if (other->IsFreeCities()) continue;
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2aaba30
PlayerTypes Diplomacy::IsFightingJointWarAgainst(PlayerTypes target) const {
    const auto& players = Manager::GetInstance().GetAlive();
    auto player = players.begin();
    const auto playersEnd = players.end();
    for (; player != playersEnd; ++player) {
        const auto* other = *player;
        if (other->GetID() == GetPlayer().GetID()) continue;
        if (other->GetID() == target) continue;
        if (!other->IsAlive()) continue;
        const PlayerTypes jointWarTarget =
            Game::DiplomaticRelations::Get().GetJointWarTarget(
                GetPlayer().GetID(), other->GetID());
        if (jointWarTarget == target) return other->GetID();
    }
    return PlayerTypes(-1);
}

// Linux XP2 RVA 0x2aabdc0
void Diplomacy::CheckForEarlyResearchAgreementTrigger(TechTypes technology) {
    const auto& players = Context::Globals::GetPlayerManager().GetAliveMajors();
    auto player = players.begin();
    const auto playersEnd = players.end();
    for (; player != playersEnd; ++player) {
        auto* other = *player;
        if (GetResearchAgreementTech(other->GetID()) != technology) continue;
        if (other->GetTechs().HasBoostBeenTriggered(technology)) continue;
        other->EditTechs().TriggerBoost(technology, BOOST_SOURCE_RESEARCH_AGREEMENT);
    }
}

// Linux XP2 RVA 0x2aae920
int Diplomacy::AdjustAnyWarmongerByFriendship(int warmongerPoints, PlayerTypes opponent) const {
    const int denouncedReduction =
        Context::Globals::GetParameters()->WARMONGER_REDUCTION_IF_DENOUNCED();
    const int warReduction =
        Context::Globals::GetParameters()->WARMONGER_REDUCTION_IF_AT_WAR();
    if (IsAtWarWith(opponent)) {
        warmongerPoints -= warmongerPoints * warReduction / 100;
    } else if (HasDenounced(opponent) || HasBeenDenouncedBy(opponent)) {
        warmongerPoints -= warmongerPoints * denouncedReduction / 100;
    }
    return warmongerPoints;
}

// Linux XP2 RVA 0x2aac690
int Diplomacy::ComputeDOWWarmongerPoints(PlayerTypes warRecipient, WarTypes warType) const {
    const Definition::DiplomaticActionCollection& kActions =
        Definitions::GetDiplomaticActionDefinitions();
    Definition::DiplomaticActionReference actionRef = nullptr;
    int iWarmongerPercent = 0;
    switch (warType) {
    case WarTypes::SURPRISE_WAR:
        actionRef = kActions.Find(static_cast<unsigned>(AI::DiplomaticActions::DIPLOACTION_DECLARE_SURPRISE_WAR));
        if (actionRef) iWarmongerPercent = actionRef->GetWarmongerPercent();
        break;
    case WarTypes::FORMAL_WAR:
        actionRef = kActions.Find(static_cast<unsigned>(AI::DiplomaticActions::DIPLOACTION_DECLARE_FORMAL_WAR));
        if (actionRef) iWarmongerPercent = actionRef->GetWarmongerPercent();
        break;
    case WarTypes::HOLY_WAR:
        actionRef = kActions.Find(static_cast<unsigned>(AI::DiplomaticActions::DIPLOACTION_DECLARE_HOLY_WAR));
        if (actionRef) iWarmongerPercent = actionRef->GetWarmongerPercent();
        break;
    case WarTypes::RECONQUEST_WAR:
        actionRef = kActions.Find(static_cast<unsigned>(AI::DiplomaticActions::DIPLOACTION_DECLARE_RECONQUEST_WAR));
        if (actionRef) iWarmongerPercent = actionRef->GetWarmongerPercent();
        break;
    case WarTypes::LIBERATION_WAR:
        actionRef = kActions.Find(static_cast<unsigned>(AI::DiplomaticActions::DIPLOACTION_DECLARE_LIBERATION_WAR));
        if (actionRef) iWarmongerPercent = actionRef->GetWarmongerPercent();
        break;
    case WarTypes::PROTECTORATE_WAR:
        actionRef = kActions.Find(static_cast<unsigned>(AI::DiplomaticActions::DIPLOACTION_DECLARE_PROTECTORATE_WAR));
        if (actionRef) iWarmongerPercent = actionRef->GetWarmongerPercent();
        break;
    case WarTypes::COLONIAL_WAR:
        actionRef = kActions.Find(static_cast<unsigned>(AI::DiplomaticActions::DIPLOACTION_DECLARE_COLONIAL_WAR));
        if (actionRef) iWarmongerPercent = actionRef->GetWarmongerPercent();
        break;
    case WarTypes::TERRITORIAL_WAR:
        actionRef = kActions.Find(static_cast<unsigned>(AI::DiplomaticActions::DIPLOACTION_DECLARE_TERRITORIAL_WAR));
        if (actionRef) iWarmongerPercent = actionRef->GetWarmongerPercent();
        break;
    case WarTypes::JOINT_WAR:
        actionRef = kActions.Find(static_cast<unsigned>(AI::DiplomaticActions::DIPLOACTION_JOINT_WAR));
        if (actionRef) iWarmongerPercent = actionRef->GetWarmongerPercent();
        break;
    case WarTypes::GOLDEN_AGE_WAR:
        actionRef = kActions.Find(static_cast<unsigned>(AI::DiplomaticActions::DIPLOACTION_DECLARE_GOLDEN_AGE_WAR));
        if (actionRef) iWarmongerPercent = actionRef->GetWarmongerPercent();
        break;
    case WarTypes::WAR_OF_RETRIBUTION:
        actionRef = kActions.Find(static_cast<unsigned>(AI::DiplomaticActions::DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION));
        if (actionRef) iWarmongerPercent = actionRef->GetWarmongerPercent();
        break;
    case WarTypes::IDEOLOGICAL_WAR:
        actionRef = kActions.Find(static_cast<unsigned>(AI::DiplomaticActions::DIPLOACTION_DECLARE_IDEOLOGICAL_WAR));
        if (actionRef) iWarmongerPercent = actionRef->GetWarmongerPercent();
        break;
    default:
        break;
    }
    int iMaxWarmongerPercent = GetMaxWarmongerPercent();
    int iFinalPoints = iWarmongerPercent <= iMaxWarmongerPercent
                           ? iWarmongerPercent
                           : iMaxWarmongerPercent;
    return iFinalPoints;
}

// Linux XP2 RVA 0x2aac370
bool Diplomacy::IsOccupyingOriginalCapital(PlayerTypes player) const {
    auto city = GetPlayer().GetCities().Begin();
    for (; city != GetPlayer().GetCities().End(); ++city) {
        if (city->IsOriginalCapital() && city->GetOriginalOwner() == player) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2aac450
bool Diplomacy::CanLiberateCityTo(PlayerTypes player) const {
    if (m_pPlayer->GetID() == player || IsAtWarWith(player)) return false;

    auto& recipient = Manager::GetInstance().GetPlayer(player);
    if (!recipient.IsMajor() && !recipient.IsMinor()) return false;
    if (Context::Globals::GetConfiguration()->IsPlayByCloud() && recipient.IsHuman() &&
        !recipient.IsAlive()) return false;
    return true;
}

// Linux XP2 RVA 0x2aac240
void Diplomacy::CheckIfOccupyingCities(PlayerTypes player) {
    if (player == PlayerTypes(-1)) return;

    Instance& kPlayer = Context::Globals::GetPlayer(player);
    if (kPlayer.IsFreeCities() || kPlayer.IsBarbarian()) return;
    bool bIsOccupier = false;
    for (auto city = GetPlayer().GetCities().Begin();
         city != GetPlayer().GetCities().End(); ++city) {
        if (city->IsOccupied(true) && city->GetOwnerBeforeOccupation() == player) {
            bIsOccupier = true;
            break;
        }
    }
    m_bOccupiesOriginalCity.edit()[static_cast<long>(player)] = bIsOccupier;
}

// Linux XP2 RVA 0x2aaf220
void Diplomacy::AddEspionageIncursion(PlayerTypes otherPlayer) {
    if (GetPlayer().IsAtWarWith(otherPlayer)) return;

    const PromiseTypes promiseType = PromiseTypes::PROMISE_DONT_SPY_ON_ME;
    const int turn = Context::Globals::GetGame()->GetCurrentGameTurn();
    AddIncursionData(otherPlayer, promiseType, turn);

    auto& onSpyDetected = Context::Globals::GetGame()->GetSignals().OnSpyDetected;
    const auto* player = &GetPlayer();
    const auto* other = &Manager::GetInstance().GetPlayer(otherPlayer);
    onSpyDetected.Dispatch(player, other);
}

// Linux XP2 RVA 0x2aaf540
int Diplomacy::GetCurrentDiplomaticMovementModifier() const {
    int modifierTotal = 0;
    for (const auto& modifier : m_aDiplomaticMovementModifiers.get()) {
        const int currentTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
        int lastTurn = 0;
        switch (modifier.m_eSource) {
        case DiplomaticYieldSources::LIBERATION:
            lastTurn = m_iTurnLastCityLiberated.get();
            if (lastTurn <= 0) continue;
            break;
        case DiplomaticYieldSources::WAR_DECLARATION_INITIATED:
            lastTurn = m_iTurnLastWarInitiated.get();
            if (lastTurn <= 0) continue;
            break;
        case DiplomaticYieldSources::WAR_DECLARATION_RECEIVED:
            lastTurn = m_iTurnLastWarReceived.get();
            if (lastTurn <= 0) continue;
            break;
        case DiplomaticYieldSources::SURPRISE_WAR_INITIATED:
            lastTurn = m_iTurnLastSurpriseWarInitiated.get();
            if (lastTurn <= 0) continue;
            break;
        case DiplomaticYieldSources::LIBERATION_WAR_INITIATED:
            lastTurn = m_iTurnLastLiberationWarInitiated.get();
            if (lastTurn <= 0) continue;
            break;
        case DiplomaticYieldSources::TERRITORIAL_EXPANSION_WAR_INITIATED:
            lastTurn = m_iTurnLastTerritorialWarInitiated.get();
            if (lastTurn <= 0) continue;
            break;
        case DiplomaticYieldSources::PROTECTORATE_WAR_INITIATED:
            lastTurn = m_iTurnLastProtectorateWarInitiated.get();
            if (lastTurn <= 0) continue;
            break;
        default:
            continue;
        }
        if (lastTurn + modifier.m_iTurnsActive >= currentTurn)
            modifierTotal += modifier.m_iExtraMoves;
    }
    return modifierTotal;
}

// Linux XP2 RVA 0x2aaf660
int Diplomacy::GetCurrentDiplomaticCombatModifier(bool religiousCombat) const {
    int modifierTotal = 0;
    for (const auto& modifier : m_aDiplomaticCombatModifiers.get()) {
        if (religiousCombat != modifier.m_bReligiousOnly) continue;
        const int currentTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
        int lastTurn = 0;
        switch (modifier.m_eSource) {
        case DiplomaticYieldSources::LIBERATION:
            lastTurn = m_iTurnLastCityLiberated.get();
            if (lastTurn <= 0) continue;
            break;
        case DiplomaticYieldSources::WAR_DECLARATION_INITIATED:
            lastTurn = m_iTurnLastWarInitiated.get();
            if (lastTurn <= 0) continue;
            break;
        case DiplomaticYieldSources::WAR_DECLARATION_RECEIVED:
            lastTurn = m_iTurnLastWarReceived.get();
            if (lastTurn <= 0) continue;
            break;
        case DiplomaticYieldSources::SURPRISE_WAR_INITIATED:
            lastTurn = m_iTurnLastSurpriseWarInitiated.get();
            if (lastTurn <= 0) continue;
            break;
        case DiplomaticYieldSources::LIBERATION_WAR_INITIATED:
            lastTurn = m_iTurnLastLiberationWarInitiated.get();
            if (lastTurn <= 0) continue;
            break;
        case DiplomaticYieldSources::TERRITORIAL_EXPANSION_WAR_INITIATED:
            lastTurn = m_iTurnLastTerritorialWarInitiated.get();
            if (lastTurn <= 0) continue;
            break;
        case DiplomaticYieldSources::PROTECTORATE_WAR_INITIATED:
            lastTurn = m_iTurnLastProtectorateWarInitiated.get();
            if (lastTurn <= 0) continue;
            break;
        default:
            continue;
        }
        if (lastTurn + modifier.m_iTurnsActive >= currentTurn)
            modifierTotal += modifier.m_iCombatBonus;
    }
    return modifierTotal;
}

// Linux XP2 RVA 0x2aaf820
void Diplomacy::RemoveBannedDiploActionsSpecificCivilizations(
    AI::DiplomaticActions action, CivilizationTypes civilization) {
    auto bannedActions = m_aBannedDiploActionsSpecificCivilizations.get();
    m_aBannedDiploActionsSpecificCivilizations.edit().clear();
    auto bannedAction = bannedActions.begin();
    const auto bannedActionsEnd = bannedActions.end();
    for (; bannedAction != bannedActionsEnd; ++bannedAction) {
        if (bannedAction->m_eDiploAction != action ||
            bannedAction->m_eCivilization != civilization) {
            m_aBannedDiploActionsSpecificCivilizations.edit().push_back(*bannedAction);
        }
    }
}

// Linux XP2 RVA 0x2aaf8e0
int Diplomacy::CalcFavorPerTurnFromAlliances() const {
    int allianceLevelTotal = 0;
    const auto& players = Manager::GetInstance().GetAliveMajorIDs();
    auto player = players.begin();
    const auto playersEnd = players.end();
    for (; player != playersEnd; ++player) {
        const PlayerTypes playerID = *player;
        if (!HasAllied(playerID)) continue;
        allianceLevelTotal += GetAllianceLevelWithPlayer(playerID);
    }

    const int allianceMultiplier =
        Congress::Get(GetPlayer().GetID()).GetAllianceFavorMultiplier() + 100;
    unsigned favor = static_cast<unsigned>(
        Context::Globals::GetParameters()->WORLD_CONGRESS_ALLIANCE_FAVOR_PER_TURN());
    favor *= static_cast<unsigned>(allianceLevelTotal);
    favor *= static_cast<unsigned>(allianceMultiplier);
    return static_cast<int>(favor / 100u);
}

// Linux XP2 RVA 0x2aacdc0
void Diplomacy::SetHasDeclaredFriendship(PlayerTypes player, bool value) {
    auto& relations = Game::DiplomaticRelations::Edit();
    relations.SetHasDeclaredFriendship(GetPlayer().GetID(), player, value);
    if (value) {
        Reporting::Event::Type event(0x04d49a86u);
        const int selfPlayer = static_cast<int>(GetPlayer().GetID());
        Reporting::Event::Send(event, selfPlayer, static_cast<int>(player), -1);
    }
}

// Linux XP2 RVA 0x2aaabf0
void Diplomacy::SetHasDenounced(PlayerTypes player, bool value) {
    (void)value;
    const int turn = Context::Globals::GetGame()->GetCurrentGameTurn();
    m_iDenounced.edit()[static_cast<size_t>(player)] = turn;
    Context::Globals::GetGame()->GetSignals().OnPlayerDenounced.Dispatch(
        m_pPlayer.edit(), &Manager::GetInstance().GetPlayer(player));

    auto& recipientDiplomacy = Context::Globals::EditPlayer(player).EditDiplomacy();
    recipientDiplomacy.ApplyGrievancesFromPlayer(
        GetPlayer().GetID(),
        Context::Globals::GetParameters()->GRIEVANCES_FOR_DENOUNCEMENT(),
        "LOC_DIPLO_GRIEVANCE_LOG_DENOUNCED", nullptr, false);
}

// Linux XP2 RVA 0x2aa6dd0
void Diplomacy::ResetOccupiedCities(PlayerTypes opponent) {
    auto& cities = EditPlayer().EditCities();
    auto city = cities.begin();
    const auto citiesEnd = cities.end();
    for (; city != citiesEnd; ++city) {
        auto& currentCity = *city;
        if (currentCity.IsOccupied(true) && currentCity.GetOwnerBeforeOccupation() == opponent)
            currentCity.SetOccupied(false);
    }
}

// Linux XP2 RVA 0x2aa6e90
void Diplomacy::ChangeWarWearinessFrom(PlayerTypes player, int delta, const char* reason) {
    if (static_cast<unsigned>(player) > 63u) return;

    m_iWarWeariness.edit()[static_cast<long>(player)] += delta;
    if (m_iWarWeariness.edit()[static_cast<long>(player)] < 0)
        m_iWarWeariness.edit()[static_cast<long>(player)] = 0;

    auto* log = Context::Globals::GetLogging()->GetLogFile(0xa0cff10cu);
    if (log && log->IsEnabled()) {
        log->Message("%i, %i, %i, %i, %s", static_cast<int>(GetPlayer().GetID()),
                     static_cast<int>(player), delta,
                     m_iWarWeariness.get()[static_cast<long>(player)], reason);
    }
}

// Linux XP2 RVA 0x2aae730
void Diplomacy::BreakPromise(PlayerTypes otherPlayer, PromiseTypes promiseType) {
    auto promisesItr = m_PromisesMadeMap.edit().find(otherPlayer);
    if (promisesItr != m_PromisesMadeMap.edit().end()) {
        auto* promise = promisesItr->second.find(promiseType);
        if (promise && promise != promisesItr->second.end()) {
            int GrievanceFromInfraction = 0;
            int GrievancesFromBreaking = 0;
            const auto& pDefs = Definitions::GetDiplomaticAction_XP2Definitions();
            for (auto* const& singleDef : pDefs) {
                if (singleDef->GetPromiseTypeHash() != static_cast<unsigned>(promiseType))
                    continue;
                GrievanceFromInfraction = singleDef->GetGrievancesPerIncursion();
                GrievancesFromBreaking = singleDef->GetGrievancesForRefusal();
                break;
            }

            if (promise->second.m_bPromiseSkipped) {
                if (GrievanceFromInfraction != 0) {
                    ApplyGrievancesFromPlayer(
                        otherPlayer, GrievanceFromInfraction,
                        "LOC_DIPLO_GRIEVANCE_LOG_PROMISE_BEHAVIOR_CONTINUED", nullptr, false);
                    promise->second.m_bPromiseReportRepeatOffense = true;
                }
            } else {
                int GrievancesToApply = 0;
                if (!promise->second.m_bPromiseBroken) {
                    GrievancesToApply =
                        Context::Globals::GetParameters()
                            ->GRIEVANCE_MULTIPLIER_FOR_BROKEN_PROMISE() * GrievancesFromBreaking /
                        100;
                }
                GrievancesToApply +=
                    Context::Globals::GetParameters()->GRIEVANCE_MULTIPLIER_FOR_BROKEN_PROMISE() *
                    GrievanceFromInfraction / 100;
                if (GrievancesToApply != 0) {
                    ApplyGrievancesFromPlayer(otherPlayer, GrievancesToApply,
                                              "LOC_DIPLO_GRIEVANCE_LOG_PROMISE_BROKEN", nullptr,
                                              false);
                }
            }

            if (!promise->second.m_bPromiseBroken) {
                promise->second.m_TurnBroken = Context::Globals::GetGame()->GetCurrentGameTurn();
            }
            promise->second.m_bPromiseBroken = true;
        }
    }
}

// Linux XP2 RVA 0x2aaec60
void Diplomacy::AddPromiseData(PlayerTypes otherPlayer, PromiseTypes promiseType,
                               int turnPromiseMade, bool promiseSkipped) {
    auto promisesItr = m_PromisesMadeMap.edit().find(otherPlayer);
    if (promisesItr != m_PromisesMadeMap.edit().end()) {
        auto* promise = promisesItr->second.find(promiseType);
        if (promise && promise != promisesItr->second.end()) {
            promise->second.m_TurnMade = turnPromiseMade;
            promise->second.m_bPromiseSkipped = promiseSkipped;
        } else {
            promisesItr->second[promiseType].m_TurnMade = turnPromiseMade;
            promisesItr->second[promiseType].m_bPromiseSkipped = promiseSkipped;
            promisesItr->second[promiseType].m_bPromiseBrokenNotificationSent = false;
            promisesItr->second[promiseType].m_bPromiseReportRepeatOffense = false;
        }
    } else {
        PromiseTypeMadeList newPromises;
        newPromises[promiseType].m_TurnMade = turnPromiseMade;
        newPromises[promiseType].m_bPromiseSkipped = promiseSkipped;
        newPromises[promiseType].m_bPromiseBrokenNotificationSent = false;
        newPromises[promiseType].m_bPromiseReportRepeatOffense = false;
        m_PromisesMadeMap.edit()[otherPlayer] = newPromises;
    }

    const auto& pDefs = Definitions::GetDiplomaticAction_XP2Definitions();
    for (auto* const& singleDef : pDefs) {
        if (singleDef->GetPromiseTypeHash() != static_cast<unsigned>(promiseType)) continue;
        if (promiseSkipped) {
            Congress::Edit(GetPlayer().GetID()).ChangeDiplomaticFavor(
                singleDef->GetFavorCost(), FavorChangeReason::REFUND);
            if (singleDef->GetGrievancesForRefusal() != 0) {
                ApplyGrievancesFromPlayer(
                    otherPlayer, singleDef->GetGrievancesForRefusal(),
                    "LOC_DIPLO_GRIEVANCE_LOG_PROMISE_REFUSED", nullptr, false);
            }
        } else {
            Congress::Edit(otherPlayer).ChangeDiplomaticFavor(
                singleDef->GetFavorCost(), FavorChangeReason::REQUEST);
        }
        break;
    }
    RecordLastPromiseData(otherPlayer, promiseType, turnPromiseMade);
}

// Linux XP2 RVA 0x2aaef30
void Diplomacy::RecordLastPromiseData(PlayerTypes otherPlayer, PromiseTypes promiseType,
                                      int turn) {
    auto promisesItr = m_LastPromisesMadeMap.edit().find(otherPlayer);
    if (promisesItr != m_LastPromisesMadeMap.edit().end()) {
        auto* promise = promisesItr->second.find(promiseType);
        if (promise && promise != promisesItr->second.end()) {
            promise->second.m_TurnMade = turn;
        } else {
            promisesItr->second[promiseType].m_TurnMade = turn;
        }
    } else {
        eastl::vector_map<PromiseTypes, PromiseData, eastl::less<PromiseTypes>,
                         eastl::allocator> newPromises;
        newPromises[promiseType].m_TurnMade = turn;
        m_LastPromisesMadeMap.edit()[otherPlayer] = newPromises;
    }
}

// Linux XP2 RVA 0x2aa2c70
void Diplomacy::DoTurn() {
    m_blackboard.edit().Update();
    DoWarWearinessDecay();
    ApplyWarWeariness();

    const int currentTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    const int expiredDenounceTurn = currentTurn - Rules::Economic::Get().AdjustForGameSpeed(
        Context::Globals::GetParameters()->DIPLOMACY_DENOUNCE_TIME_LIMIT(),
        GameSpeed_ScalingTypes::SCALING_HALF);
    if (expiredDenounceTurn > 0) {
        for (Instance* const& player : Manager::GetInstance().GetAliveMajors()) {
            int& turn = m_iDenounced.edit()[static_cast<size_t>(player->GetID())];
            if (turn < 0 || turn >= expiredDenounceTurn) continue;
            turn = -1;
            Context::Globals::GetGame()->GetSignals().OnDenounceEnded.Dispatch(
                m_pPlayer.edit(), player);
        }
    }

    if (m_heldMessages.get().size() != 0) {
        ::Types::Vector<MessageData, ::Types::LinearAlloc::Default<1, 0>> copiedList(
            m_heldMessages.get());
        m_heldMessages.edit().clear();
        for (const MessageData& message : copiedList) {
            if (message.m_isKudo) {
                SendKudoTo(message.m_recipient, message.m_messageHash,
                           message.m_isHiddenAgenda);
            } else {
                SendWarningTo(message.m_recipient, message.m_messageHash,
                              message.m_isHiddenAgenda);
            }
        }
    }

    UpdateAvailableCasusBelli();
}

// Linux XP2 RVA 0x2aa2b20
void Diplomacy::OnPlayerConnected(GameCore::PlayerTypes player) {
    if (m_pPlayer->GetID() != player) return;
    if (!m_pPlayer->IsHuman()) return;
    m_heldMessages.edit().clear();
}

// Linux XP2 RVA 0x2aa1df0
void Diplomacy::OnCityBuilt(const City::Instance* city, bool) {
    const IdList& regions = GetPlayer().GetGrandStrategicAI().GetPrimaryRegions();
    const AI::CivKnowledge& knowledge = GetPlayer().GetTargets().GetKnowledgeBase();
    (void)knowledge;
    const Map::Instance* map = Context::Globals::GetMap();

    const PlayerTypes owningPlayer = city->GetOwner();
    if (owningPlayer == GetPlayer().GetID()) return;
    if (city->IsOriginalCapital()) return;
    if (GetPlayer().IsAtWarWith(city->GetOwner())) return;
    if (HasAllied(city->GetOwner())) return;
    if (city->IsOccupied(true)) return;
    if (city->GetTurnCityFounded() != Context::Globals::GetGame()->GetCurrentGameTurn()) return;

    for (const unsigned int& region : regions) {
        if (region == static_cast<unsigned int>(-1)) continue;
        const Map::Plot::Instance* plot = city->GetPlot();
        if (!plot) continue;
        const Map::Region::Instance* cityRegion = plot->GetRegion();
        if (!cityRegion) continue;
        const unsigned int cityRegionID = cityRegion->GetID();
        if (cityRegionID != region) continue;

        for (const City::Instance& myCity : GetPlayer().GetCities()) {
            if (map->GetPlotDistance(city->GetLocation(), myCity.GetLocation()) >
                Context::Globals::GetParameters()->CITY_MIN_DISTANCE_FOR_INCURSION()) {
                continue;
            }
            const PlayerTypes otherPlayer = GetPlayer().GetID();
            const PlayerTypes owningCityPlayer = city->GetOwner();
            const int currentTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
            EditPlayer().EditDiplomacy().AddIncursionData(
                city->GetOwner(), PromiseTypes::PROMISE_DONT_SETTLE_NEAR_ME, currentTurn);
            EditPlayer().EditDiplomacy().UpdatePromise(
                city->GetOwner(), PromiseTypes::PROMISE_DONT_SETTLE_NEAR_ME);
            (void)otherPlayer;
            (void)owningCityPlayer;
            return;
        }
        return;
    }
}

// Linux XP2 RVA 0x2aa20c0
void Diplomacy::OnCityOccupied(PlayerTypes oldOwner, const City::Instance* city) {
    m_iTurnLastCityCaptured = Context::Globals::GetGame()->GetCurrentGameTurn();

    if (!HasMet(city->GetOwner())) return;
    if (!Context::Globals::GetPlayer(city->GetOwner()).IsMajor()) return;

    const PlayerTypes declarer = city->GetOwner();
    const int oldGrievances =
        Game::DiplomaticRelations::Get().GetGrievanceScore(declarer, oldOwner);
    int warmongerChange = Context::Globals::GetPlayer(declarer)
                              .GetDiplomacy()
                              .ComputeCityWarmongerPoints(city, oldOwner, WarTypes::NO_WAR,
                                                          false);

    if (GetPlayer().GetID() != oldOwner) {
        if (oldGrievances > 0) {
            warmongerChange = warmongerChange *
                              Context::Globals::GetParameters()
                                  ->SHARE_WAR_GRIEVANCES_DEFENSIVE_PERCENT() /
                              100;
        }

        if (HasAllied(oldOwner)) {
            warmongerChange = warmongerChange *
                              Context::Globals::GetParameters()->SHARE_WAR_GRIEVANCES_ALLY() /
                              100;
        } else if (HasDeclaredFriendship(oldOwner)) {
            warmongerChange =
                warmongerChange * Context::Globals::GetParameters()
                                      ->SHARE_WAR_GRIEVANCES_DECLARED_FRIENDS() /
                100;
        } else {
            warmongerChange = 0;
        }
    }

    City::Instance* pkCity = Context::Globals::GetPlayer(declarer).GetCities().Find(city->GetID());
    if (!pkCity) return;
    pkCity->SetLastWarmongerPenalty(GetPlayer().GetID(), warmongerChange);

    if (!GetPlayer().IsMajor() || warmongerChange == 0) return;
    ApplyGrievancesFromPlayer(declarer, warmongerChange,
                              "LOC_DIPLO_GRIEVANCE_LOG_CITY_OCCUPIED", pkCity->GetName(), false);
}

// Linux XP2 RVA 0x2aa22c0
void Diplomacy::OnLastCityOccupied(PlayerTypes oldOwner, const City::Instance* city) {
    if (city->GetOwner() == GetPlayer().GetID())
        m_iTurnLastCityCaptured = Context::Globals::GetGame()->GetCurrentGameTurn();
    if (!GetPlayer().IsMajor()) return;
    if (!HasMet(city->GetOwner())) return;

    if (!Context::Globals::GetPlayer(oldOwner).IsMajor() &&
        !Context::Globals::GetPlayer(oldOwner).IsFreeCities()) {
        const int grievances =
            Context::Globals::GetParameters()->GRIEVANCES_ALL_PLAYERS_CITY_STATE_CONQUEST();
        if (grievances != 0 && HasMet(oldOwner)) {
            ApplyGrievancesFromPlayer(city->GetOwner(), grievances,
                                      "LOC_DIPLO_GRIEVANCE_LOG_CITY_STATE_CONQUERED",
                                      city->GetName(), false);
        }
        return;
    }

    if (Context::Globals::GetPlayer(city->GetOwner())
            .GetDiplomacy()
            .IsFightingJointWarAgainst(oldOwner) == m_pPlayer->GetID()) {
        return;
    }

    const int baseWarmonger = Context::Globals::GetPlayer(city->GetOwner())
                                  .GetDiplomacy()
                                  .ComputeCityWarmongerPoints(city, oldOwner,
                                                              WarTypes::SURPRISE_WAR, false);
    const int finalCityMultiplier =
        Context::Globals::GetParameters()->WARMONGER_FINAL_MAJOR_CITY_MULTIPLIER();
    const int warmongerChange =
        AdjustAnyWarmongerByFriendship(baseWarmonger * finalCityMultiplier / 100, oldOwner);
    if (warmongerChange != 0) {
        ApplyGrievancesFromPlayer(city->GetOwner(), warmongerChange,
                                  "LOC_DIPLO_GRIEVANCE_LOG_LAST_CITY_OCCUPIED", city->GetName(),
                                  false);
    }

    auto* ownerCity =
        Context::Globals::GetPlayer(city->GetOwner()).GetCities().Find(city->GetID());
    if (ownerCity) ownerCity->SetLastWarmongerPenalty(GetPlayer().GetID(), warmongerChange);
}

// Linux XP2 RVA 0x2aa27f0
void Diplomacy::OnCityRazed(PlayerTypes oldOwner, City::Instance* city) {
    const PlayerTypes declarer = city->GetOwner();
    if (declarer == GetPlayer().GetID())
        m_iTurnLastCityCaptured = Context::Globals::GetGame()->GetCurrentGameTurn();
    if (!HasMet(city->GetOwner())) return;
    if (!Context::Globals::GetPlayer(city->GetOwner()).IsMajor()) return;

    if (!Context::Globals::GetPlayer(oldOwner).IsMajor() &&
        !Context::Globals::GetPlayer(oldOwner).IsFreeCities()) {
        const int grievances =
            Context::Globals::GetParameters()->GRIEVANCES_ALL_PLAYERS_CITY_STATE_CONQUEST();
        const int warmongerChange =
            grievances * Context::Globals::GetParameters()->WARMONGER_RAZE_PENALTY_PERCENT() / 100;
        if (warmongerChange != 0) {
            ApplyGrievancesFromPlayer(city->GetOwner(), warmongerChange,
                                      "LOC_DIPLO_GRIEVANCE_LOG_CITY_STATE_RAZED",
                                      city->GetName(), false);
        }
        return;
    }

    const PlayerTypes cityOwner = city->GetOwner();
    const int oldGrievances =
        Game::DiplomaticRelations::Get().GetGrievanceScore(cityOwner, oldOwner);
    int warmongerChange = Context::Globals::GetPlayer(cityOwner)
                              .GetDiplomacy()
                              .ComputeCityWarmongerPoints(city, oldOwner, WarTypes::NO_WAR, true);
    if (GetPlayer().GetID() != oldOwner && Context::Globals::GetPlayer(oldOwner).IsAlive()) {
        if (oldGrievances > 0) {
            warmongerChange = warmongerChange *
                              Context::Globals::GetParameters()
                                  ->SHARE_WAR_GRIEVANCES_DEFENSIVE_PERCENT() /
                              100;
        }
        if (HasAllied(oldOwner)) {
            warmongerChange = warmongerChange *
                              Context::Globals::GetParameters()->SHARE_WAR_GRIEVANCES_ALLY() / 100;
        } else if (HasDeclaredFriendship(oldOwner)) {
            warmongerChange = warmongerChange *
                              Context::Globals::GetParameters()
                                  ->SHARE_WAR_GRIEVANCES_DECLARED_FRIENDS() /
                              100;
        } else {
            warmongerChange = 0;
        }
    }

    if (GetPlayer().IsMajor() && warmongerChange != 0) {
        ApplyGrievancesFromPlayer(cityOwner, warmongerChange,
                                  "LOC_DIPLO_GRIEVANCE_LOG_CITY_RAZED", city->GetName(), false);
    }
}

// Linux XP2 RVA 0x2aa2500
void Diplomacy::OnCityLiberated(PlayerTypes liberator, const City::Instance* city) {
    if (m_pPlayer->GetID() == liberator) {
        m_iTurnLastCityLiberated = Context::Globals::GetGame()->GetCurrentGameTurn();

        if (city->GetOriginalOwner() != m_pPlayer->GetID()) {
            const Instance& owner = Manager::GetInstance().GetPlayer(city->GetOwner());
            const bool ownerIsMajor = owner.IsMajor();
            auto& congress = Congress::Edit(liberator);
            const auto* parameters = Context::Globals::GetParameters();
            if (ownerIsMajor) {
                congress.ChangeDiplomaticFavor(parameters->FAVOR_FOR_LIBERATE_PLAYER_CITY(),
                                               FavorChangeReason::DIPLO_VICTORY);
                if (owner.GetCities().GetCount() == 1 &&
                    !m_pPlayer->GetStats().GetHasRevivedPlayer(owner.GetID())) {
                    Congress::Edit(liberator).ChangeDiplomaticFavor(
                        Context::Globals::GetParameters()->FAVOR_FOR_REVIVE_PLAYER(),
                        FavorChangeReason::DIPLO_VICTORY);
                    m_pPlayer->EditStats().ChangePlayerRevived(owner.GetID(), true);
                }
            } else {
                congress.ChangeDiplomaticFavor(parameters->FAVOR_FOR_LIBERATE_CITY_STATE(),
                                               FavorChangeReason::DIPLO_VICTORY);
            }
        }
    }

    const PlayerTypes owner = city->GetOwner();
    if (owner == m_pPlayer->GetID()) {
        const int currentTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
        AddIncursionData(liberator, PromiseTypes::INCURSION_LIBERATED_CITY, currentTurn);
    }

    if (HasMet(liberator) && Context::Globals::GetPlayer(liberator).IsMajor()) {
        const int warmongerChange = Context::Globals::GetParameters()->WARMONGER_LIBERATE_POINTS();
        ForgiveGrievancesFromPlayer(liberator, warmongerChange,
                                    "LOC_DIPLO_GRIEVANCE_LOG_CITY_LIBERATED", city->GetName(), false);
    }
}

// Linux XP2 RVA 0x2aa1c40
void Diplomacy::CivicCulturevated(const Instance* player, CivicTypes civic) {
    if (GetPlayer().GetID() != player->GetID()) return;

    const auto& kActions = Definitions::GetDiplomaticActionDefinitions();
    const auto& kCivics = Definitions::GetCivicDefinitions();
    for (auto* const& kAction : kActions) {
        if (!kAction->GetInitiatorObsoleteCivic()) continue;
        if (Utilities::MakeHash(kAction->GetInitiatorObsoleteCivic()) !=
            kCivics.At(static_cast<unsigned>(civic))->GetTypeHash()) {
            continue;
        }
        if (!kAction->IsNoCurrentDelegation()) continue;

        for (auto* pkPlayer : Manager::GetInstance().GetAliveMajors()) {
            if (pkPlayer->GetID() == GetPlayer().GetID()) continue;
            SetHasDelegationAt(pkPlayer->GetID(), false);
            RecheckVisibilityOn(pkPlayer->GetID());
        }
    }
}

// Linux XP2 RVA 0x2aa1a50
void Diplomacy::OnPlayerDestroyed(GameCore::Player::Instance* player) {
    if (m_pPlayer.get() == player) return;

    Game::DiplomaticRelations::Edit().SetAtWar(
        GetPlayer().GetID(), player->GetID(), WarTypes::NO_WAR);
    ClearPromiseData(player->GetID());
    ClearLastPromiseData(player->GetID());
    ClearIncursionData(player->GetID());
}

// Linux XP2 RVA 0x2aa39f0
void Diplomacy::SendKudoTo(GameCore::PlayerTypes player, uint kudoHash, bool hiddenAgenda) {
    if (IsAtWarWith(player)) return;

    GameCore::Diplomacy::AI::AiStateInformation stateInfo;
    stateInfo.iStatementReasonHash =
        GameCore::Diplomacy::AI::AiReasonTypes::Type::MODIFIER_KUDO;
    stateInfo.iModifierHash = kudoHash;
    const GameCore::PlayerTypes fromPlayer = m_pPlayer->GetID();
    auto* statement = GameCore::Diplomacy::Statement::Warning::Create(
        hiddenAgenda
            ? GameCore::Diplomacy::Statement::Types::Type::DIPLOMATIC_HIDDEN_AGENDA_KUDO
            : GameCore::Diplomacy::Statement::Types::Type::DIPLOMATIC_KUDO,
        fromPlayer, player, &stateInfo);
    if (GameCore::Diplomacy::Manager::RequestSession(statement)) {
        const GameCore::Player::Instance* myPlayer = &GetPlayer();
        const GameCore::Player::Instance* theirPlayer = &Context::Globals::GetPlayer(player);
        Context::Globals::GetGame()->GetSignals().OnKudoSent.Dispatch(
            myPlayer, theirPlayer, kudoHash);
    } else {
        GameCore::Player::MessageData& heldMessage = m_heldMessages.edit().emplace_back();
        heldMessage.m_isKudo = true;
        heldMessage.m_recipient = player;
        heldMessage.m_messageHash = kudoHash;
        heldMessage.m_isHiddenAgenda = hiddenAgenda;
    }
}

// Linux XP2 RVA 0x2aa3ae0
void Diplomacy::SendWarningTo(GameCore::PlayerTypes player, uint warningHash,
                              bool hiddenAgenda) {
    if (HasAllied(player) || IsAtWarWith(player)) return;

    GameCore::Diplomacy::AI::AiStateInformation stateInfo;
    stateInfo.iStatementReasonHash =
        GameCore::Diplomacy::AI::AiReasonTypes::Type::MODIFIER_WARNING;
    stateInfo.iModifierHash = warningHash;
    if (!HasFavorFor(warningHash)) return;

    const GameCore::PlayerTypes fromPlayer = m_pPlayer->GetID();
    auto* statement = GameCore::Diplomacy::Statement::Warning::Create(
        hiddenAgenda
            ? GameCore::Diplomacy::Statement::Types::Type::DIPLOMATIC_HIDDEN_AGENDA_WARNING
            : GameCore::Diplomacy::Statement::Types::Type::DIPLOMATIC_WARNING,
        fromPlayer, player, &stateInfo);
    if (GameCore::Diplomacy::Manager::RequestSession(statement)) {
        const GameCore::Player::Instance* myPlayer = &GetPlayer();
        const GameCore::Player::Instance* theirPlayer = &Context::Globals::GetPlayer(player);
        Context::Globals::GetGame()->GetSignals().OnWarningSent.Dispatch(
            myPlayer, theirPlayer, warningHash);
    } else {
        GameCore::Player::MessageData& heldMessage = m_heldMessages.edit().emplace_back();
        heldMessage.m_isKudo = false;
        heldMessage.m_recipient = player;
        heldMessage.m_messageHash = warningHash;
        heldMessage.m_isHiddenAgenda = hiddenAgenda;
    }
}

// Linux XP2 RVA 0x2aa1980
void Diplomacy::OnPlayersMet(GameCore::Player::Instance* player1,
                             GameCore::Player::Instance* player2) {
    const GameCore::Player::Instance* thisPlayer = m_pPlayer.get();
    if (!player2 || thisPlayer != player1) return;

    m_iEraPlayerMet.edit()[static_cast<long>(player2->GetID())] =
        static_cast<int>(m_pPlayer->GetEras().GetEra());
    player2->EditDiplomacy().m_iEraPlayerMet.edit()[static_cast<long>(m_pPlayer->GetID())] =
        static_cast<int>(player2->GetEras().GetEra());
}

// Linux XP2 RVA 0x2aabe60
void Diplomacy::SetHasCityConvertedBy(GameCore::PlayerTypes player, bool value,
                                      const GameCore::City::Instance& city) {
    m_bConvertedCity.edit()[static_cast<long>(player)] = value;

    auto& convertedSignal = Context::Globals::GetGame()->GetSignals().OnCityConverted;
    GameCore::Player::Instance* otherPlayer = &Context::Globals::GetPlayer(player);
    GameCore::Player::Instance* thisPlayer = m_pPlayer.edit();
    convertedSignal.Dispatch(otherPlayer, thisPlayer, city);

    const int currentTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    if (value) {
        AddIncursionData(player, PromiseTypes::PROMISE_DONT_CONVERT_MY_CITIES, currentTurn);
        UpdatePromise(player, PromiseTypes::PROMISE_DONT_CONVERT_MY_CITIES);
    }
}

// Linux XP2 RVA 0x2aa1b90
void Diplomacy::TechResearched(const GameCore::Player::Instance* player, GameCore::TechTypes) {
    if (player->GetID() != GetPlayer().GetID()) return;

    for (GameCore::Player::Instance* otherPlayer : Manager::GetInstance().GetAliveMajors()) {
        if (otherPlayer->GetID() == GetPlayer().GetID()) continue;
        RecheckVisibilityOn(otherPlayer->GetID());
    }
}

// Linux XP2 RVA 0x2aa2730
void Diplomacy::OnCityCeded(GameCore::PlayerTypes,
                            const GameCore::City::Instance* city) {
    if (!HasMet(city->GetOwner())) return;
    if (!Context::Globals::GetPlayer(city->GetOwner()).IsMajor()) return;

    const int warmongerChange = city->GetLastWarmongerPenalty(GetPlayer().GetID());
    const bool playerIsMajor = GetPlayer().IsMajor();
    if (warmongerChange == 0 || !playerIsMajor) return;

    ApplyGrievancesFromPlayer(city->GetOwner(), warmongerChange,
                              "LOC_DIPLO_GRIEVANCE_LOG_CITY_CEDED", city->GetName(), false);
}

// Linux XP2 RVA 0x2aa2a70
void Diplomacy::OnCityReturned(GameCore::PlayerTypes conqueror,
                               const GameCore::City::Instance* city) {
    if (!HasMet(conqueror)) return;
    if (!Context::Globals::GetPlayer(conqueror).IsMajor()) return;

    const int warmongerChange = city->GetLastWarmongerPenalty(GetPlayer().GetID());
    const int refundPercent = Context::Globals::GetParameters()->
        WARMONGER_STOP_OCCUPYING_REFUND_PERCENT();
    const int grievanceRefund = (warmongerChange * refundPercent) / -100;
    ForgiveGrievancesFromPlayer(conqueror, grievanceRefund,
                                "LOC_DIPLO_GRIEVANCE_LOG_CITY_RETURNED", city->GetName(), false);
}

// Linux XP2 RVA 0x2aadb50
void Diplomacy::ProcessPromises() {
    for (auto promisesItr = m_PromisesMadeMap.edit().begin();
         promisesItr != m_PromisesMadeMap.edit().end(); promisesItr++) {
        eastl::vector<PromiseTypes, eastl::allocator> promisesToCleanup;
        eastl::vector_map<PromiseTypes, PromiseData, eastl::less<PromiseTypes>,
                          eastl::allocator>& PromiseList = promisesItr->second;
        for (auto* promiseItr = PromiseList.begin(); promiseItr != PromiseList.end();
             ++promiseItr) {
            PromiseData& promise = promiseItr->second;
            if (promise.m_bPromiseBroken && !promise.m_bPromiseSkipped &&
                !promise.m_bPromiseBrokenNotificationSent) {
                promise.m_bPromiseBrokenNotificationSent = true;
                OnPromiseBroken(promisesItr->first, promiseItr->first);
            } else if (promise.m_bPromiseBroken && promise.m_bPromiseReportRepeatOffense) {
                OnPromiseBehaviorRepeated(promisesItr->first, promiseItr->first);
                promise.m_bPromiseReportRepeatOffense = false;
            } else if (!promise.m_bPromiseBroken && !promise.m_bPromiseSkipped &&
                       Context::Globals::GetGame()->GetCurrentGameTurn() - promise.m_TurnMade >=
                           GameCore::Player::GetPromiseCompletionTurns(promiseItr->first)) {
                OnPromiseKept(promisesItr->first, promiseItr->first);
            }

            if (Context::Globals::GetGame()->GetCurrentGameTurn() - promise.m_TurnMade >=
                GameCore::Player::GetPromiseCompletionTurns(promiseItr->first)) {
                promisesToCleanup.push_back(promiseItr->first);
            }
        }
        for (PromiseTypes promiseType : promisesToCleanup) {
            ClearPromiseData(promisesItr->first, promiseType);
        }
    }
}

// Linux XP2 RVA 0x2aac130
void Diplomacy::UpdatePromise(GameCore::PlayerTypes otherPlayer, GameCore::PromiseTypes promiseType) {
    int turnPromiseMade = -1;
    if (!IsPromiseMade(otherPlayer, promiseType, &turnPromiseMade, nullptr, nullptr)) return;

    const int turnsSinceMade = Context::Globals::GetGame()->GetCurrentGameTurn() - turnPromiseMade;
    if (turnsSinceMade > GetPromiseComplianceAllowanceTurns(promiseType)) {
        BreakPromise(otherPlayer, promiseType);
    }
}

// Linux XP2 RVA 0x2aad450
void Diplomacy::IncrementGossipReports(PlayerTypes player, GossipTypes gossipType) {
    auto playerReports = m_GossipReportMap.edit().find(player);
    if (playerReports == m_GossipReportMap.get().end()) {
        if (GetPlayer().GetID() == player) return;
        const auto* otherPlayer = Manager::GetInstance().GetValidPlayer(player);
        if (otherPlayer) otherPlayer->IsMajor();
        return;
    }

    auto* report = playerReports->second.find(gossipType);
    if (report != playerReports->second.end()) {
        ++report->second;
    } else {
        playerReports->second.insert(eastl::pair<GossipTypes, unsigned int>(
            static_cast<const GossipTypes&>(gossipType),
            static_cast<const unsigned int&>(1u)));
    }
}

// Linux XP2 RVA 0x2aa8680
bool Diplomacy::GetDiploActionPrereqOverride(AI::DiplomaticActions action,
                                             CivicTypes& civic, TechTypes& technology) const {
    for (const auto& override : m_aDiploActionOverrides.get()) {
        if (override.m_eDiploAction != action) continue;
        civic = override.m_eCivicType;
        technology = override.m_eTechType;
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2aa6270
void Diplomacy::SetHasEmbassyAt(PlayerTypes player, bool value) {
    m_bHasEmbassy.edit()[static_cast<size_t>(player)] = value;
    if (value) {
        auto& visibility = Context::Globals::EditPlayerVisibility();
        const auto* capital = Context::Globals::GetPlayer(player).GetCities().GetCapitalCity();
        if (capital) {
            const PlotCoord location = capital->GetLocation();
            const int plotIndex = Context::Globals::GetMap()->GetPlotIndex(location);
            visibility.ChangeRadiusVisibilityCount(m_pPlayer->GetID(), plotIndex, 1, 0);
        }
        Context::Globals::GetGame()->GetSignals().OnEmbassyEstablished.Dispatch(
            &Manager::GetInstance().GetPlayer(GetPlayer().GetID()),
            &Manager::GetInstance().GetPlayer(player));
    } else {
        Context::Globals::GetGame()->GetSignals().OnEmbassyEnded.Dispatch(
            &Manager::GetInstance().GetPlayer(GetPlayer().GetID()),
            &Manager::GetInstance().GetPlayer(player));
    }
}

// Linux XP2 RVA 0x2aa89a0
int Diplomacy::GetIncursionsSince(PlayerTypes otherPlayer, PromiseTypes promiseType,
                                  int turnNum, IncursionsList* outIncursions) const {
    int count = 0;
    const auto& incursions = m_IncursionsMadeMap.get();
    const auto player = incursions.find(otherPlayer);
    if (player != incursions.end()) {
        const auto promise = player->second.find(promiseType);
        if (promise != player->second.end()) {
            for (const auto& incursion : promise->second) {
                const IncursionData item = incursion;
                const int turnMade = item.m_TurnMade;
                if (turnMade > turnNum) {
                    ++count;
                    if (outIncursions) outIncursions->push_back(item);
                }
            }
        }
    }
    return count;
}

// Linux XP2 RVA 0x2aabf20
void Diplomacy::AddIncursionData(PlayerTypes otherPlayer, PromiseTypes promiseType,
                                 int turnMade) {
    auto incursionsItr = m_IncursionsMadeMap.edit().find(otherPlayer);
    if (incursionsItr != m_IncursionsMadeMap.edit().end()) {
        auto* incursionListItr = incursionsItr->second.find(promiseType);
        if (incursionListItr && incursionListItr != incursionsItr->second.end()) {
            IncursionsList& incursionList = incursionListItr->second;
            IncursionData newIncursionData;
            newIncursionData.m_TurnMade = turnMade;
            incursionList.push_back(newIncursionData);
        } else {
            IncursionsList newIncursions;
            IncursionData newIncursion;
            newIncursion.m_TurnMade = turnMade;
            newIncursions.push_back(newIncursion);
            incursionsItr->second[promiseType] = newIncursions;
        }
    } else {
        IncursionMadeList newIncursionsMade;
        IncursionsList newIncursions;
        IncursionData newIncursion;
        newIncursion.m_TurnMade = turnMade;
        newIncursions.push_back(newIncursion);
        newIncursionsMade[promiseType] = newIncursions;
        m_IncursionsMadeMap.edit()[otherPlayer] = newIncursionsMade;
    }
}

// Linux XP2 RVA 0x2aadd90
void Diplomacy::UpdateIncursionData() {
    const int currentTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    for (auto incursionPlayerItr = m_IncursionsMadeMap.edit().begin();
         incursionPlayerItr != m_IncursionsMadeMap.edit().end(); ++incursionPlayerItr) {
        auto& incursionSet = incursionPlayerItr->second;
        for (auto incursionListItr = incursionSet.begin();
             incursionListItr != incursionSet.end(); ++incursionListItr) {
            auto& incursionList = incursionListItr->second;
            for (int i = incursionList.size() - 1; i >= 0; --i) {
                auto& incursion = incursionList.at(i);
                const int rememberedTurns = GetNumberOfTurnsIncurionIsRemembered(
                    incursionListItr->first);
                if (rememberedTurns >= 0 &&
                    currentTurn - incursion.m_TurnMade > rememberedTurns) {
                    incursionList.erase(&incursion);
                }
            }
        }
    }
}

// Linux XP2 RVA 0x2aad9d0
void Diplomacy::ClearPromiseData(PlayerTypes otherPlayer) {
    auto promise = m_PromisesMadeMap.edit().find(otherPlayer);
    if (promise != m_PromisesMadeMap.edit().end()) promise->second.clear();
}

// Linux XP2 RVA 0x2aada50
void Diplomacy::ClearLastPromiseData(PlayerTypes otherPlayer) {
    auto promise = m_LastPromisesMadeMap.edit().find(otherPlayer);
    if (promise != m_LastPromisesMadeMap.edit().end()) promise->second.clear();
}

// Linux XP2 RVA 0x2aadad0
void Diplomacy::ClearIncursionData(PlayerTypes otherPlayer) {
    auto incursion = m_IncursionsMadeMap.edit().find(otherPlayer);
    if (incursion != m_IncursionsMadeMap.edit().end()) incursion->second.clear();
}

// Linux XP2 RVA 0x2aaf080
void Diplomacy::ClearPromiseData(PlayerTypes otherPlayer, PromiseTypes promiseType) {
    auto promisesItr = m_PromisesMadeMap.edit().find(otherPlayer);
    if (promisesItr != m_PromisesMadeMap.edit().end()) {
        auto* promise = promisesItr->second.find(promiseType);
        if (promise && promise != promisesItr->second.end())
            promisesItr->second.erase(promiseType);
    }
}

// Linux XP2 RVA 0x2aaf140
void Diplomacy::ClearIncursionData(PlayerTypes otherPlayer, PromiseTypes promiseType) {
    auto incursionItr = m_IncursionsMadeMap.edit().find(otherPlayer);
    if (incursionItr != m_IncursionsMadeMap.edit().end()) {
        auto* incursion = incursionItr->second.find(promiseType);
        if (incursion && incursion != incursionItr->second.end())
            incursionItr->second.erase(promiseType);
    }
}

// Linux XP2 RVA 0x2aaeab0
bool Diplomacy::HasFavorFor(uint warningHash) const {
    const auto statementType = GameCore::Diplomacy::Statement::Types::Type(warningHash);
    if (GameCore::Diplomacy::Statement::Warning::GetPromiseType(statementType) != PromiseTypes(-1)) {
        const PromiseTypes promiseType =
            GameCore::Diplomacy::Statement::Warning::GetPromiseType(statementType);
        const auto& actionDefs = Definitions::GetDiplomaticAction_XP2Definitions();
        int favorNeeded = 0;
        for (auto* const& singleActionDef : actionDefs) {
            if (singleActionDef->GetPromiseTypeHash() == static_cast<uint>(promiseType))
                favorNeeded += singleActionDef->GetFavorCost();
        }
        if (Congress::Get(m_pPlayer.get()).GetDiplomaticFavor() < favorNeeded) return false;
    }
    return true;
}

// Linux XP2 RVA 0x2aafd10
void Diplomacy::OnPromiseBroken(PlayerTypes eOtherPlayer, PromiseTypes ePromiseType) {
    Instance& otherPlayer = Context::Globals::GetPlayer(eOtherPlayer);
    const Instance& owningPlayer = GetPlayer();
    DiplomacyBlackboard& blackboard = Context::Globals::EditPlayer(owningPlayer.GetID())
                                          .EditDiplomacy()
                                          .GetBlackboard();
    bool bPledge = false;

    Localization::String szPromiseType;
    switch (ePromiseType) {
    case PromiseTypes::PLEDGE_KEEP_TROOPS_AWAY_FROM_ME:
        szPromiseType = Localization::Lookup("LOC_NOTIFICATION_PROMISE_TYPE_ON_BORDER");
        bPledge = true;
        break;
    case PromiseTypes::PROMISE_DONT_SETTLE_NEAR_ME:
        szPromiseType = Localization::Lookup("LOC_NOTIFICATION_PROMISE_TYPE_SETTLING");
        break;
    case PromiseTypes::PROMISE_DONT_DIG_UP_MY_ARTIFACTS:
        szPromiseType = Localization::Lookup("LOC_NOTIFICATION_PROMISE_TYPE_ARTIFACTS");
        break;
    case PromiseTypes::PROMISE_DONT_SPY_ON_ME:
        szPromiseType = Localization::Lookup("LOC_NOTIFICATION_PROMISE_TYPE_SPYING");
        break;
    case PromiseTypes::PROMISE_DONT_CONVERT_MY_CITIES:
        szPromiseType = Localization::Lookup("LOC_NOTIFICATION_PROMISE_TYPE_RELIGIOUS");
        break;
    default:
        break;
    }

    if (bPledge) {
        blackboard.ChangeBrokenPledgesOn(eOtherPlayer, 1);
        Localization::String szToMessage =
            Localization::Lookup("LOC_NOTIFICATION_DIPLO_PLEDGE_TO_BROKEN_MESSAGE");
        Localization::String szToSummary =
            Localization::Lookup("LOC_NOTIFICATION_DIPLO_PLEDGE_TO_BROKEN_SUMMARY");
        szToSummary << owningPlayer.GetCivilizationDescription();
        szToSummary << szPromiseType;
        Reporting::Notification::Send(otherPlayer.GetID(), Reporting::Notification::Type(0xea548becu),
            ComponentID(otherPlayer.GetID(), 0, ComponentID::PLAYER), szToMessage, szToSummary);

        Localization::String szFromMessage =
            Localization::Lookup("LOC_NOTIFICATION_DIPLO_PLEDGE_FROM_BROKEN_MESSAGE");
        Localization::String szFromSummary =
            Localization::Lookup("LOC_NOTIFICATION_DIPLO_PLEDGE_FROM_BROKEN_SUMMARY");
        szFromSummary << otherPlayer.GetCivilizationDescription();
        szFromSummary << szPromiseType;
        Reporting::Notification::Send(owningPlayer.GetID(), Reporting::Notification::Type(0x1c2e5926u),
            ComponentID(owningPlayer.GetID(), 0, ComponentID::PLAYER), szFromMessage, szFromSummary);
    } else {
        blackboard.ChangeBrokenPromisesOn(eOtherPlayer, 1);
        Localization::String szToMessage =
            Localization::Lookup("LOC_NOTIFICATION_DIPLO_PROMISE_TO_BROKEN_MESSAGE");
        Localization::String szToSummary =
            Localization::Lookup("LOC_NOTIFICATION_DIPLO_PROMISE_TO_BROKEN_SUMMARY");
        szToSummary << owningPlayer.GetCivilizationDescription();
        szToSummary << szPromiseType;
        Reporting::Notification::Send(otherPlayer.GetID(), Reporting::Notification::Type(0x333ddd8fu),
            ComponentID(otherPlayer.GetID(), 0, ComponentID::PLAYER), szToMessage, szToSummary);

        Localization::String szFromMessage =
            Localization::Lookup("LOC_NOTIFICATION_DIPLO_PROMISE_FROM_BROKEN_MESSAGE");
        Localization::String szFromSummary =
            Localization::Lookup("LOC_NOTIFICATION_DIPLO_PROMISE_FROM_BROKEN_SUMMARY");
        szFromSummary << otherPlayer.GetCivilizationDescription();
        szFromSummary << szPromiseType;
        Reporting::Notification::Send(owningPlayer.GetID(), Reporting::Notification::Type(0xd0f64ceau),
            ComponentID(owningPlayer.GetID(), 0, ComponentID::PLAYER), szFromMessage, szFromSummary);

        Context::Globals::GetGame()->GetSignals().OnPromiseBroken.Dispatch(
            &GetPlayer(), &Context::Globals::GetPlayer(eOtherPlayer), ePromiseType);
        GameCore::Game::DiplomaticRelations::Edit().LogPromiseBroken(
            &GetPlayer(), &otherPlayer, ePromiseType, true);
    }
}

// Linux XP2 RVA 0x2ab03b0
void Diplomacy::OnPromiseBehaviorRepeated(PlayerTypes eOtherPlayer,
                                          PromiseTypes ePromiseType) {
    Instance& otherPlayer = Context::Globals::GetPlayer(eOtherPlayer);
    const Instance& owningPlayer = GetPlayer();
    const DiplomacyBlackboard& blackboard =
        Context::Globals::GetPlayer(owningPlayer.GetID()).GetDiplomacy().GetBlackboard();
    (void)blackboard;
    Localization::String szPromiseType;
    switch (ePromiseType) {
    case PromiseTypes::PROMISE_DONT_SETTLE_NEAR_ME:
        szPromiseType = Localization::Lookup("LOC_NOTIFICATION_PROMISE_TYPE_SETTLING");
        break;
    case PromiseTypes::PROMISE_DONT_DIG_UP_MY_ARTIFACTS:
        szPromiseType = Localization::Lookup("LOC_NOTIFICATION_PROMISE_TYPE_ARTIFACTS");
        break;
    case PromiseTypes::PROMISE_DONT_SPY_ON_ME:
        szPromiseType = Localization::Lookup("LOC_NOTIFICATION_PROMISE_TYPE_SPYING");
        break;
    case PromiseTypes::PROMISE_DONT_CONVERT_MY_CITIES:
        szPromiseType = Localization::Lookup("LOC_NOTIFICATION_PROMISE_TYPE_RELIGIOUS");
        break;
    default:
        break;
    }

    Localization::String szToMessage =
        Localization::Lookup("LOC_NOTIFICATION_DIPLO_NO_PROMISE_TO_BUT_REPEATED_MESSAGE");
    Localization::String szToSummary =
        Localization::Lookup("LOC_NOTIFICATION_DIPLO_NO_PROMISE_TO_BUT_REPEATED_SUMMARY");
    szToSummary << owningPlayer.GetCivilizationDescription();
    szToSummary << szPromiseType;
    Reporting::Notification::Send(otherPlayer.GetID(), Reporting::Notification::Type(0x333ddd8fu),
        ComponentID(otherPlayer.GetID(), 0, ComponentID::PLAYER), szToMessage, szToSummary);

    Localization::String szFromMessage =
        Localization::Lookup("LOC_NOTIFICATION_DIPLO_NO_PROMISE_FROM_BUT_REPEATED_MESSAGE");
    Localization::String szFromSummary =
        Localization::Lookup("LOC_NOTIFICATION_DIPLO_NO_PROMISE_FROM_BUT_REPEATED_SUMMARY");
    szFromSummary << otherPlayer.GetCivilizationDescription();
    szFromSummary << szPromiseType;
    Reporting::Notification::Send(owningPlayer.GetID(), Reporting::Notification::Type(0xd0f64ceau),
        ComponentID(owningPlayer.GetID(), 0, ComponentID::PLAYER), szFromMessage, szFromSummary);

    Context::Globals::GetGame()->GetSignals().OnPromiseBroken.Dispatch(
        &GetPlayer(), &Context::Globals::GetPlayer(eOtherPlayer), ePromiseType);
    GameCore::Game::DiplomaticRelations::Edit().LogPromiseBroken(
        &GetPlayer(), &otherPlayer, ePromiseType, false);
}

// Linux XP2 RVA 0x2ab0800
void Diplomacy::OnPromiseKept(PlayerTypes eOtherPlayer, PromiseTypes ePromiseType) {
    Instance& otherPlayer = Context::Globals::GetPlayer(eOtherPlayer);
    Instance& owningPlayer = EditPlayer();
    DiplomacyBlackboard& blackboard = owningPlayer.EditDiplomacy().EditBlackboard();
    bool bPledge = false;

    Localization::String szPromiseType;
    switch (ePromiseType) {
    case PromiseTypes::PLEDGE_KEEP_TROOPS_AWAY_FROM_ME:
        szPromiseType = Localization::Lookup("LOC_NOTIFICATION_PROMISE_TYPE_ON_BORDER");
        bPledge = true;
        break;
    case PromiseTypes::PROMISE_DONT_SETTLE_NEAR_ME:
        szPromiseType = Localization::Lookup("LOC_NOTIFICATION_PROMISE_TYPE_SETTLING");
        break;
    case PromiseTypes::PROMISE_DONT_DIG_UP_MY_ARTIFACTS:
        szPromiseType = Localization::Lookup("LOC_NOTIFICATION_PROMISE_TYPE_ARTIFACTS");
        break;
    case PromiseTypes::PROMISE_DONT_SPY_ON_ME:
        szPromiseType = Localization::Lookup("LOC_NOTIFICATION_PROMISE_TYPE_SPYING");
        break;
    case PromiseTypes::PROMISE_DONT_CONVERT_MY_CITIES:
        szPromiseType = Localization::Lookup("LOC_NOTIFICATION_PROMISE_TYPE_RELIGIOUS");
        break;
    default:
        break;
    }

    if (bPledge) {
        Localization::String szToMessage =
            Localization::Lookup("LOC_NOTIFICATION_DIPLO_PLEDGE_TO_KEPT_MESSAGE");
        Localization::String szToSummary =
            Localization::Lookup("LOC_NOTIFICATION_DIPLO_PLEDGE_TO_KEPT_SUMMARY");
        szToSummary << owningPlayer.GetCivilizationDescription();
        szToSummary << szPromiseType;
        Reporting::Notification::Send(otherPlayer.GetID(), Reporting::Notification::Type(0x56f0fe85u),
            ComponentID(otherPlayer.GetID(), 0, ComponentID::PLAYER), szToMessage, szToSummary);

        Localization::String szFromMessage =
            Localization::Lookup("LOC_NOTIFICATION_DIPLO_PLEDGE_FROM_KEPT_MESSAGE");
        Localization::String szFromSummary =
            Localization::Lookup("LOC_NOTIFICATION_DIPLO_PLEDGE_FROM_KEPT_SUMMARY");
        szFromSummary << otherPlayer.GetCivilizationDescription();
        szFromSummary << szPromiseType;
        Reporting::Notification::Send(owningPlayer.GetID(), Reporting::Notification::Type(0xaeef8a78u),
            ComponentID(owningPlayer.GetID(), 0, ComponentID::PLAYER), szFromMessage, szFromSummary);
        blackboard.ChangeKeptPledgesOn(otherPlayer.GetID(), 1);
    } else {
        Localization::String szToMessage =
            Localization::Lookup("LOC_NOTIFICATION_DIPLO_PROMISE_TO_KEPT_MESSAGE");
        Localization::String szToSummary =
            Localization::Lookup("LOC_NOTIFICATION_DIPLO_PROMISE_TO_KEPT_SUMMARY");
        szToSummary << owningPlayer.GetCivilizationDescription();
        szToSummary << szPromiseType;
        Reporting::Notification::Send(otherPlayer.GetID(), Reporting::Notification::Type(0x8a2e01b6u),
            ComponentID(otherPlayer.GetID(), 0, ComponentID::PLAYER), szToMessage, szToSummary);

        Localization::String szFromMessage =
            Localization::Lookup("LOC_NOTIFICATION_DIPLO_PROMISE_FROM_KEPT_MESSAGE");
        Localization::String szFromSummary =
            Localization::Lookup("LOC_NOTIFICATION_DIPLO_PROMISE_FROM_KEPT_SUMMARY");
        szFromSummary << otherPlayer.GetCivilizationDescription();
        szFromSummary << szPromiseType;
        Reporting::Notification::Send(owningPlayer.GetID(), Reporting::Notification::Type(0x7786dc1bu),
            ComponentID(owningPlayer.GetID(), 0, ComponentID::PLAYER), szFromMessage, szFromSummary);
        blackboard.ChangeKeptPromisesOn(otherPlayer.GetID(), 1);
        Context::Globals::GetGame()->GetSignals().OnPromiseKept.Dispatch(
            &GetPlayer(), &otherPlayer, ePromiseType);
        GameCore::Game::DiplomaticRelations::Edit().LogPromiseKept(
            &GetPlayer(), &otherPlayer, ePromiseType);
    }
}

// Linux XP2 RVA 0x2aadee0
void Diplomacy::OnWarDeclared(const Instance* declarer, const Instance* receiver,
                              WarTypes eWarType, bool) {
    if (declarer->GetID() == m_pPlayer->GetID() && declarer->IsMajor() &&
        receiver->IsMajor()) {
        m_iTurnLastWarInitiated = Context::Globals::GetGame()->GetCurrentGameTurn();
        ++m_iNumWarsDeclared;
        switch (eWarType) {
        case WarTypes::SURPRISE_WAR:
            ++m_iNumSurpriseWarsDeclared;
            m_iTurnLastSurpriseWarInitiated =
                Context::Globals::GetGame()->GetCurrentGameTurn();
            break;
        case WarTypes::PROTECTORATE_WAR:
            m_iTurnLastProtectorateWarInitiated =
                Context::Globals::GetGame()->GetCurrentGameTurn();
            break;
        case WarTypes::TERRITORIAL_WAR:
            m_iTurnLastTerritorialWarInitiated =
                Context::Globals::GetGame()->GetCurrentGameTurn();
            break;
        case WarTypes::LIBERATION_WAR:
            m_iTurnLastLiberationWarInitiated =
                Context::Globals::GetGame()->GetCurrentGameTurn();
            break;
        default:
            break;
        }
    }
    if (receiver->GetID() == m_pPlayer->GetID() && declarer->IsMajor() &&
        receiver->IsMajor()) {
        m_iTurnLastWarReceived = Context::Globals::GetGame()->GetCurrentGameTurn();
    }

    if (declarer->GetID() == m_pPlayer->GetID() || eWarType == WarTypes::DEFENSIVE_PACT ||
        eWarType == WarTypes::EMERGENCY_WAR) {
        return;
    }

    if (declarer->IsMajor() && HasDefensivePact(receiver->GetID()) &&
        !IsAtWarWith(declarer->GetID())) {
        DeclareWarOn(declarer->GetID(), WarTypes::DEFENSIVE_PACT, false, false, false);
    }

    if (eWarType == WarTypes::PROTECTORATE_WAR) {
        if (HasMet(declarer->GetID()) && !IsAtWarWith(declarer->GetID())) {
            EditPlayer().EditStats().ChangeMetCityStateWarCounts(declarer->GetID(), 1);
        }
    } else {
        if (HasMet(declarer->GetID()) && !IsAtWarWith(declarer->GetID())) {
            if (receiver->GetLevel() == CivilizationLevelTypes::CIVILIZATION_LEVEL_CITY_STATE) {
                EditPlayer().EditStats().ChangeMetCityStateWarCounts(declarer->GetID(), -1);
            }
        }
    }

    if (HasMet(declarer->GetID()) && declarer->IsMajor()) {
        const int grievanceScore =
            Game::DiplomaticRelations::Get().GetGrievanceScore(declarer->GetID(), receiver->GetID());
        int warmongerPoints =
            declarer->GetDiplomacy().ComputeDOWWarmongerPoints(receiver->GetID(), eWarType);
        if (GetPlayer().GetID() != receiver->GetID()) {
            if (receiver->IsMajor()) {
                if (grievanceScore < 0) {
                    warmongerPoints = warmongerPoints *
                        Context::Globals::GetParameters()->SHARE_WAR_GRIEVANCES_DEFENSIVE_PERCENT() /
                        100;
                }
                if (HasAllied(receiver->GetID())) {
                    warmongerPoints = warmongerPoints *
                        Context::Globals::GetParameters()->SHARE_WAR_GRIEVANCES_ALLY() / 100;
                } else if (HasDeclaredFriendship(receiver->GetID())) {
                    warmongerPoints = warmongerPoints *
                        Context::Globals::GetParameters()
                            ->SHARE_WAR_GRIEVANCES_DECLARED_FRIENDS() /
                        100;
                } else {
                    warmongerPoints = 0;
                }
            } else if (receiver->IsMinor()) {
                if (receiver->GetInfluence().GetSuzerain() == GetPlayer().GetID()) {
                    warmongerPoints =
                        Context::Globals::GetParameters()->GRIEVANCES_SUZERAIN_CITY_STATE_DOW();
                } else if (receiver->GetInfluence().GetTokensReceived(GetPlayer().GetID()) > 0) {
                    warmongerPoints =
                        Context::Globals::GetParameters()->GRIEVANCES_HAVE_ENVOYS_CITY_STATE_DOW();
                } else {
                    warmongerPoints = 0;
                }
            }
        }

        if (receiver->IsMajor() && warmongerPoints != 0) {
            const char* descriptionKey = "LOC_DIPLO_GRIEVANCE_LOG_WAR_DECLARED";
            const char* descriptionArgument = nullptr;
            if (GetPlayer().GetID() != receiver->GetID() && HasAllied(receiver->GetID())) {
                descriptionKey = "LOC_DIPLO_GRIEVANCE_LOG_WAR_DECLARED_ALLY";
                descriptionArgument = Context::Globals::GetConfiguration()
                    ->GetPlayerConfiguration(static_cast<unsigned int>(receiver->GetID()))
                    .GetCivilizationShortDescription();
            } else if (GetPlayer().GetID() != receiver->GetID() &&
                       HasDeclaredFriendship(receiver->GetID())) {
                descriptionKey = "LOC_DIPLO_GRIEVANCE_LOG_WAR_DECLARED_FRIEND";
                descriptionArgument = Context::Globals::GetConfiguration()
                    ->GetPlayerConfiguration(static_cast<unsigned int>(receiver->GetID()))
                    .GetCivilizationShortDescription();
            }
            ApplyGrievancesFromPlayer(declarer->GetID(), warmongerPoints, descriptionKey,
                                      descriptionArgument, false);
        } else if (receiver->IsMinor() && warmongerPoints != 0) {
            const char* descriptionArgument = Context::Globals::GetConfiguration()
                ->GetPlayerConfiguration(static_cast<unsigned int>(receiver->GetID()))
                .GetCivilizationShortDescription();
            ApplyGrievancesFromPlayer(declarer->GetID(), warmongerPoints,
                                      "LOC_DIPLO_GRIEVANCE_LOG_CITY_STATE_WAR_DECLARED",
                                      descriptionArgument, false);
        }

        if (GetPlayer().GetID() != receiver->GetID() && warmongerPoints != 0) {
            Localization::String szMessage =
                Localization::Lookup("LOC_DIPLOACTION_INTEL_GRIEVANCES");
            Localization::String szSummary =
                Localization::Lookup("LOC_NOTIFICATION_GRIEVANCES_AGAINST_YOU_SUMMARY");
            szSummary << declarer->GetCivilizationDescription();
            szSummary << receiver->GetCivilizationDescription();
            szSummary << warmongerPoints;
            Reporting::Value value(0xf06a2af2u, static_cast<int32>(declarer->GetID()));
            Reporting::Notification::Send(GetPlayer().GetID(), Reporting::Notification::Type(0x83c34d2au),
                                           szMessage, szSummary, value);
        }
    }

    if (GetPlayer().GetID() == receiver->GetID()) {
        bool promiseBroken = false;
        if (IsPromiseMade(declarer->GetID(), PromiseTypes::PLEDGE_KEEP_TROOPS_AWAY_FROM_ME,
                          nullptr, &promiseBroken, nullptr) && !promiseBroken) {
            BreakPromise(declarer->GetID(), PromiseTypes::PLEDGE_KEEP_TROOPS_AWAY_FROM_ME);
        }
    }
}

// Linux XP2 RVA 0x2aa8b60
static unsigned int ConvertAIDiplomaticActionID(GameCore::AI::DiplomaticActions action) {
    using Action = GameCore::Diplomacy::Deal::Item::ActionTypes;
    switch (static_cast<Action>(Types::GetHash(action))) {
    case Action::RESIDENT_EMBASSY:
        return 0xe7bac8f1u;
    case Action::DECLARE_FRIENDSHIP:
        return 0xc0b4a8bfu;
    case Action::DIPLOMATIC_DELEGATION:
        return 0xc08d3473u;
    case Action::ALLIANCE:
        return 0xcae88246u;
    case Action::MAKE_PEACE:
    case Action::DECLARE_WAR_MINOR_CIV:
    case Action::DECLARE_SURPRISE_WAR:
    case Action::DECLARE_FORMAL_WAR:
    case Action::DECLARE_HOLY_WAR:
    case Action::DECLARE_LIBERATION_WAR:
    case Action::DECLARE_RECONQUEST_WAR:
    case Action::DECLARE_PROTECTORATE_WAR:
    case Action::DECLARE_COLONIAL_WAR:
    case Action::DECLARE_TERRITORIAL_WAR:
    case Action::DECLARE_GOLDEN_AGE_WAR:
    case Action::DECLARE_WAR_OF_RETRIBUTION:
    case Action::DECLARE_IDEOLOGICAL_WAR:
        return 0x44001a67u;
    case Action::DENOUNCE:
        return 0x95fde458u;
    case Action::DEFENSIVE_PACT:
    case Action::JOINT_WAR:
    case Action::RESEARCH_AGREEMENT:
    case Action::DEMAND_TRIBUTE:
    case Action::REQUEST_ASSISTANCE:
    case Action::GIFT_UNIT:
    case Action::MILITARY_REQUEST:
    case Action::PROPOSE_TRADE:
    case Action::THIRD_PARTY_WAR:
        return 0x84e9dc8au;
    case Action::OPEN_BORDERS:
        return 0xb4f9542du;
    case Action::GRANT_INFLUENCE_TOKEN:
        return 0xffffffffu;
    default:
        return 0xffffffffu;
    }
}

} // namespace GameCore::Player

namespace GameCore::Player {

// Linux XP2 RVA 0x2aa3bf0
void Diplomacy::UpdateAvailableCasusBelli() {
    Localization::String szMessage =
        Localization::Lookup("LOC_NOTIFICATION_CASUS_BELLI_GAINED_MESSAGE");
    Localization::String szSummary;
    for (Instance * curPlayer : Manager::GetInstance().GetAliveMajors()) {
        const auto & kGameConfig = Context::Globals::GetContext()->GetConfiguration();
        const LeaderTypes eLeader =
            kGameConfig.GetPlayerConfiguration(static_cast<unsigned>(curPlayer->GetID()))
                .GetLeaderTypeID();
        const auto & kLeaders = Definitions::GetLeaderDefinitions();
        const auto * leader = kLeaders.Find(static_cast<unsigned>(eLeader));
        const PlayerTypes eOtherPlayer = curPlayer->GetID();
        if (!HasMet(eOtherPlayer)) continue;

        bool bValid = IsDiplomaticActionValid(
            AI::INDEX_DIPLOACTION_DECLARE_COLONIAL_WAR, eOtherPlayer, false, false, false,
            nullptr, true);
        if (bValid && !IsAtWarWith(eOtherPlayer) &&
            !m_aCasusBelliAvailable.edit()[static_cast<long>(eOtherPlayer)].m_bColonialWar) {
            szSummary = Localization::Lookup("LOC_NOTIFICATION_CASUS_BELLI_GAINED_SUMMARY");
            szSummary << Localization::Lookup("LOC_NOTIFICATION_WAR_TYPE_COLONIAL");
            szSummary << leader->GetName();
            Reporting::Notification::Type eType(0xa31e220bu);
            PlotCoord location;
            Reporting::Notification::Send(GetPlayer().GetID(), eType, location, szMessage,
                                          szSummary);
        }
        m_aCasusBelliAvailable.edit()[static_cast<long>(eOtherPlayer)].m_bColonialWar = bValid;

        bValid = IsDiplomaticActionValid(AI::INDEX_DIPLOACTION_DECLARE_HOLY_WAR, eOtherPlayer,
                                         false, false, false, nullptr, true);
        if (bValid && !IsAtWarWith(eOtherPlayer) &&
            !m_aCasusBelliAvailable.edit()[static_cast<long>(eOtherPlayer)].m_bHolyWar) {
            szSummary = Localization::Lookup("LOC_NOTIFICATION_CASUS_BELLI_GAINED_SUMMARY");
            szSummary << Localization::Lookup("LOC_NOTIFICATION_WAR_TYPE_HOLY");
            szSummary << leader->GetName();
            Reporting::Notification::Type eType(0xa31e220bu);
            PlotCoord location;
            Reporting::Notification::Send(GetPlayer().GetID(), eType, location, szMessage,
                                          szSummary);
        }
        m_aCasusBelliAvailable.edit()[static_cast<long>(eOtherPlayer)].m_bHolyWar = bValid;

        bValid = IsDiplomaticActionValid(AI::INDEX_DIPLOACTION_DECLARE_LIBERATION_WAR,
                                         eOtherPlayer, false, false, false, nullptr, true);
        if (bValid && !IsAtWarWith(eOtherPlayer) &&
            !m_aCasusBelliAvailable.edit()[static_cast<long>(eOtherPlayer)].m_bLiberationWar) {
            szSummary = Localization::Lookup("LOC_NOTIFICATION_CASUS_BELLI_GAINED_SUMMARY");
            szSummary << Localization::Lookup("LOC_NOTIFICATION_WAR_TYPE_LIBERATION");
            szSummary << leader->GetName();
            Reporting::Notification::Type eType(0xa31e220bu);
            PlotCoord location;
            Reporting::Notification::Send(GetPlayer().GetID(), eType, location, szMessage,
                                          szSummary);
        }
        m_aCasusBelliAvailable.edit()[static_cast<long>(eOtherPlayer)].m_bLiberationWar = bValid;

        bValid = IsDiplomaticActionValid(AI::INDEX_DIPLOACTION_DECLARE_PROTECTORATE_WAR,
                                         eOtherPlayer, false, false, false, nullptr, true);
        if (bValid && !IsAtWarWith(eOtherPlayer) &&
            !m_aCasusBelliAvailable.edit()[static_cast<long>(eOtherPlayer)].m_bProtectorateWar) {
            szSummary = Localization::Lookup("LOC_NOTIFICATION_CASUS_BELLI_GAINED_SUMMARY");
            szSummary << Localization::Lookup("LOC_NOTIFICATION_WAR_TYPE_PROTECTORATE");
            szSummary << leader->GetName();
            Reporting::Notification::Type eType(0xa31e220bu);
            PlotCoord location;
            Reporting::Notification::Send(GetPlayer().GetID(), eType, location, szMessage,
                                          szSummary);
        }
        m_aCasusBelliAvailable.edit()[static_cast<long>(eOtherPlayer)].m_bProtectorateWar = bValid;

        bValid = IsDiplomaticActionValid(AI::INDEX_DIPLOACTION_DECLARE_RECONQUEST_WAR,
                                         eOtherPlayer, false, false, false, nullptr, true);
        if (bValid &&
            !m_aCasusBelliAvailable.edit()[static_cast<long>(eOtherPlayer)].m_bReconquestWar) {
            szSummary = Localization::Lookup("LOC_NOTIFICATION_CASUS_BELLI_GAINED_SUMMARY");
            szSummary << Localization::Lookup("LOC_NOTIFICATION_WAR_TYPE_RECONQUEST");
            szSummary << leader->GetName();
            Reporting::Notification::Type eType(0xa31e220bu);
            PlotCoord location;
            Reporting::Notification::Send(GetPlayer().GetID(), eType, location, szMessage,
                                          szSummary);
        }
        m_aCasusBelliAvailable.edit()[static_cast<long>(eOtherPlayer)].m_bReconquestWar = bValid;

        bValid = IsDiplomaticActionValid(AI::INDEX_DIPLOACTION_DECLARE_TERRITORIAL_WAR,
                                         eOtherPlayer, false, false, false, nullptr, true);
        if (bValid && !IsAtWarWith(eOtherPlayer) &&
            !m_aCasusBelliAvailable.edit()[static_cast<long>(eOtherPlayer)].m_bTerritorialWar) {
            szSummary = Localization::Lookup("LOC_NOTIFICATION_CASUS_BELLI_GAINED_SUMMARY");
            szSummary << Localization::Lookup("LOC_NOTIFICATION_WAR_TYPE_TERRITORIAL_EXPANSION");
            szSummary << leader->GetName();
            Reporting::Notification::Type eType(0xa31e220bu);
            PlotCoord location;
            Reporting::Notification::Send(GetPlayer().GetID(), eType, location, szMessage,
                                          szSummary);
        }
        m_aCasusBelliAvailable.edit()[static_cast<long>(eOtherPlayer)].m_bTerritorialWar = bValid;

        bValid = IsDiplomaticActionValid(AI::INDEX_DIPLOACTION_DECLARE_GOLDEN_AGE_WAR,
                                         eOtherPlayer, false, false, false, nullptr, true);
        if (bValid && !IsAtWarWith(eOtherPlayer) &&
            !m_aCasusBelliAvailable.edit()[static_cast<long>(eOtherPlayer)].m_bGoldenAgeWar) {
            szSummary = Localization::Lookup("LOC_NOTIFICATION_CASUS_BELLI_GAINED_SUMMARY");
            szSummary << Localization::Lookup("LOC_NOTIFICATION_WAR_TYPE_GOLDEN_AGE");
            szSummary << leader->GetName();
            Reporting::Notification::Type eType(0xa31e220bu);
            PlotCoord location;
            Reporting::Notification::Send(GetPlayer().GetID(), eType, location, szMessage,
                                          szSummary);
        }
        m_aCasusBelliAvailable.edit()[static_cast<long>(eOtherPlayer)].m_bGoldenAgeWar = bValid;

        bValid = IsDiplomaticActionValid(AI::INDEX_DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION,
                                         eOtherPlayer, false, false, false, nullptr, true);
        if (bValid && !IsAtWarWith(eOtherPlayer) &&
            !m_aCasusBelliAvailable.edit()[static_cast<long>(eOtherPlayer)].m_bRetributionWar) {
            szSummary = Localization::Lookup("LOC_NOTIFICATION_CASUS_BELLI_GAINED_SUMMARY");
            szSummary << Localization::Lookup("LOC_NOTIFICATION_WAR_TYPE_RETRIBUTION");
            szSummary << leader->GetName();
            Reporting::Notification::Type eType(0xa31e220bu);
            PlotCoord location;
            Reporting::Notification::Send(GetPlayer().GetID(), eType, location, szMessage,
                                          szSummary);
        }
        m_aCasusBelliAvailable.edit()[static_cast<long>(eOtherPlayer)].m_bRetributionWar = bValid;

        bValid = IsDiplomaticActionValid(AI::INDEX_DIPLOACTION_DECLARE_IDEOLOGICAL_WAR,
                                         eOtherPlayer, false, false, false, nullptr, true);
        if (bValid && !IsAtWarWith(eOtherPlayer) &&
            !m_aCasusBelliAvailable.edit()[static_cast<long>(eOtherPlayer)].m_bIdeologicalWar) {
            szSummary = Localization::Lookup("LOC_NOTIFICATION_CASUS_BELLI_GAINED_SUMMARY");
            szSummary << Localization::Lookup("LOC_NOTIFICATION_WAR_TYPE_IDEOLOGICAL");
            szSummary << leader->GetName();
            Reporting::Notification::Type eType(0xa31e220bu);
            PlotCoord location;
            Reporting::Notification::Send(GetPlayer().GetID(), eType, location, szMessage,
                                          szSummary);
        }
        m_aCasusBelliAvailable.edit()[static_cast<long>(eOtherPlayer)].m_bIdeologicalWar = bValid;
    }
}

// Linux XP2 RVA 0x2aa5010
bool Diplomacy::CanDeclareWarOn(GameCore::PlayerTypes eRecipient, GameCore::WarTypes warType,
                                bool assumeDenouncement, bool assumeCause,
                                int denounceTurnsNeeded, Data::TypedVariantMap * pkResults) const {
    if (warType == WarTypes::SUZERAIN_WAR) {
        if (Manager::GetInstance().GetPlayer(eRecipient).IsFreeCities()) return false;
    } else if (IsAtWarWith(eRecipient)) {
        return false;
    }

    if (Rules::Players::Get().AreOnSameTeam(m_pPlayer->GetID(), eRecipient)) return false;

    AI::DiplomaticActions action = AI::DiplomaticActions::NO_DIPLOMATIC_ACTION;
    const char * szCasusBelliDescription = "";
    switch (warType) {
    case WarTypes::SURPRISE_WAR:
        action = AI::DiplomaticActions::DIPLOACTION_DECLARE_SURPRISE_WAR;
        break;
    case WarTypes::FORMAL_WAR:
    case WarTypes::JOINT_WAR:
        action = AI::DiplomaticActions::DIPLOACTION_DECLARE_FORMAL_WAR;
        break;
    case WarTypes::HOLY_WAR:
        action = AI::DiplomaticActions::DIPLOACTION_DECLARE_HOLY_WAR;
        szCasusBelliDescription = "LOC_CASUS_BELLI_HOLY_WAR_DESCRIPTION";
        break;
    case WarTypes::RECONQUEST_WAR:
        action = AI::DiplomaticActions::DIPLOACTION_DECLARE_RECONQUEST_WAR;
        szCasusBelliDescription = "LOC_CASUS_BELLI_RECONQUEST_WAR_DESCRIPTION";
        break;
    case WarTypes::LIBERATION_WAR:
        action = AI::DiplomaticActions::DIPLOACTION_DECLARE_LIBERATION_WAR;
        szCasusBelliDescription = "LOC_CASUS_BELLI_LIBERATION_WAR_DESCRIPTION";
        break;
    case WarTypes::PROTECTORATE_WAR:
        action = AI::DiplomaticActions::DIPLOACTION_DECLARE_PROTECTORATE_WAR;
        szCasusBelliDescription = "LOC_CASUS_BELLI_PROTECTORATE_WAR_DESCRIPTION";
        break;
    case WarTypes::COLONIAL_WAR:
        action = AI::DiplomaticActions::DIPLOACTION_DECLARE_COLONIAL_WAR;
        szCasusBelliDescription = "LOC_CASUS_BELLI_COLONIAL_WAR_DESCRIPTION";
        break;
    case WarTypes::TERRITORIAL_WAR:
        action = AI::DiplomaticActions::DIPLOACTION_DECLARE_TERRITORIAL_WAR;
        szCasusBelliDescription = "LOC_CASUS_BELLI_TERRITORIAL_WAR_DESCRIPTION";
        break;
    case WarTypes::GOLDEN_AGE_WAR:
        action = AI::DiplomaticActions::DIPLOACTION_DECLARE_GOLDEN_AGE_WAR;
        szCasusBelliDescription = "LOC_CASUS_BELLI_GOLDEN_AGE_WAR_DESCRIPTION";
        break;
    case WarTypes::WAR_OF_RETRIBUTION:
        action = AI::DiplomaticActions::DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION;
        szCasusBelliDescription = "LOC_CASUS_BELLI_WAR_OF_RETRIBUTION_DESCRIPTION";
        break;
    case WarTypes::IDEOLOGICAL_WAR:
        action = AI::DiplomaticActions::DIPLOACTION_DECLARE_IDEOLOGICAL_WAR;
        szCasusBelliDescription = "LOC_CASUS_BELLI_IDEOLOGICAL_WAR_DESCRIPTION";
        break;
    default:
        break;
    }

    const GameCore::Definition::DiplomaticAction * actionRef =
        Definitions::GetDiplomaticActionDefinitions().Find(static_cast<unsigned>(action));
    if (actionRef && denounceTurnsNeeded < 0)
        denounceTurnsNeeded = actionRef->GetDenouncementTurnsRequired();
    const char * szWarName = actionRef ? actionRef->GetName() : "";

    const int earliestWarTurn =
        Context::Globals::GetParameters()->DIPLOMACY_EARLIEST_MAJOR_DOW_TURN();
    const int currentTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    if (earliestWarTurn > currentTurn && Manager::GetInstance().GetPlayer(eRecipient).IsMajor()) {
        if (pkResults) {
            Localization::String szString =
                Localization::Lookup("LOC_DIPLOMACY_ACTION_FAILURE_REASON_WAR_TOO_EARLY");
            szString << szWarName;
            szString << Context::Globals::GetParameters()->DIPLOMACY_EARLIEST_MAJOR_DOW_TURN();
            Reporting::AddString(*pkResults, 0xbd03bdd8u, szString);
        }
        return false;
    }

    if (AreTeamsFriendly(eRecipient)) {
        if (pkResults) {
            Localization::String szString =
                Localization::Lookup("LOC_DIPLOMACY_ACTION_FAILURE_REASON_FRIENDLY_TEAM_MEMBERS");
            szString << szWarName;
            Reporting::AddString(*pkResults, 0xbd03bdd8u, szString);
        }
        return false;
    }

    const int denouncementTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    const int defaultDenouncementDelay = Rules::Economic::Get().AdjustForGameSpeed(
        Context::Globals::GetParameters()->DIPLOMACY_DENOUNCE_WAR_DELAY(),
        GameSpeed_ScalingTypes::SCALING_HALF);
    int denouncementCutoff = denouncementTurn;
    if (denounceTurnsNeeded >= 0) {
        denouncementCutoff = Context::Globals::GetGame()->GetCurrentGameTurn() - denounceTurnsNeeded;
    } else {
        denouncementCutoff -= defaultDenouncementDelay;
    }
    if (!assumeDenouncement && WarTypeNeedsDenouncement(warType) &&
        !HasBeenDenouncedBy(eRecipient) &&
        (!HasDenounced(eRecipient) ||
         m_iDenounced.get()[static_cast<long>(eRecipient)] > denouncementCutoff)) {
        if (pkResults) {
            Localization::String szString;
            if (HasBeenDenouncedBy(eRecipient) || HasDenounced(eRecipient)) {
                const Localization::String reason = Localization::Lookup(
                    "LOC_DIPLOMACY_ACTION_FAILURE_REASON_DENOUNCEMENT_TOO_RECENT");
                szString = reason;
                szString << szWarName;
                szString << denounceTurnsNeeded;
                szString << m_iDenounced.get()[static_cast<long>(eRecipient)] - denouncementCutoff;
            } else {
                const Localization::String reason = Localization::Lookup(
                    "LOC_DIPLOMACY_ACTION_FAILURE_REASON_NO_DENOUNCEMENT");
                szString = reason;
                szString << szWarName;
            }
            Reporting::AddString(*pkResults, 0xbd03bdd8u, szString);
        }
        return false;
    }

    if (HasDefensivePact(eRecipient)) {
        if (pkResults) {
            Localization::String szString =
                Localization::Lookup("LOC_DIPLOMACY_ACTION_FAILURE_REASON_DEFENSIVE_PACT");
            szString << szWarName;
            Reporting::AddString(*pkResults, 0xbd03bdd8u, szString);
        }
        return false;
    }
    if (static_cast<int>(AI::INDEX_DIPLOACTION_DECLARE_WAR_MINOR_CIV) < 0 &&
        !Manager::GetInstance().GetPlayer(eRecipient).IsMajor()) return false;
    if (GetBannedDiploActions(action) ||
        GetBannedDiploActionsSpecificCivilizations(
            action, Manager::GetInstance().GetPlayer(eRecipient).GetCivilizationType())) return false;

    const int minimumPeaceTurns = Rules::Economic::Get().AdjustForGameSpeed(
        Context::Globals::GetParameters()->DIPLOMACY_PEACE_MIN_TURNS(),
        GameSpeed_ScalingTypes::SCALING_HALF);
    const GameCore::Player::Instance & opponent = Manager::GetInstance().GetPlayer(eRecipient);
    bool meetsCause = true;
    if (!assumeCause) {
        switch (warType) {
        case WarTypes::NO_WAR:
        case WarTypes::EMERGENCY_WAR:
        case WarTypes::DEFENSIVE_PACT:
        case WarTypes::JOINT_WAR:
        case WarTypes::SURPRISE_WAR:
        case WarTypes::FORMAL_WAR:
            break;
        case WarTypes::SUZERAIN_WAR: {
            meetsCause = GetPlayer().GetInfluence().HasSuzerain();
            if (meetsCause) {
                const PlayerTypes suzerain = GetPlayer().GetInfluence().GetSuzerain();
                meetsCause = Manager::GetInstance().GetPlayer(suzerain).GetDiplomacy()
                                 .IsAtWarWith(eRecipient);
            }
            break;
        }
        case WarTypes::HOLY_WAR:
            meetsCause = HasCityConvertedBy(opponent.GetID());
            break;
        case WarTypes::RECONQUEST_WAR:
            meetsCause = opponent.GetDiplomacy().IsOccupyingOriginalCity(m_pPlayer->GetID());
            break;
        case WarTypes::LIBERATION_WAR:
            meetsCause = opponent.GetDiplomacy().IsOccupyingOriginalFriendCity(m_pPlayer->GetID());
            break;
        case WarTypes::PROTECTORATE_WAR:
            meetsCause = IsWarOnAlliedCityState(opponent.GetID());
            break;
        case WarTypes::COLONIAL_WAR: {
            const auto * colonialAction = Definitions::GetDiplomaticActionDefinitions().Find(
                Utilities::MakeHash("DIPLOACTION_DECLARE_COLONIAL_WAR"));
            meetsCause = GetEraLeadOver(opponent.GetID()) >=
                colonialAction->GetRequiresLeadXEras();
            break;
        }
        case WarTypes::TERRITORIAL_WAR:
            meetsCause = AreAdjacentEmpires(opponent.GetID());
            break;
        case WarTypes::GOLDEN_AGE_WAR: {
            const auto * actionRefXP1 = Definitions::GetDiplomaticAction_XP1Definitions().Find(
                static_cast<unsigned>(action));
            const auto * commemorationTypeRef = actionRefXP1
                ? actionRefXP1->GetRequiresGoldenAgeCommemorationTypeReference()
                : nullptr;
            meetsCause = commemorationTypeRef &&
                HasGoldenAgeWithCommemorationType(static_cast<CommemorationTypes>(
                    commemorationTypeRef->GetCollectionIndex()));
            break;
        }
        case WarTypes::WAR_OF_RETRIBUTION: {
            const auto * retributionAction = Definitions::GetDiplomaticActionDefinitions().Find(
                static_cast<unsigned>(AI::DiplomaticActions::DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION));
            if (!retributionAction) {
                meetsCause = false;
                break;
            }
            const int brokenPromiseTurn = GetBlackboard().GetBrokenPromiseTurn(eRecipient);
            if (brokenPromiseTurn < 0) {
                meetsCause = false;
                break;
            }
            const int currentGameTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
            const int turnsSinceBrokenPromise = currentGameTurn -
                GetBlackboard().GetBrokenPromiseTurn(eRecipient);
            const int duration = Rules::Economic::Get().AdjustForGameSpeed(
                retributionAction->GetDuration(), GameSpeed_ScalingTypes::SCALING_HALF);
            meetsCause = turnsSinceBrokenPromise < duration;
            break;
        }
        case WarTypes::IDEOLOGICAL_WAR: {
            const GameCore::GovernmentTypes myGovernment = GetPlayer().GetCulture().GetCurrentGovernment();
            const GameCore::GovernmentTypes opponentGovernment =
                opponent.GetCulture().GetCurrentGovernment();
            if (myGovernment == GameCore::GovernmentTypes(-1) ||
                opponentGovernment == GameCore::GovernmentTypes(-1) ||
                myGovernment == opponentGovernment) {
                meetsCause = false;
                break;
            }
            const auto & governments = Definitions::GetGovernmentDefinitions();
            const auto * myGovernmentRef = governments.Find(static_cast<unsigned>(myGovernment));
            const auto * opponentGovernmentRef =
                governments.Find(static_cast<unsigned>(opponentGovernment));
            if (!myGovernmentRef || !opponentGovernmentRef || !myGovernmentRef->GetTier() ||
                !opponentGovernmentRef->GetTier()) {
                meetsCause = false;
                break;
            }
            meetsCause = std::strcmp(myGovernmentRef->GetTier(), "Tier3") == 0 &&
                         std::strcmp(opponentGovernmentRef->GetTier(), "Tier3") == 0;
            break;
        }
        default:
            meetsCause = false;
            break;
        }
    }
    if (!meetsCause) {
        if (pkResults) {
            Localization::String szString =
                Localization::Lookup("LOC_DIPLOMACY_ACTION_FAILURE_REASON_CASUS_BELLI_NOT_MET");
            szString << szWarName;
            szString << szCasusBelliDescription;
            Reporting::AddString(*pkResults, 0xbd03bdd8u, szString);
        }
        return false;
    }

    if (GetAtWarChangeTurn(eRecipient) == -1) return true;
    const int currentGameTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    const int earliestWarTurnAfterPeace = GetAtWarChangeTurn(eRecipient) + minimumPeaceTurns;
    if (earliestWarTurnAfterPeace <= currentGameTurn) return true;
    if (pkResults) {
        Localization::String szString =
            Localization::Lookup("LOC_DIPLOMACY_ACTION_FAILURE_REASON_PEACE_TOO_RECENT");
        szString << szWarName;
        szString << minimumPeaceTurns;
        szString << GetAtWarChangeTurn(eRecipient) + minimumPeaceTurns - currentGameTurn;
        Reporting::AddString(*pkResults, 0xbd03bdd8u, szString);
    }
    return false;
}

// Linux XP2 RVA 0x2aa5c00
void Diplomacy::IndividualDeclareWarOn(GameCore::PlayerTypes eRecipient,
                                       GameCore::WarTypes warType, bool isTeamWar,
                                       bool bIsJointWar) {
    if (!isTeamWar && !CanDeclareWarOn(eRecipient, warType, false, false, -1, nullptr)) return;

    Instance & recipient = Context::Globals::GetPlayer(eRecipient);
    Game::DiplomaticRelations::Edit().SetAtWar(GetPlayer().GetID(), eRecipient, warType);

    SetHasDelegationAt(eRecipient, false);
    recipient.EditDiplomacy().SetHasDelegationAt(GetPlayer().GetID(), false);
    SetHasEmbassyAt(eRecipient, false);
    recipient.EditDiplomacy().SetHasEmbassyAt(GetPlayer().GetID(), false);
    RecheckVisibilityOn(eRecipient);
    recipient.EditDiplomacy().RecheckVisibilityOn(GetPlayer().GetID());

    Governors & kGovernors = Governors::Edit(m_pPlayer->GetID());
    Cities & recipientCities = recipient.EditCities();
    for (auto& city : recipientCities) {
        Governor::Instance * governor = kGovernors.EditAssignedGovernor(&city);
        if (governor && governor->GetOwner() == m_pPlayer->GetID())
            kGovernors.UnassignGovernor(governor, false, true);
    }

    Governors & kRecipientGovernors = Governors::Edit(recipient);
    Cities & playerCities = m_pPlayer->EditCities();
    for (auto& city : playerCities) {
        Governor::Instance * governor = kRecipientGovernors.EditAssignedGovernor(&city);
        if (governor && governor->GetOwner() == recipient.GetID())
            kRecipientGovernors.UnassignGovernor(governor, false, true);
    }

    if (recipient.GetInfluence().CanReceiveInfluence())
        recipient.EditInfluence().BlockInfluenceFrom(GetPlayer().GetID());

    Context::Globals::GetGame()->GetSignals().OnWarDeclared.Dispatch(
        m_pPlayer.edit(), &recipient, warType, bIsJointWar);

    Localization::String szMessage = Localization::Lookup("LOC_NOTIFICATION_DECLARE_WAR_MESSAGE");
    Localization::String szSummary = Localization::Lookup("LOC_NOTIFICATION_DECLARE_WAR_SUMMARY");
    szSummary << GetPlayer().GetName();
    szSummary << recipient.GetName();

    for (Instance * curPlayer : Context::Globals::GetPlayerManager().GetAlive()) {
        const PlayerTypes playerID = curPlayer->GetID();
        if (playerID != GetPlayer().GetID() && playerID != eRecipient &&
            (!curPlayer->GetDiplomacy().HasMet(GetPlayer().GetID()) ||
             !curPlayer->GetDiplomacy().HasMet(eRecipient))) continue;

        Reporting::Notification::Type eType(0x2e66c50cu);
        if (!recipient.IsMajor() || !m_pPlayer->IsMajor())
            eType = Reporting::Notification::Type(0xb3eff359u);

        Reporting::Notification::Send(playerID, eType, szMessage, szSummary,
            Reporting::Value(0xf06a2af2u, static_cast<int>(GetPlayer().GetID())),
            Reporting::Value(0x876d1a64u, static_cast<int>(eRecipient)));
    }

    Reporting::Event::Send(Reporting::Event::Type(0x7dddaff1u),
                           static_cast<int>(GetPlayer().GetID()), static_cast<int>(eRecipient));
}

// Linux XP2 RVA 0x2aa2f80
void Diplomacy::ApplyWarWeariness() {
    int iExcessAmenityLosses = 0;
    m_aWarWearinessAllocations.edit().clear();
    if (Context::Globals::GetParameters()->WAR_WEARINESS_POINTS_FOR_AMENITY_LOSS() <= 0) return;

    eastl::vector<PlayerTypes> aCivsAtWarWith;
    eastl::vector<PlayerTypes> aNoLongerFightingCivs;
    for (auto* const& player : Manager::GetInstance().GetAliveMajors()) {
        if (player->GetID() == GetPlayer().GetID()) continue;
        if (IsAtWarWith(player->GetID())) {
            if (GetWarWearinessFrom(player->GetID()) > 0)
                aCivsAtWarWith.push_back(player->GetID());
        } else {
            if (GetWarWearinessFrom(player->GetID()) > 0)
                aNoLongerFightingCivs.push_back(player->GetID());
        }
    }

    eastl::sort(aCivsAtWarWith.begin(), aCivsAtWarWith.end(),
                [this](PlayerTypes a, PlayerTypes b) {
                    return GetWarWearinessFrom(a) > GetWarWearinessFrom(b);
                });
    eastl::sort(aNoLongerFightingCivs.begin(), aNoLongerFightingCivs.end(),
                [this](PlayerTypes a, PlayerTypes b) {
                    return GetWarWearinessFrom(a) > GetWarWearinessFrom(b);
                });

    for (PlayerTypes ePlayer : aCivsAtWarWith) {
        const int iWeariness = GetWarWearinessFrom(ePlayer);
        int iLoss = iWeariness / Context::Globals::GetParameters()->WAR_WEARINESS_POINTS_FOR_AMENITY_LOSS();
        if (iLoss > 0) {
            eastl::vector<unsigned int> aFormerCities;
            for (const City::Instance& city : GetPlayer().GetCities()) {
                if (city.GetOriginalOwner() == ePlayer) aFormerCities.push_back(city.GetID());
            }
            eastl::sort(aFormerCities.begin(), aFormerCities.end(),
                        [this](unsigned int a, unsigned int b) {
                            return GetPlayer().GetCities().Find(a)->GetPopulation() >
                                   GetPlayer().GetCities().Find(b)->GetPopulation();
                        });

            for (unsigned int cityID : aFormerCities) {
                const int iPopulation = GetPlayer().GetCities().Find(cityID)->GetPopulation();
                const int iRequiredAmenities = Rules::Economic::Get().GetAmenitiesNeeded(iPopulation);
                if (iRequiredAmenities > 0) {
                    CityWarWeariness record;
                    record.m_cityID = cityID;
                    record.m_iAmenitiesLost = (std::min)(iRequiredAmenities +
                        Context::Globals::GetParameters()->WAR_WEARINESS_LOSS_OVER_REQ_AMENITIES_AT_WAR_CITY(), iLoss);
                    m_aWarWearinessAllocations.edit().push_back(record);
                    iLoss -= record.m_iAmenitiesLost;
                    if (iLoss <= 0) break;
                }
            }
            iExcessAmenityLosses += iLoss;
        }
    }

    for (PlayerTypes ePlayer : aNoLongerFightingCivs) {
        const int iWeariness = GetWarWearinessFrom(ePlayer);
        int iLoss = iWeariness / Context::Globals::GetParameters()->WAR_WEARINESS_POINTS_FOR_AMENITY_LOSS();
        if (iLoss > 0) {
            eastl::vector<unsigned int> aFormerCities;
            for (const City::Instance& city : GetPlayer().GetCities()) {
                if (city.GetOriginalOwner() == ePlayer) aFormerCities.push_back(city.GetID());
            }
            eastl::sort(aFormerCities.begin(), aFormerCities.end(),
                        [this](unsigned int a, unsigned int b) {
                            return GetPlayer().GetCities().Find(a)->GetPopulation() >
                                   GetPlayer().GetCities().Find(b)->GetPopulation();
                        });

            for (unsigned int cityID : aFormerCities) {
                const int iPopulation = GetPlayer().GetCities().Find(cityID)->GetPopulation();
                const int iRequiredAmenities = Rules::Economic::Get().GetAmenitiesNeeded(iPopulation);
                if (iRequiredAmenities > 0) {
                    CityWarWeariness record;
                    record.m_cityID = cityID;
                    record.m_iAmenitiesLost = (std::min)(iRequiredAmenities +
                        Context::Globals::GetParameters()->WAR_WEARINESS_LOSS_OVER_REQ_AMENITIES_NONFOUNDED_CITY(), iLoss);
                    m_aWarWearinessAllocations.edit().push_back(record);
                    iLoss -= record.m_iAmenitiesLost;
                    if (iLoss <= 0) break;
                }
            }
            iExcessAmenityLosses += iLoss;
        }
    }

    if (iExcessAmenityLosses <= 0) return;

    eastl::vector<unsigned int> aNonOriginalCities;
    for (const City::Instance& city : GetPlayer().GetCities()) {
        const PlayerTypes eOriginalOwner = city.GetOriginalOwner();
        if (eOriginalOwner == GetPlayer().GetID()) continue;
        if (eastl::find(aCivsAtWarWith.begin(), aCivsAtWarWith.end(), eOriginalOwner) !=
            aCivsAtWarWith.end()) continue;
        if (eastl::find(aNoLongerFightingCivs.begin(), aNoLongerFightingCivs.end(), eOriginalOwner) !=
            aNoLongerFightingCivs.end()) continue;
        aNonOriginalCities.push_back(city.GetID());
    }
    eastl::sort(aNonOriginalCities.begin(), aNonOriginalCities.end(),
                [this](unsigned int a, unsigned int b) {
                    return GetPlayer().GetCities().Find(a)->GetPopulation() >
                           GetPlayer().GetCities().Find(b)->GetPopulation();
                });

    for (unsigned int cityID : aNonOriginalCities) {
        const int iPopulation = GetPlayer().GetCities().Find(cityID)->GetPopulation();
        const int iRequiredAmenities = Rules::Economic::Get().GetAmenitiesNeeded(iPopulation);
        if (iRequiredAmenities > 0) {
            CityWarWeariness record;
            record.m_cityID = cityID;
            record.m_iAmenitiesLost = (std::min)(iRequiredAmenities +
                Context::Globals::GetParameters()->WAR_WEARINESS_LOSS_OVER_REQ_AMENITIES_NONFOUNDED_CITY(), iExcessAmenityLosses);
            m_aWarWearinessAllocations.edit().push_back(record);
            iExcessAmenityLosses -= record.m_iAmenitiesLost;
            if (iExcessAmenityLosses <= 0) break;
        }
    }

    if (iExcessAmenityLosses <= 0) return;

    eastl::vector<unsigned int> aOriginalCities;
    for (const City::Instance& city : GetPlayer().GetCities()) {
        if (city.GetOriginalOwner() == GetPlayer().GetID()) aOriginalCities.push_back(city.GetID());
    }
    eastl::sort(aOriginalCities.begin(), aOriginalCities.end(),
                [this](unsigned int a, unsigned int b) {
                    return GetPlayer().GetCities().Find(a)->GetPopulation() >
                           GetPlayer().GetCities().Find(b)->GetPopulation();
                });

    for (unsigned int cityID : aOriginalCities) {
        const int iPopulation = GetPlayer().GetCities().Find(cityID)->GetPopulation();
        const int iRequiredAmenities = Rules::Economic::Get().GetAmenitiesNeeded(iPopulation);
        if (iRequiredAmenities > 0) {
            CityWarWeariness record;
            record.m_cityID = cityID;
            record.m_iAmenitiesLost = (std::min)(iRequiredAmenities +
                Context::Globals::GetParameters()->WAR_WEARINESS_LOSS_OVER_REQ_AMENITIES_FOUNDED_CITY(), iExcessAmenityLosses);
            m_aWarWearinessAllocations.edit().push_back(record);
            iExcessAmenityLosses -= record.m_iAmenitiesLost;
            if (iExcessAmenityLosses <= 0) break;
        }
    }
}

// Linux XP2 RVA 0x2aa7970
bool Diplomacy::IsDiplomaticActionValid(GameCore::AI::DiplomaticActions action,
                                        GameCore::PlayerTypes eTargetPlayer, bool,
                                        bool assumeDenouncement, bool assumeCorrectState,
                                        Data::TypedVariantMap * pkResults,
                                        bool checkNotifications) const {
    action = Types::GetIndex(action);
    const Game::Instance& kGame = Game::GetInstance();
    if (GetPlayer().IsHuman() && kGame.IsPaused() && checkNotifications) return false;

    const Instance& opponent = Context::Globals::GetPlayer(eTargetPlayer);
    const auto & diplomaticActionDefinitions = Definitions::GetDiplomaticActionDefinitions();
    const auto & diplomaticActionXP1Definitions = Definitions::GetDiplomaticAction_XP1Definitions();
    const auto & diplomaticActionXP2Definitions = Definitions::GetDiplomaticAction_XP2Definitions();
    const auto * actionRef =
        diplomaticActionDefinitions.Find(static_cast<unsigned>(action));
    if (!actionRef) return false;

    const auto * actionRefXP1 =
        diplomaticActionXP1Definitions.Find(actionRef->GetDiplomaticActionTypeHash());
    const auto * actionRefXP2 =
        diplomaticActionXP2Definitions.Find(actionRef->GetDiplomaticActionTypeHash());
    const auto & civicDefinitions = Definitions::GetCivicDefinitions();
    const auto & technologyDefinitions = Definitions::GetTechnologyDefinitions();

    if (actionRef->GetInitiatorPrereqCivic()) {
        const auto * civicRef = civicDefinitions.Find(
            Utilities::MakeHash(actionRef->GetInitiatorPrereqCivic()));
        if (!GetPlayer().GetCulture().HasCivic(static_cast<CivicTypes>(civicRef->GetCollectionIndex()))) {
            CivicTypes eOverrideCivic = static_cast<CivicTypes>(-1);
            TechTypes eOverrideTech = static_cast<TechTypes>(-1);
            const auto eAction = static_cast<AI::DiplomaticActions>(actionRef->GetCollectionIndex());
            if (!GetDiploActionPrereqOverride(eAction, eOverrideCivic, eOverrideTech)) return false;
            if (eOverrideCivic == static_cast<CivicTypes>(-1) ||
                !GetPlayer().GetCulture().HasCivic(eOverrideCivic)) return false;
        }
    }

    if (actionRef->GetTargetPrereqCivic()) {
        const auto * civicRef = civicDefinitions.Find(
            Utilities::MakeHash(actionRef->GetTargetPrereqCivic()));
        if (!opponent.GetCulture().HasCivic(static_cast<CivicTypes>(civicRef->GetCollectionIndex())))
            return false;
    }

    if (actionRef->GetInitiatorObsoleteCivic()) {
        const auto * civicRef = civicDefinitions.Find(
            Utilities::MakeHash(actionRef->GetInitiatorObsoleteCivic()));
        if (GetPlayer().GetCulture().HasCivic(static_cast<CivicTypes>(civicRef->GetCollectionIndex())))
            return false;
    }

    if (actionRef->GetInitiatorPrereqTech()) {
        const auto * techRef = technologyDefinitions.Find(
            Utilities::MakeHash(actionRef->GetInitiatorPrereqTech()));
        if (!GetPlayer().GetTechs().HasTech(static_cast<TechTypes>(techRef->GetCollectionIndex()))) {
            CivicTypes eOverrideCivic = static_cast<CivicTypes>(-1);
            TechTypes eOverrideTech = static_cast<TechTypes>(-1);
            const auto eAction = static_cast<AI::DiplomaticActions>(actionRef->GetCollectionIndex());
            if (!GetDiploActionPrereqOverride(eAction, eOverrideCivic, eOverrideTech)) return false;
            if (eOverrideTech == static_cast<TechTypes>(-1) ||
                !GetPlayer().GetTechs().HasTech(eOverrideTech)) return false;
        }
    }

    if (actionRef->GetTargetPrereqTech()) {
        const auto * techRef = technologyDefinitions.Find(
            Utilities::MakeHash(actionRef->GetTargetPrereqTech()));
        if (!opponent.GetTechs().HasTech(static_cast<TechTypes>(techRef->GetCollectionIndex())))
            return false;
    }

    if (actionRef->IsNoCurrentDelegation() && HasDelegationAt(eTargetPlayer)) return false;
    if (actionRef->IsNoCurrentEmbassy() && HasEmbassyAt(eTargetPlayer)) return false;
    if (actionRef->IsNoCurrentOpenBorders() &&
        opponent.GetDiplomacy().HasOpenBordersFrom(GetPlayer().GetID())) return false;
    if (actionRef->IsNoCurrentDenunciation() && HasDenounced(eTargetPlayer)) return false;
    if (actionRef->IsNoCurrentDOF() && HasDeclaredFriendship(eTargetPlayer)) return false;
    if (actionRef->IsNoCurrentResearchAgreement() &&
        GetResearchAgreementTech(eTargetPlayer) != static_cast<TechTypes>(-1)) return false;
    if (actionRef->IsNoCurrentDefensivePact() &&
        (HasDefensivePact(eTargetPlayer) ||
         GetPlayer().GetTeam() == Context::Globals::GetPlayer(eTargetPlayer).GetTeam())) return false;
    if (actionRef->IsRequiresAlliance() && !HasAllied(eTargetPlayer)) return false;
    if (actionRefXP1 && actionRefXP1->IsRequiresAllianceSoonToEnd() &&
        GetAllianceTurnsUntilEnd(eTargetPlayer) > 5) return false;
    if (HasAllied(eTargetPlayer) && actionRefXP1 && actionRefXP1->GetAllianceType()) return false;
    if (actionRef->IsRequiresTeamMembership() &&
        GetPlayer().GetTeam() != Context::Globals::GetPlayer(eTargetPlayer).GetTeam()) return false;

    const int iCost = Rules::Economic::Get().GetDiplomaticActionCost(
        actionRef->GetDiplomaticActionTypeHash());
    if (GetPlayer().GetTreasury().GetGoldBalance().AsInt() < iCost) {
        if (!pkResults) return false;
        Localization::String szString = Localization::Lookup(
            "LOC_DIPLOMACY_ACTION_FAILURE_REASON_INSUFFICIENT_GOLD");
        szString << actionRef->GetName();
        szString << iCost;
        Reporting::AddString(*pkResults, 0xbd03bdd8u, szString);
        return false;
    }

    using Action = AI::DiplomaticActions;
    WarTypes warType = WarTypes::NO_WAR;
    switch (static_cast<Action>(actionRef->GetTypeHash())) {
    case Action::DIPLOACTION_DECLARE_WAR_MINOR_CIV:
    case Action::DIPLOACTION_DECLARE_SURPRISE_WAR:
        warType = WarTypes::SURPRISE_WAR;
        break;
    case Action::DIPLOACTION_DECLARE_COLONIAL_WAR:
        warType = WarTypes::COLONIAL_WAR;
        break;
    case Action::DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION:
        warType = WarTypes::WAR_OF_RETRIBUTION;
        break;
    case Action::DIPLOACTION_DECLARE_LIBERATION_WAR:
        warType = WarTypes::LIBERATION_WAR;
        break;
    case Action::DIPLOACTION_DECLARE_RECONQUEST_WAR:
        warType = WarTypes::RECONQUEST_WAR;
        break;
    case Action::DIPLOACTION_DECLARE_FORMAL_WAR:
        warType = WarTypes::FORMAL_WAR;
        break;
    case Action::DIPLOACTION_DECLARE_PROTECTORATE_WAR:
        warType = WarTypes::PROTECTORATE_WAR;
        break;
    case Action::DIPLOACTION_DECLARE_HOLY_WAR:
        warType = WarTypes::HOLY_WAR;
        break;
    case Action::DIPLOACTION_DECLARE_GOLDEN_AGE_WAR:
        warType = WarTypes::GOLDEN_AGE_WAR;
        break;
    case Action::DIPLOACTION_DECLARE_TERRITORIAL_WAR:
        warType = WarTypes::TERRITORIAL_WAR;
        break;
    case Action::DIPLOACTION_DECLARE_IDEOLOGICAL_WAR:
        warType = WarTypes::IDEOLOGICAL_WAR;
        break;
    default:
        break;
    }
    const int denouncementTurnsNeeded = actionRef->GetDenouncementTurnsRequired();
    if (warType != WarTypes::NO_WAR && !CanDeclareWarOn(eTargetPlayer, warType, assumeDenouncement,
                                                       false, denouncementTurnsNeeded, pkResults)) return false;

    bool validInState = false;
    const int eState = m_pPlayer->GetDiplomaticAI().GetDiplomaticStateIndex(eTargetPlayer);
    if (eState < 0) return false;
    if (static_cast<Action>(actionRef->GetTypeHash()) != Action::DIPLOACTION_VIEW_TRADE &&
        static_cast<Action>(actionRef->GetTypeHash()) != Action::DIPLOACTION_VIEW_DEMAND_TRIBUTE) {
        const auto& state = Definitions::GetDiplomaticStateDefinitions().At(static_cast<unsigned>(eState));
        const auto& stateActions = state->GetValidActions();
        for (const auto* stateAction : stateActions) {
            if (stateAction->GetDiplomaticActionReference()->GetCollectionIndex() ==
                static_cast<unsigned>(action)) {
                if (!stateAction->IsTeamOnly() || HasPermanentAlliance(eTargetPlayer)) {
                    validInState = true;
                    break;
                }
            }
        }
        if (!validInState && !assumeCorrectState &&
            m_pPlayer->IsMajor() == opponent.IsMajor()) return false;
    }

    if (actionRefXP1 && actionRefXP1->GetAllianceType()) {
        const AllianceTypes eAlliance = static_cast<AllianceTypes>(
            actionRefXP1->GetAllianceReference()->GetCollectionIndex());
        if (GetPlayerWithAllianceType(eAlliance) != PlayerTypes::NO_PLAYER) {
            if (!pkResults) return false;
            Localization::String szString = Localization::Lookup(
                "LOC_DIPLOACTION_INVALID_REASON_YOU_HAVE_THIS_ALLIANCE");
            Reporting::AddString(*pkResults, 0xbd03bdd8u, szString);
            return false;
        }
        if (opponent.GetDiplomacy().GetPlayerWithAllianceType(eAlliance) != PlayerTypes::NO_PLAYER) {
            if (!pkResults) return false;
            Localization::String szString = Localization::Lookup(
                "LOC_DIPLOACTION_INVALID_REASON_THEY_HAVE_THIS_ALLIANCE");
            szString << opponent.GetName();
            Reporting::AddString(*pkResults, 0xbd03bdd8u, szString);
            return false;
        }
    }

    if (static_cast<Action>(actionRef->GetTypeHash()) == Action::DIPLOACTION_MAKE_PEACE ||
        static_cast<Action>(actionRef->GetTypeHash()) == Action::DIPLOACTION_PROPOSE_PEACE_DEAL)
        return CanMakePeaceWith(eTargetPlayer, false, pkResults);

    if (actionRef->IsRequiresConvertedCity() &&
        !HasCityConvertedBy(opponent.GetID())) return false;
    if (actionRef->IsRequiresOccupiedCity() &&
        !opponent.GetDiplomacy().IsOccupyingOriginalCity(GetPlayer().GetID())) return false;
    if (actionRef->IsRequiresOccupiedFriendlyCity() &&
        !opponent.GetDiplomacy().IsOccupyingOriginalFriendCity(GetPlayer().GetID())) return false;
    if (actionRef->IsRequiresWarOnAlliedCityState() && !IsWarOnAlliedCityState(opponent.GetID()))
        return false;
    if (actionRef->GetRequiresLeadXEras() > 0) {
        const int requiredLead = actionRef->GetRequiresLeadXEras();
        if (GetEraLeadOver(eTargetPlayer) < requiredLead) return false;
    }
    if (actionRef->IsRequiresAdjacentEmpires() && !AreAdjacentEmpires(eTargetPlayer)) return false;

    const auto * actionRefForGoldenAge =
        Definitions::GetDiplomaticAction_XP1Definitions().Find(actionRef->GetTypeHash());
    const auto * goldenAgeType = actionRefForGoldenAge
        ? actionRefForGoldenAge->GetRequiresGoldenAgeCommemorationTypeReference() : nullptr;
    if (goldenAgeType &&
        !HasGoldenAgeWithCommemorationType(static_cast<CommemorationTypes>(
            goldenAgeType->GetCollectionIndex()))) return false;

    if (GetBannedDiploActions(action) ||
        GetBannedDiploActionsSpecificCivilizations(action, opponent.GetCivilizationType()))
        return false;

    int iTurnPromiseMade = -1;
    bool bPromiseBroken = false;
    PromiseTypes ePromiseType = PromiseTypes::NO_PROMISE;
    switch (static_cast<Action>(actionRef->GetTypeHash())) {
    case Action::DIPLOACTION_KEEP_PROMISE_DONT_SPY:
        ePromiseType = PromiseTypes::PROMISE_DONT_SPY_ON_ME;
        break;
    case Action::DIPLOACTION_KEEP_PROMISE_DONT_CONVERT:
        ePromiseType = PromiseTypes::PROMISE_DONT_CONVERT_MY_CITIES;
        break;
    case Action::DIPLOACTION_KEEP_PROMISE_DONT_DIG_ARTIFACTS:
        ePromiseType = PromiseTypes::PROMISE_DONT_DIG_UP_MY_ARTIFACTS;
        break;
    case Action::DIPLOACTION_KEEP_PROMISE_DONT_SETTLE_TOO_NEAR:
        ePromiseType = PromiseTypes::PROMISE_DONT_SETTLE_NEAR_ME;
        break;
    default:
        break;
    }
    if (ePromiseType != PromiseTypes::NO_PROMISE) {
        const bool bPromiseMade = IsPromiseMade(eTargetPlayer, ePromiseType, &iTurnPromiseMade,
                                                &bPromiseBroken, nullptr);
        if (bPromiseMade) {
            if (GetIncursionsSince(eTargetPlayer, ePromiseType, iTurnPromiseMade, nullptr) <= 0) return false;
        } else {
            GetLastPromiseMade(eTargetPlayer, ePromiseType, &iTurnPromiseMade, nullptr);
            if (GetIncursionsSince(eTargetPlayer, ePromiseType, iTurnPromiseMade, nullptr) <= 0) return false;
        }
    }

    if (actionRefXP2) {
        if (actionRefXP2->GetFavorCost() > Congress::Get(GetPlayer().GetID()).GetDiplomaticFavor()) {
            if (!pkResults) return false;
            Localization::String szString = Localization::Lookup(
                "LOC_DIPLOMACY_ACTION_FAILURE_REASON_INSUFFICIENT_FAVOR");
            szString << actionRef->GetName();
            szString << actionRefXP2->GetFavorCost();
            Reporting::AddString(*pkResults, 0xbd03bdd8u, szString);
            return false;
        }
        if (actionRefXP2->GetRequiredPromise()) {
            int iPromiseTurn = 0;
            bool isBroken = false;
            bool isSkipped = false;
            if (!IsPromiseMade(eTargetPlayer,
                               static_cast<PromiseTypes>(actionRefXP2->GetRequiredPromiseHash()),
                               &iPromiseTurn, &isBroken, &isSkipped) &&
                (isSkipped || isBroken)) return false;
        }
    }

    if (!GameCore::Diplomacy::Manager::IsActionAllowed(
            static_cast<GameCore::Diplomacy::Action::Types::Type>(
                ConvertAIDiplomaticActionID(action)), {}))
        return false;
    if (checkNotifications && HasPendingNotificationForAction(action, eTargetPlayer)) return false;
    return true;
}

} // namespace GameCore::Player
