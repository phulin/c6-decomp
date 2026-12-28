#pragma once
#include "GameCore/Barbarian/ClansManager.hpp"
#include "RecycledIDContainer.inl"
#include "GameCore/Context/Logging.inl"
#include "GameCore/Context/Parameters.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "FixedPointT.inl"
#include "FAutoVariableAccess.inl"
#include "GameCore/Barbarian/Manager.inl"
#include "Data/TypedVariant.hpp"
#include "GameCore/Definition/Unit.inl"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/Control/UnitEvaluator.hpp"
#include "GameCore/AI/Governors.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/RegionEvaluator.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/InitializationParameters.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/BarbarianAttackForce.hpp"
#include "GameCore/Definition/BarbarianTribe.hpp"
#include "GameCore/Definition/BarbarianTribeName.hpp"
#include "GameCore/Definition/BarbarianTribe_MapCondition.hpp"
#include "GameCore/Definition/BarbarianTribe_UnitCondition.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/CivilizationTrait.hpp"
#include "GameCore/Definition/Difficulty.hpp"
#include "GameCore/Definition/Trait.hpp"
#include "GameCore/Definition/Technology.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/Signals.inl"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Techs.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Message/ISignal.hpp"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Rules/Cities/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"
#include "GameCore/Utilities/WeightedVector.inl"
#include "GameCore/Utilities/Functions.hpp"
#include "Localization/Functions.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/Placement.hpp"
#include "GameCore/City/Placement.inl"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/GlobalParameters.inl"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Rules/Era/Functions.hpp"
#include "GameCore/Rules/Era/Instance.hpp"
#include "GameCore/Rules/Era/Shared/Instance.hpp"
#include "GameCore/Rules/Units/Functions.hpp"
#include "GameCore/Rules/Units/Instance.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/Barbarian/Instance.inl"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/BarbarianTribe_MapConditionSet.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/Manager.inl"
#include "GameCore/Player/InitializationParameters.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Unit/Commands/DisperseClan.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/Unit/Commands/RaidClan.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Goody_Hut.hpp"
#include "GameCore/Reporting/ConfigurationEvent/Functions.hpp"
#include "GameCore/Reporting/ConfigurationEvent/Type.hpp"
#include "GameCore/Rules/Players/Functions.hpp"
#include "GameCore/Rules/Players/Instance.hpp"
#include "GameCore/Player/Eras.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Random.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/BoostSource.hpp"
#include "GameCore/ParentPtr.inl"
#include "fastdelegate/MakeDelegate.inl"
#include "GameCore/Interfaces/ILogFile1.hpp"
inline int GameCore::Barbarian::ClansManager::GetConversionPointThreshold() const {
    return m_iConversionPointThreshold;
}
namespace GameCore::Barbarian {
inline void ClansManager::InitializeLogging() {
    ::String::Basic clanStatsHeader(
        "Turn, TribeIndex, TribeName, LocalFood, ConversionProgress, NumUnits, NumUniqueUnitClaims, "
        "RaidCount, HireCount, BribeCount, InciteCount, RansomCount");
    Context::Globals::GetLogging()->SetLogFileName(
        0xbd83c46cu, L"Barbarian_ClansMode_ClanStats.csv", 0, clanStatsHeader.c_str());
    Context::Globals::GetLogging()->SetTypeEnabled(0xbd83c46cu, true);

    ::String::Basic eventsHeader("Turn, TribeIndex, Event");
    Context::Globals::GetLogging()->SetLogFileName(
        0xcd7a5a71u, L"Barbarian_ClansMode_Events.csv", 0, eventsHeader.c_str());
    Context::Globals::GetLogging()->SetTypeEnabled(0xcd7a5a71u, true);
}
}
namespace GameCore::Barbarian {
}
namespace GameCore::Barbarian {
inline bool ClansManager::IsActive() {
    return Game::Capabilities::Manager::Get().HasCapability(0x6e293fccu);
}
}
namespace GameCore::Barbarian {
inline void ClansManager::UnsubscribeFromSignals() {
    m_kOnTribeCreated.Unsubscribe();
    m_kOnTribeDestroyed.Unsubscribe();
    m_kOnTribeStoleTech.Unsubscribe();
    m_kOnTribeClaimedUniqueUnit.Unsubscribe();
    m_kOnTribeConvertedToCiv.Unsubscribe();
    m_kOnTribeRaided.Unsubscribe();
    m_kOnTribeHired.Unsubscribe();
    m_kOnTribeBribed.Unsubscribe();
    m_kOnTribeBribeExpired.Unsubscribe();
    m_kOnTribeRansomed.Unsubscribe();
    m_kOnTribeIncited.Unsubscribe();
    m_kOnGameTurnEnded.Unsubscribe();
    m_kOnCityBuilt.Unsubscribe();
}
}
namespace GameCore::Barbarian {
inline int ClansManager::GetUniqueUnitClaimTribe(UnitTypes eUnitType) const {
    if (int(eUnitType) != -1)
        for (const auto& claim : m_aUniqueUnitClaims)
            if (claim.m_eUnitType == eUnitType) return claim.m_iTribeIndex;
    return -1;
}
}
namespace GameCore::Barbarian {
inline bool ClansManager::IsClanExcludeUnitType(UnitTypes eUnitType) const {
    if (int(eUnitType) == -1) return true;
    const auto* unit = Definitions::GetUnitDefinitions().At(uint(eUnitType));
    const auto* property = unit->FindProperty(0x850b3362u);
    return property && bool(*property);
}
}
inline void GameCore::Barbarian::ClansManager::OnGameStarted() {
    if (IsActive()) RebuildUniqueUnitClaimList();
}
inline void GameCore::Barbarian::ClansManager::InitializePostLoad() {
    if (IsActive()) RefreshAllTribeConversionValidity();
}
inline int GameCore::Barbarian::ClansManager::CountConversionCandidatesAvailable() const {
    const auto* pkConfiguration = GameCore::Context::Globals::GetConfiguration();
    int iNumCandidates = 0;
    auto itr = pkConfiguration->GetPlayers().begin();
    while (itr != pkConfiguration->GetPlayers().end()) {
        if (int(itr->GetSlotStatus()) == 5) ++iNumCandidates;
        ++itr;
    }
    return iNumCandidates;
}
inline void GameCore::Barbarian::ClansManager::RefreshAllTribeConversionValidity() {
    const int iCandidatesRemaining = CountConversionCandidatesAvailable();
    for (auto& kTribe : m_pBarbarianManager->EditTribes()) {
        bool bThisTribeCanConvert = false;
        if (iCandidatesRemaining > 0)
            bThisTribeCanConvert = CanTribeConvertToMinorCivNow(&kTribe);
        kTribe.SetConversionEnabled(bThisTribeCanConvert);
    }
}
inline void GameCore::Barbarian::ClansManager::TribeClaimUniqueUnit(int iTribeIndex, int iClaimIndex) {
    if (iTribeIndex < 0 || iClaimIndex < 0 || iClaimIndex >= int(m_aUniqueUnitClaims.size())) return;
    auto& kClaim = m_aUniqueUnitClaims[iClaimIndex];
    kClaim.m_iTribeIndex = iTribeIndex;
    kClaim.m_iTurnClaimed = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    auto* pkTribe = m_pBarbarianManager->GetTribe(iTribeIndex);
    if (!pkTribe) return;
    GameCore::Context::Globals::GetGame()->GetSignals().OnBarbarianTribeClaimedUniqueUnit.Dispatch(
        pkTribe, kClaim.m_eUnitType);
}
inline int GameCore::Barbarian::ClansManager::GetOperationInterval(
    const GameCore::Barbarian::Instance& kTribe,
    GameCore::Player::Operations::Types::TypeHash eOperationTypeHash) const {
    const auto* pkTribeInfo = GameCore::Definitions::GetBarbarianTribeDefinitions().At(
        static_cast<uint>(kTribe.GetTribeType()));
    if (!pkTribeInfo) return 0;
    int iTurnInterval = 0;
    if (eOperationTypeHash == GameCore::Player::Operations::Types::HIRE_CLAN) {
        iTurnInterval = int(pkTribeInfo->GetProperty(0xa01fa79bu));
    } else if (eOperationTypeHash == GameCore::Player::Operations::Types::BRIBE_CLAN) {
        iTurnInterval = int(pkTribeInfo->GetProperty(0x4ce8f602u));
    } else if (eOperationTypeHash == GameCore::Player::Operations::Types::INCITE_CLAN) {
        iTurnInterval = int(pkTribeInfo->GetProperty(0x32a2418eu));
    }
    return GameCore::Rules::Economic::Get().AdjustForGameSpeed(iTurnInterval);
}
inline int GameCore::Barbarian::ClansManager::GetOperationConversionPointChange(
    const GameCore::Barbarian::Instance& kTribe,
    GameCore::Player::Operations::Types::TypeHash eOperationTypeHash) const {
    const auto* pkTribeInfo = GameCore::Definitions::GetBarbarianTribeDefinitions().At(
        static_cast<uint>(kTribe.GetTribeType()));
    if (!pkTribeInfo) return 0;
    uint uiProperty = 0;
    switch (eOperationTypeHash) {
    case GameCore::Player::Operations::Types::HIRE_CLAN: uiProperty = 0xe7296347u; break;
    case GameCore::Player::Operations::Types::INCITE_CLAN: uiProperty = 0xedcccd3bu; break;
    case GameCore::Player::Operations::Types::BRIBE_CLAN: uiProperty = 0x3c16f937u; break;
    case GameCore::Player::Operations::Types::RANSOM_CLAN: uiProperty = 0x1f94481cu; break;
    default: break;
    }
    return uiProperty ? int(pkTribeInfo->GetProperty(uiProperty)) : 0;
}
inline int GameCore::Barbarian::ClansManager::GetRaidClanGoldReward(int, GameCore::PlayerTypes ePlayer) const {
    const GameCore::Player::Instance& kPlayer = GameCore::Context::Globals::GetPlayer(ePlayer);
    const auto eCampImprovement = GameCore::Context::Globals::GetMap()->GetImprovementBuilder()
        .GetBarbarianCampImprovement();
    if (int(eCampImprovement) == -1) return 0;
    const auto* pkImprovementInfo = GameCore::Definitions::GetImprovementDefinitions().At(
        static_cast<uint>(eCampImprovement));
    if (!pkImprovementInfo) return 0;
    const int iBaseReward = pkImprovementInfo->GetDispersalGold();
    const int iPlayerBonus = kPlayer.GetTreasury().GetGoldDispersalForImprovmenet(eCampImprovement).AsInt();
    const int iGold = iBaseReward + iPlayerBonus;
    return iGold ? GameCore::Rules::Economic::Get().AdjustForGameSpeed(iGold) : 0;
}
inline int GameCore::Barbarian::ClansManager::GetBribeClanGoldCost(
    int iTribeIndex, GameCore::PlayerTypes ePlayer) const {
    auto* pkTribe = GameCore::Barbarian::Manager::Edit().GetTribe(iTribeIndex);
    int iCost = 0;
    if (pkTribe) {
        const auto* pkTribeInfo = GameCore::Definitions::GetBarbarianTribeDefinitions().At(
            static_cast<uint>(pkTribe->GetTribeType()));
        if (pkTribeInfo) {
            GameCore::FixedPoint xCost(int(pkTribeInfo->GetProperty(0x683b9cc9u)));
            const int iCostPerCity = GameCore::Context::Globals::GetParameters()
                ->BARBARIAN_CLANS_BRIBE_COST_PER_CITY();
            if (iCostPerCity > 0) {
                const int iCityCost = iCostPerCity * int(GameCore::Context::Globals::GetPlayer(ePlayer)
                    .GetCities().GetCount());
                GameCore::FixedPoint xCityCost(iCityCost);
                xCost += xCityCost;
            }
            const GameCore::FixedPoint xAdjustedCost =
                GameCore::Rules::Economic::Get().AdjustForGameSpeed(xCost);
            xCost = xAdjustedCost;
            iCost = xCost.AsInt();
        }
    }
    return iCost;
}
inline int GameCore::Barbarian::ClansManager::GetInciteClanGoldCost(
    int iTribeIndex, GameCore::PlayerTypes eByPlayer, GameCore::PlayerTypes eAgainstPlayer) const {
    auto* pkTribe = GameCore::Barbarian::Manager::Edit().GetTribe(iTribeIndex);
    if (!pkTribe) return 0;
    const auto* pkTribeInfo = GameCore::Definitions::GetBarbarianTribeDefinitions().At(
        static_cast<uint>(pkTribe->GetTribeType()));
    if (!pkTribeInfo) return 0;
    const int iBaseCost = int(pkTribeInfo->GetProperty(0xfd3b10bdu));
    const int iCost = iBaseCost + GetBribeClanGoldCost(iTribeIndex, eAgainstPlayer);
    return GameCore::Rules::Economic::Get().AdjustForGameSpeed(iCost);
}
inline void GameCore::Barbarian::ClansManager::OnTribeCreated(GameCore::Barbarian::Instance * pkTribe) {
    if (!pkTribe) return;
    RefreshAllTribeConversionValidity();
    const int iTribeIndex = pkTribe->GetTribeIndex();
    LogEvent(iTribeIndex, ::String::Basic("CREATED"));
}
inline void GameCore::Barbarian::ClansManager::OnGameTurnEnded(uint uiCurrentTurn) {
    for (const auto& kTribe : m_pBarbarianManager->GetTribes()) {
        if (!kTribe.IsAlive()) continue;
        const Data::TypedVariant* pkLastRaidProp =
            kTribe.GetDynamicProperties().FindVariant(0x2e7b14d7u);
        if (!pkLastRaidProp || uint(*pkLastRaidProp) != uiCurrentTurn) continue;
        const auto* pkCampPlot = GameCore::Context::Globals::GetMap()->GetPlotUnchecked(
            kTribe.GetCampLocation());
        if (!pkCampPlot || pkCampPlot->GetUnitCount() <= 0) continue;
        auto* pkEditTribe = m_pBarbarianManager->GetTribe(kTribe.GetTribeIndex());
        pkEditTribe->ExpelForeignUnitsFromCamp();
        pkEditTribe->CreateDefender(kTribe.GetCampLocation());
    }
}
inline void GameCore::Barbarian::ClansManager::OnCityBuilt(GameCore::City::Instance * pkCity) {
    RefreshAllTribeConversionValidity();
    for (auto& kTribe : m_pBarbarianManager->EditTribes()) {
        if (kTribe.GetPlayerBribeTurnsRemaining(pkCity->GetOwner()) > 0)
            kTribe.ExpelTribeUnitsFromPlayerTerritory(pkCity->GetOwner());
    }
}
inline void GameCore::Barbarian::ClansManager::GrantBoostsFromStolenTechs(
    GameCore::Barbarian::Instance * pkTribe, GameCore::PlayerTypes eToPlayer) {
    if (!pkTribe || int(eToPlayer) == -1) return;
    auto& kPlayerTechs = GameCore::Context::Globals::EditPlayer(eToPlayer).EditTechs();
    for (const GameCore::TechTypes eStolenTech : pkTribe->GetStolenTechs()) {
        if (!kPlayerTechs.HasTech(eStolenTech) && !kPlayerTechs.HasBoostBeenTriggered(eStolenTech))
            kPlayerTechs.TriggerBoost(eStolenTech, GameCore::BOOST_SOURCE_BARBARIAN_CLAN_STEAL);
    }
}
inline void GameCore::Barbarian::ClansManager::OnForeignUnitMovedNearCamp(
    const GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkCampPlot) {
    if (!IsActive()) return;
    if (!pkUnit || !pkCampPlot) return;
    auto* pkTribe = m_pBarbarianManager->GetTribeByCampLocation(pkCampPlot->GetLocation());
    if (!pkTribe) return;
    const GameCore::PlayerTypes eTargetPlayer = pkUnit->GetOwner();
    if (eTargetPlayer != m_pBarbarianManager->GetPlayer()->GetID())
        pkTribe->AddInciteTarget(eTargetPlayer);
}
inline bool GameCore::Barbarian::ClansManager::CanTribeTrainUnit(
    const GameCore::Barbarian::Instance * pkTribe, GameCore::UnitTypes eUnitType) const {
    if (!pkTribe || int(eUnitType) == -1) return false;
    const int iClaimingTribeIdx = GetUniqueUnitClaimTribe(eUnitType);
    if (iClaimingTribeIdx == pkTribe->GetTribeIndex()) return true;
    return IsUnitAllowedByTribeData(pkTribe, eUnitType);
}
inline void GameCore::Barbarian::ClansManager::OnTribeStoleTech(
    GameCore::Barbarian::Instance * pkTribe, GameCore::TechTypes eTech) {
    if (!pkTribe) return;
    const auto* pkTechInfo = GameCore::Definitions::GetTechnologyDefinitions().At(static_cast<uint>(eTech));
    const char* strTech = pkTechInfo ? pkTechInfo->GetName() : "Unknown Tech";
    ::String::Basic sLogString("");
    {
        Localization::String szTechName = Localization::Lookup(strTech);
        sLogString.Format("Stole Tech: %s", szTechName.toUTF8());
    }
    LogEvent(pkTribe->GetTribeIndex(), sLogString.c_str());
}
inline void GameCore::Barbarian::ClansManager::OnTribeClaimedUniqueUnit(
    GameCore::Barbarian::Instance * pkTribe, GameCore::UnitTypes eUnit) {
    if (!pkTribe) return;
    const auto* pkUnitInfo = GameCore::Definitions::GetUnitDefinitions().At(static_cast<uint>(eUnit));
    const char* strUnit = pkUnitInfo ? pkUnitInfo->GetName() : "Unknown Unit";
    ::String::Basic sLogString("");
    {
        Localization::String szUnitName = Localization::Lookup(strUnit);
        sLogString.Format("Claimed Unique Unit: %s", szUnitName.toUTF8());
    }
    LogEvent(pkTribe->GetTribeIndex(), sLogString.c_str());
}
inline void GameCore::Barbarian::ClansManager::OnTribeConvertedToCiv(
    GameCore::Barbarian::Instance * pkTribe, GameCore::PlayerTypes ePlayer) {
    if (!pkTribe) return;
    const auto& kPlayer = GameCore::Player::Manager::GetInstance().GetPlayer(ePlayer);
    const char* strPlayer = kPlayer.GetConfiguration().GetCivilizationShortDescription();
    ::String::Basic sLogString("");
    {
        Localization::String szPlayerName = Localization::Lookup(strPlayer);
        sLogString.Format("CONVERTED into Civilization: %s", szPlayerName.toUTF8());
    }
    LogEvent(pkTribe->GetTribeIndex(), sLogString.c_str());
}
inline void GameCore::Barbarian::ClansManager::OnTribeRaided(
    GameCore::Barbarian::Instance * pkTribe, GameCore::PlayerTypes eByPlayer) {
    if (!pkTribe) return;
    const auto& kPlayer = GameCore::Player::Manager::GetInstance().GetPlayer(eByPlayer);
    const char* strPlayer = kPlayer.GetConfiguration().GetCivilizationShortDescription();
    ::String::Basic sLogString("");
    {
        Localization::String szPlayerName = Localization::Lookup(strPlayer);
        sLogString.Format("Raided by %s", szPlayerName.toUTF8());
    }
    LogEvent(pkTribe->GetTribeIndex(), sLogString.c_str());
}
namespace GameCore::Barbarian {
inline void ClansManager::Initialize(Manager * pkParent) {
    m_pBarbarianManager = ParentPtr<Manager>(pkParent);
    Reset();
    SubscribeToSignals();
    InitializeLogging();
}
}
namespace GameCore::Barbarian {
inline void ClansManager::Uninitialize() {
    UnsubscribeFromSignals();
}
}
namespace GameCore::Barbarian {
inline int ClansManager::GetTribePriorityForPlot(BarbarianTribeTypes eTribeType, Map::Plot::Instance * pkPlot) const {
    if (int(eTribeType) == -1 || !pkPlot) return 0;
    const auto* tribe = Definitions::GetBarbarianTribeDefinitions().At(uint(eTribeType));
    if (!tribe) return 0;
    Context::Globals::GetMap();
    const bool coastal = pkPlot->IsCoastalLand(-1);
    if (tribe->IsIsCoastal() && !coastal) return 0;
    int priority = 0;
    bool noConditions = true;
    for (auto* set : Definitions::GetBarbarianTribe_MapConditionSetDefinitions()) {
        if (set->GetTribeTypeHash() != tribe->GetTypeHash()) continue;
        noConditions = false;
        if (TestBarbarianTribeMapCondition(set, pkPlot) && set->GetPriority() > priority)
            priority = set->GetPriority();
    }
    if (noConditions) priority = 1;
    return coastal && tribe->IsIsCoastal() ? int(unsigned(priority) * 3u) : priority;
}
}
namespace GameCore::Barbarian {
inline void ClansManager::DoTurnActivate(bool bFirstActivation) {
    if (!IsActive() || !bFirstActivation) return;
    GameCore::Utilities::WeightedVector<int, 1> aWeightedConversionCandidates;
    for (auto& kTribe : m_pBarbarianManager->EditTribes()) {
        if (CanTribeConvertToMinorCivNow(&kTribe) && kTribe.GetConversionPercent() >= 100) {
            aWeightedConversionCandidates.push_back(kTribe.GetTribeIndex(), kTribe.GetConversionPoints());
        }
    }
    if (aWeightedConversionCandidates.size() > 0) {
        GameCore::Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
            static_cast<GameCore::Game::Instance *>(GameCore::Context::Globals::GetGame()),
            &GameCore::Game::Instance::GetRandNum);
        const int iSelectedTribeIndex = aWeightedConversionCandidates.ChooseByWeight(
            &fcn, "[ClansManager::DoTurnActivate] Choosing Tribe to Convert");
        if (iSelectedTribeIndex >= 0) {
            auto* pkTribe = m_pBarbarianManager->GetTribe(iSelectedTribeIndex);
            if (pkTribe) ConvertTribeToMinorCiv(pkTribe);
        }
    }
    int iTurnInterval = GameCore::Context::Globals::GetParameters()
        ->BARBARIAN_CLANS_UNIQUE_UNIT_CLAIM_INTERVAL_STANDARD();
    iTurnInterval = GameCore::Rules::Economic::Get().AdjustForGameSpeed(iTurnInterval);
    ++m_iUniqueUnitClaimCounter;
    if (m_iUniqueUnitClaimCounter >= iTurnInterval) {
        const int iTribeIndex = SelectNextTribeToClaimUniqueUnit();
        if (iTribeIndex >= 0) {
            auto* pkTribe = m_pBarbarianManager->GetTribe(iTribeIndex);
            if (AttemptTribeClaimUniqueUnit(pkTribe)) {
                m_iUniqueUnitClaimCounter = 0;
            }
        }
    }
    LogStats();
}
}
namespace GameCore::Barbarian {
inline void ClansManager::LogEvent(int iTribeIndex, ::String::Basic sEvent) {
    Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(0xcd7a5a71u);
    if (!log || !log->IsEnabled()) return;
    const auto* tribeName = m_pBarbarianManager->GetTribe(iTribeIndex)->GetTribeNameReference();
    const char* name = tribeName ? tribeName->GetTribeDisplayName() : "Unnamed Tribe";
    const int gameTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    ::String::Basic text("");
    text.Format("%i, %i, %s, %s", gameTurn, iTribeIndex, Localization::Lookup(name).toUTF8(), sEvent.c_str());
    log->MessageV(text.c_str());
}
}
namespace GameCore::Barbarian {
inline AutoVariableString ClansManager::toString() const {
    AutoVariableString text;
    text.reserve(0x200);
    text.sprintf("m_iUniqueUnitClaimCounter = %i", m_iUniqueUnitClaimCounter);
    return text;
}
}
inline void GameCore::Barbarian::ClansManager::Reset() {
    m_iUniqueUnitClaimCounter = 0;
    m_iConversionPointThreshold = GameCore::Game::GetInstance().GetParameters()
        .BARBARIAN_CLANS_CIV_CONVERSION_POINTS_STANDARD();
    m_iConversionPointThreshold = GameCore::Rules::Economic::Get().AdjustForGameSpeed(m_iConversionPointThreshold);
}
inline bool GameCore::Barbarian::ClansManager::IsTribeValidCityLocation(
    const GameCore::Barbarian::Instance * pkTribe) const {
    if (!pkTribe) return false;
    const GameCore::PlotCoord kTribeLocation = pkTribe->GetCampLocation();
    return GameCore::City::Placement::IsValidFoundLocation(
        static_cast<GameCore::PlayerTypes>(-1), kTribeLocation.x, kTribeLocation.y);
}
inline bool GameCore::Barbarian::ClansManager::CanTribeConvertToMinorCivNow(
    GameCore::Barbarian::Instance * pkTribe) const {
    if (!IsTribeValidCityLocation(pkTribe)) return false;
    const GameCore::PlotCoord kTribeLocation = pkTribe->GetCampLocation();
    return GameCore::City::Placement::IsValidFoundLocation(
        static_cast<GameCore::PlayerTypes>(-1), kTribeLocation.x, kTribeLocation.y);
}
inline int GameCore::Barbarian::ClansManager::CountTribeUniqueUnitClaims(int iTribeIndex) const {
    int iTotalClaims = 0;
    for (const auto& kClaimData : m_aUniqueUnitClaims)
        if (kClaimData.m_iTribeIndex == iTribeIndex) ++iTotalClaims;
    return iTotalClaims;
}
inline void GameCore::Barbarian::ClansManager::ClearTribeUniqueUnitClaim(GameCore::UnitTypes eUnitType) {
    for (auto& kClaim : m_aUniqueUnitClaims) {
        if (kClaim.m_eUnitType == eUnitType) {
            kClaim.m_iTribeIndex = -1;
            kClaim.m_iTurnClaimed = -1;
        }
    }
}
inline void GameCore::Barbarian::ClansManager::OnTribeBribed(
    GameCore::Barbarian::Instance * pkTribe, GameCore::PlayerTypes eByPlayer) {
    if (!pkTribe) return;
    Localization::String szMessage;
    {
        const auto& szMessageLookup = Localization::Lookup("LOC_NOTIFICATION_CLAN_BRIBED_MESSAGE");
        szMessage = szMessageLookup;
    }
    Localization::String szSummary;
    {
        const auto& szSummaryLookup = Localization::Lookup("LOC_NOTIFICATION_CLAN_BRIBED_SUMMARY");
        szSummary = szSummaryLookup;
    }
    szSummary << pkTribe->GetTribeNameReference()->GetTribeDisplayName();
    szSummary << pkTribe->GetPlayerBribeTurnsRemaining(eByPlayer);
    GameCore::Reporting::Notification::Send(
        eByPlayer, 0x8e4b63a9u,
        pkTribe->GetCampLocation(), szMessage, szSummary);
    const auto& kPlayer = GameCore::Player::Manager::GetInstance().GetPlayer(eByPlayer);
    const char* strPlayer = kPlayer.GetConfiguration().GetCivilizationShortDescription();
    ::String::Basic sLogString("");
    {
        auto szPlayerName = Localization::Lookup(strPlayer);
        sLogString.Format("Bribed by %s", szPlayerName.toUTF8());
    }
    LogEvent(pkTribe->GetTribeIndex(), sLogString.c_str());
}
inline void GameCore::Barbarian::ClansManager::OnTribeBribeExpired(
    GameCore::Barbarian::Instance * pkTribe, GameCore::PlayerTypes eByPlayer) {
    if (!pkTribe) return;
    const auto* pkPlayer = GameCore::Player::Manager::GetInstance().GetValidPlayer(eByPlayer);
    if (!pkPlayer || !pkPlayer->IsHuman()) return;
    Localization::String szMessage;
    {
        const auto& szMessageLookup = Localization::Lookup("LOC_NOTIFICATION_CLAN_BRIBE_EXPIRED_MESSAGE");
        szMessage = szMessageLookup;
    }
    Localization::String szSummary;
    {
        const auto& szSummaryLookup = Localization::Lookup("LOC_NOTIFICATION_CLAN_BRIBE_EXPIRED_SUMMARY");
        szSummary = szSummaryLookup;
    }
    szSummary << pkTribe->GetTribeNameReference()->GetTribeDisplayName();
    GameCore::Reporting::Notification::Send(
        eByPlayer, 0xe441a24bu,
        pkTribe->GetCampLocation(), szMessage, szSummary);
}
inline bool GameCore::Barbarian::ClansManager::TestBarbarianTribeMapCondition(
    GameCore::Definition::BarbarianTribe_MapConditionSet * pkSetInfo,
    GameCore::Map::Plot::Instance * pkPlot) {
    if (!pkSetInfo || !pkPlot) return false;
    const auto* pkMap = GameCore::Context::Globals::GetMap();
    for (const auto* pkConditionInfo :
         GameCore::Definitions::GetBarbarianTribe_MapConditionDefinitions()) {
        if (pkConditionInfo->GetMapConditionSetTypeHash() != pkSetInfo->GetMapConditionSetTypeHash())
            continue;
        const int iRange = pkConditionInfo->GetRange();
        const bool bInvert = pkConditionInfo->IsInvert();
        bool bValidTerrain = true;
        if (pkConditionInfo->GetTerrainType()) {
            bValidTerrain = false;
            const auto* pkTerrainInfo = GameCore::Definitions::GetTerrainDefinitions().Find(
                pkConditionInfo->GetTerrainTypeHash());
            const auto eTerrain = static_cast<GameCore::TerrainTypes>(pkTerrainInfo->GetCollectionIndex());
            if (iRange > 0) {
                // Linux XP2 RVA 0x263c980
                const auto fTerrainCheck = [&eTerrain, &bValidTerrain](
                    const GameCore::Map::Plot::Instance * pkNeighbor) {
                    if (pkNeighbor->GetOwner() == static_cast<GameCore::PlayerTypes>(-1) &&
                        pkNeighbor->GetTerrainType() == eTerrain)
                        bValidTerrain = true;
                };
                pkMap->IterateNeighbors(pkPlot, iRange, fTerrainCheck);
            } else {
                bValidTerrain = pkPlot->GetTerrainType() == eTerrain;
            }
            if (bInvert) bValidTerrain = !bValidTerrain;
        }
        bool bValidFeature = true;
        if (pkConditionInfo->GetFeatureType()) {
            bValidFeature = false;
            const auto* pkFeatureInfo = GameCore::Definitions::GetFeatureDefinitions().Find(
                pkConditionInfo->GetFeatureTypeHash());
            const auto eFeature = static_cast<GameCore::FeatureTypes>(pkFeatureInfo->GetCollectionIndex());
            if (iRange > 0) {
                // Linux XP2 RVA 0x263ca90
                const auto fFeatureCheck = [&eFeature, &bValidFeature](
                    const GameCore::Map::Plot::Instance * pkNeighbor) {
                    if (pkNeighbor->GetOwner() == static_cast<GameCore::PlayerTypes>(-1) &&
                        pkNeighbor->GetFeatureType() == eFeature)
                        bValidFeature = true;
                };
                pkMap->IterateNeighbors(pkPlot, iRange, fFeatureCheck);
            } else {
                bValidFeature = pkPlot->GetFeatureType() == eFeature;
            }
            if (bInvert) bValidFeature = !bValidFeature;
        }
        bool bValidResource = true;
        if (pkConditionInfo->GetResourceType()) {
            bValidResource = false;
            const auto* pkResourceInfo = GameCore::Definitions::GetResourceDefinitions().Find(
                pkConditionInfo->GetResourceTypeHash());
            const auto eResource = static_cast<GameCore::ResourceTypes>(pkResourceInfo->GetCollectionIndex());
            if (iRange > 0) {
                // Linux XP2 RVA 0x263cba0
                const auto fResourceCheck = [&eResource, &bValidResource](
                    const GameCore::Map::Plot::Instance * pkNeighbor) {
                    if (pkNeighbor->GetOwner() == static_cast<GameCore::PlayerTypes>(-1) &&
                        pkNeighbor->GetResourceType() == eResource)
                        bValidResource = true;
                };
                pkMap->IterateNeighbors(pkPlot, iRange, fResourceCheck);
            } else {
                bValidResource = pkPlot->GetResourceType() == eResource;
            }
            if (bInvert) bValidResource = !bValidResource;
        }
        if (!bValidTerrain || !bValidFeature || !bValidResource) return false;
    }
    return true;
}
inline void GameCore::Barbarian::ClansManager::OnUnitEnterBarbarianCamp(
    GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) {
    if (!pkUnit || !pkPlot) return;
    GameCore::Context::Globals::GetGame()->GetSignals().OnUnitEnterBarbarianCamp.Dispatch(pkUnit);
    GameCore::Reporting::Event::Send(
        0xa06c349eu, pkUnit->GetComponentID());
    const auto& kPlayer = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
    if (!kPlayer.IsAI() || kPlayer.IsObserver()) return;
    const auto* pkMap = GameCore::Context::Globals::GetMap();
    int nearestCityDistance = -1;
    for (const auto& playerCity : kPlayer.GetCities()) {
        const int distance = pkMap->GetPlotDistance(
            playerCity.GetLocation(), pkPlot->GetLocation());
        if (nearestCityDistance < 0 || distance < nearestCityDistance)
            nearestCityDistance = distance;
    }
    GameCore::Unit::Commands::Request pRequest = GameCore::Unit::Commands::RaidClan::MakeRequest();
    if (nearestCityDistance < 9 || !GameCore::Unit::Commands::Manager::Edit().CanStart(
            pkUnit, pRequest, false, nullptr))
        pRequest = GameCore::Unit::Commands::DisperseClan::MakeRequest();
    if (GameCore::Unit::Commands::Manager::Edit().CanStart(pkUnit, pRequest, false, nullptr))
        GameCore::Unit::Commands::Manager::Edit().Start(pkUnit, pRequest);
}
inline void GameCore::Barbarian::ClansManager::OnViewForeignUnit(
    const GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkFromPlot) {
    if (!IsActive() || !pkUnit) return;
    const GameCore::PlayerTypes eBarbarianPlayer = m_pBarbarianManager->GetPlayer()->GetID();
    const GameCore::PlayerTypes eTargetPlayer = pkUnit->GetOwner();
    const auto& kMapUnits = GameCore::Context::Globals::GetMap()->GetUnits();
    for (int iLayerIndex = 0; iLayerIndex < kMapUnits.GetLayerCount(); ++iLayerIndex) {
        const auto& kPlotUnits = kMapUnits.GetUnitsByIndex(pkFromPlot->GetLocation(), iLayerIndex);
        for (const auto& kUnitID : kPlotUnits) {
            const auto* pkViewingUnit = GameCore::Unit::CManager::GetUnit(kUnitID);
            if (pkViewingUnit->GetOwner() != eBarbarianPlayer) continue;
            const int iTribeIndex = pkViewingUnit->GetBarbarianTribeIndex();
            if (iTribeIndex < 0) continue;
            auto* pkTribe = m_pBarbarianManager->GetTribe(iTribeIndex);
            if (eTargetPlayer != eBarbarianPlayer && pkTribe)
                pkTribe->AddInciteTarget(eTargetPlayer);
        }
    }
}
inline int GameCore::Barbarian::ClansManager::SelectNextTribeToClaimUniqueUnit() {
    GameCore::Utilities::WeightedVector<int, 1> aWeightedTribeIndices;
    for (const auto& kTribe : m_pBarbarianManager->GetTribes()) {
        if (!kTribe.IsAlive()) continue;
        int iWeight = 100 / (CountTribeUniqueUnitClaims(kTribe.GetTribeIndex()) + 1);
        if (iWeight < 0) iWeight = 0;
        aWeightedTribeIndices.push_back(kTribe.GetTribeIndex(), iWeight);
    }
    if (aWeightedTribeIndices.size() == 0) return -1;
    GameCore::Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
        static_cast<GameCore::Game::Instance *>(GameCore::Context::Globals::GetGame()),
        &GameCore::Game::Instance::GetRandNum);
    const int iSelectedTribeIndex = aWeightedTribeIndices.ChooseByWeight(
        &fcn, "[ClansManager::AttemptNextTribeUniqueUnitClaim] Choosing Tribe");
    auto* pkTribe = m_pBarbarianManager->GetTribe(iSelectedTribeIndex);
    return pkTribe ? iSelectedTribeIndex : -1;
}
inline bool GameCore::Barbarian::ClansManager::CanTribeClaimUniqueUnit(
    GameCore::Barbarian::Instance * pkTribe, GameCore::UnitTypes eUnitType) const {
    if (!pkTribe || int(eUnitType) == -1) return false;
    const auto* pkUnitInfo = GameCore::Definitions::GetUnitDefinitions().At(static_cast<uint>(eUnitType));
    if (!pkUnitInfo) return false;
    const uint uiTypeHash = pkUnitInfo->GetTypeHash();
    const auto* pkTribeInfo = GameCore::Definitions::GetBarbarianTribeDefinitions().At(
        static_cast<uint>(pkTribe->GetTribeType()));
    if (!pkTribeInfo) return false;
    const auto* pkTags = GameCore::Context::Globals::GetTags();
    bool bValidTag = pkTags->HasTag(uiTypeHash, pkTribeInfo->GetMeleeTag());
    if (!bValidTag) bValidTag = pkTags->HasTag(uiTypeHash, pkTribeInfo->GetRangedTag());
    if (!bValidTag) bValidTag = pkTags->HasTag(uiTypeHash, pkTribeInfo->GetScoutTag());
    if (!bValidTag) bValidTag = pkTags->HasTag(uiTypeHash, pkTribeInfo->GetDefenderTag());
    if (!bValidTag) bValidTag = pkTags->HasTag(uiTypeHash, pkTribeInfo->GetSiegeTag());
    if (!bValidTag) {
        if (!pkTribeInfo->GetSupportTag()) return false;
        if (!pkTags->HasTag(uiTypeHash, pkTribeInfo->GetSupportTag())) return false;
    }
    const auto eUnitAvailableEra = GameCore::Rules::Units::Get().GetUnitEraAvailable(eUnitType);
    if (int(eUnitAvailableEra) == -1) return false;
    const auto* pkAvailableEraInfo = GameCore::Definitions::GetEraDefinitions().At(
        static_cast<uint>(eUnitAvailableEra));
    const auto eCurrentEra = GetCurrentEra();
    const auto* pkCurrentEraInfo = GameCore::Definitions::GetEraDefinitions().At(
        static_cast<uint>(eCurrentEra));
    if (pkAvailableEraInfo && pkCurrentEraInfo &&
        pkAvailableEraInfo->GetChronologyIndex() > pkCurrentEraInfo->GetChronologyIndex())
        return false;
    return true;
}
inline bool GameCore::Barbarian::ClansManager::IsUnitAllowedByTribeData(
    const GameCore::Barbarian::Instance * pkTribe, GameCore::UnitTypes eUnitType) const {
    if (!pkTribe) return false;
    const auto* pkTribeInfo = GameCore::Definitions::GetBarbarianTribeDefinitions().At(
        static_cast<uint>(pkTribe->GetTribeType()));
    if (!pkTribeInfo) return false;
    const auto& kUnitInfos = GameCore::Definitions::GetUnitDefinitions();
    const auto* pkUnitInfo = kUnitInfos.At(static_cast<uint>(eUnitType));
    if (!pkUnitInfo) return false;
    const auto& kCivInfos = GameCore::Definitions::GetCivilizationDefinitions();
    const auto& kPlayerManager = GameCore::Player::Manager::Get();
    const auto* pkPlayer = m_pBarbarianManager->GetPlayer();
    if (!pkPlayer) return false;

    for (const auto* pkUnitConditionInfo :
         GameCore::Definitions::GetBarbarianTribe_UnitConditionDefinitions()) {
        if (pkUnitConditionInfo->GetTribeTypeHash() != pkTribeInfo->GetTypeHash()) continue;
        if (pkUnitConditionInfo->GetUnitTypeHash() != pkUnitInfo->GetTypeHash()) continue;
        if (pkUnitConditionInfo->GetReplacesUnitType()) {
            const auto* pkReplacedUnitInfo = kUnitInfos.Find(pkUnitConditionInfo->GetReplacesUnitTypeHash());
            if (pkReplacedUnitInfo) {
                const auto eReplacedUnitType = static_cast<GameCore::UnitTypes>(
                    pkReplacedUnitInfo->GetCollectionIndex());
                if (!m_pBarbarianManager->CanTribeTrainUnitNow(
                        pkTribe->GetTribeIndex(), eReplacedUnitType))
                    return false;
            }
        }

        const auto* pkUnitTraitInfo = pkUnitInfo->GetTraitReference();
        if (pkUnitTraitInfo) {
            for (auto* pkCivTraitInfo : GameCore::Definitions::GetCivilizationTraitDefinitions()) {
                // XP2 compares the trait name pointers directly, as it does the civilization names.
                if (pkCivTraitInfo->GetTraitType() == pkUnitTraitInfo->GetTraitType()) {
                    for (auto* pkMajorPlayer : kPlayerManager.GetWasEverAliveMajors()) {
                        const auto* pkMajorCivInfo = kCivInfos.At(
                            static_cast<uint>(pkMajorPlayer->GetCivilizationType()));
                        if (pkMajorCivInfo->GetCivilizationType() == pkCivTraitInfo->GetCivilizationType())
                            return false;
                    }
                }
            }
        }

        int iCurUnitsOfType = 0;
        for (const auto& kUnit : pkPlayer->GetUnits()) {
            if (kUnit.GetBarbarianTribeIndex() != pkTribe->GetTribeIndex()) continue;
            if (kUnit.GetType() == eUnitType) ++iCurUnitsOfType;
        }
        return iCurUnitsOfType < pkUnitConditionInfo->GetMaxPerTribe();
    }
    return false;
}
inline void GameCore::Barbarian::ClansManager::RebuildUniqueUnitClaimList() {
    m_aUniqueUnitClaims.clear();
    const auto& kPlayerManager = GameCore::Player::Manager::Get();
    const auto& kCivTraitInfos = GameCore::Definitions::GetCivilizationTraitDefinitions();
    const auto& kCivInfos = GameCore::Definitions::GetCivilizationDefinitions();
    const uint uiBarbarianTraitHash = GameCore::Utilities::MakeHash("TRAIT_BARBARIAN");

    for (const auto* pkUnitInfo : GameCore::Definitions::GetUnitDefinitions()) {
        const auto* pkUnitTraitInfo = pkUnitInfo->GetTraitReference();
        if (!pkUnitTraitInfo || pkUnitTraitInfo->GetTraitTypeHash() == uiBarbarianTraitHash) continue;

        for (const auto* pkCivTraitInfo : kCivTraitInfos) {
            if (pkCivTraitInfo->GetTraitTypeHash() != pkUnitTraitInfo->GetTraitTypeHash()) continue;
            bool bCivPresent = false;
            for (auto* pkMajorPlayer : kPlayerManager.GetWasEverAliveMajors()) {
                const auto eMajorPlayerCiv = pkMajorPlayer->GetCivilizationType();
                if (int(eMajorPlayerCiv) == -1) continue;
                const auto* pkMajorCivInfo = kCivInfos.Find(static_cast<uint>(eMajorPlayerCiv));
                if (pkMajorCivInfo && pkMajorCivInfo->GetCivilizationTypeHash() ==
                        pkCivTraitInfo->GetCivilizationTypeHash()) {
                    bCivPresent = true;
                    break;
                }
            }
            if (!bCivPresent) {
                GameCore::Barbarian::UniqueUnitClaimData kNewClaimData;
                kNewClaimData.m_eUnitType = static_cast<GameCore::UnitTypes>(pkUnitInfo->GetCollectionIndex());
                m_aUniqueUnitClaims.push_back(kNewClaimData);
            }
        }
    }
}
inline GameCore::UnitTypes GameCore::Barbarian::ClansManager::SelectBestTribeHireUnit(
    const GameCore::Barbarian::Instance& kTribe) const {
    const auto* pkTribeInfo = GameCore::Definitions::GetBarbarianTribeDefinitions().At(
        static_cast<uint>(kTribe.GetTribeType()));
    if (!pkTribeInfo) return static_cast<GameCore::UnitTypes>(-1);

    eastl::vector<GameCore::UnitTypes> aBestAvailableUnits;
    GameCore::UnitTypes eTagUnit = static_cast<GameCore::UnitTypes>(kTribe.FindBestAvailableUnit(
        pkTribeInfo->GetMeleeTag()));
    if (int(eTagUnit) != -1) aBestAvailableUnits.push_back(eTagUnit);
    eTagUnit = static_cast<GameCore::UnitTypes>(kTribe.FindBestAvailableUnit(pkTribeInfo->GetScoutTag()));
    if (int(eTagUnit) != -1) aBestAvailableUnits.push_back(eTagUnit);
    eTagUnit = static_cast<GameCore::UnitTypes>(kTribe.FindBestAvailableUnit(pkTribeInfo->GetRangedTag()));
    if (int(eTagUnit) != -1) aBestAvailableUnits.push_back(eTagUnit);

    if (aBestAvailableUnits.size() <= 0)
        return static_cast<GameCore::UnitTypes>(-1);
    GameCore::UnitTypes eBestUnit = static_cast<GameCore::UnitTypes>(-1);
    int iBestCombat = 0;
    int iBestMoves = 0;
    {
        const auto& kUnitInfos = GameCore::Definitions::GetUnitDefinitions();
        for (const auto eEvalUnit : aBestAvailableUnits) {
            if (int(eEvalUnit) == -1) continue;
            const auto* pkEvalUnitInfo = kUnitInfos.At(static_cast<uint>(eEvalUnit));
            const int iEvalCombat = pkEvalUnitInfo->GetCombat() > pkEvalUnitInfo->GetRangedCombat()
                ? pkEvalUnitInfo->GetCombat() : pkEvalUnitInfo->GetRangedCombat();
            const int iEvalMoves = pkEvalUnitInfo->GetBaseMoves();
            bool bFoundBetter = false;
            if (iEvalCombat > iBestCombat) {
                bFoundBetter = true;
            } else if (iEvalCombat == iBestCombat) {
                const int iClaimingTribeIndex = GetUniqueUnitClaimTribe(eEvalUnit);
                const int iTribeIndex = kTribe.GetTribeIndex();
                if (iEvalMoves > iBestMoves || iClaimingTribeIndex == iTribeIndex)
                    bFoundBetter = true;
            }
            if (bFoundBetter) {
                eBestUnit = eEvalUnit;
                iBestCombat = iEvalCombat;
                iBestMoves = iEvalMoves;
            }
        }
    }
    return eBestUnit;
}
inline GameCore::TechTypes GameCore::Barbarian::ClansManager::GetBestTechStealForTribe(
    GameCore::Barbarian::Instance * pkTribe) const {
    GameCore::Utilities::WeightedVector<int, 1> aWeightedTechs;
    const auto* const pkBarbarianPlayer = m_pBarbarianManager->GetPlayer();
    const auto& kBarbarianTechs = pkBarbarianPlayer->GetTechs();
    const auto& kPlayerManager = GameCore::Player::Manager::Get();
    const auto& kGameTechs = GameCore::Game::Techs::Get();
    for (const auto eTech : kGameTechs) {
        const auto* pkTechInfo = GameCore::Definitions::GetTechnologyDefinitions().Find(
            static_cast<uint>(eTech));
        if (!pkTechInfo) continue;
        if (pkTechInfo->IsRepeatable()) continue;
        if (kBarbarianTechs.HasTech(eTech)) continue;
        int iNumMajorsWithTechOrBoost = 0;
        for (auto* pkMajorPlayer : kPlayerManager.GetAliveMajors()) {
            if (pkMajorPlayer->GetTechs().HasTech(eTech) ||
                pkMajorPlayer->GetTechs().HasBoostBeenTriggered(eTech))
                ++iNumMajorsWithTechOrBoost;
        }
        if (iNumMajorsWithTechOrBoost > 0) {
            const int iWeight = iNumMajorsWithTechOrBoost << int(pkTechInfo->IsCritical());
            aWeightedTechs.push_back(static_cast<int>(eTech), iWeight);
        }
    }

    if (aWeightedTechs.size() == 0) return static_cast<GameCore::TechTypes>(-1);
    GameCore::Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
        static_cast<GameCore::Game::Instance *>(GameCore::Context::Globals::GetGame()),
        &GameCore::Game::Instance::GetRandNum);
    const int iSelectedTech = aWeightedTechs.ChooseByWeight(
        &fcn, "[ClansManager::GetBestTechStealForTribe] Choosing Weighted Tech");
    return static_cast<GameCore::TechTypes>(iSelectedTech);
}
inline void GameCore::Barbarian::ClansManager::OnTribeDestroyed(GameCore::Barbarian::Instance * pkTribe) {
    if (!pkTribe) return;
    Localization::String szMessage;
    {
        const auto& szMessageLookup = Localization::Lookup("LOC_NOTIFICATION_CLAN_DISPERSED_MESSAGE");
        szMessage = szMessageLookup;
    }
    Localization::String szSummary;
    {
        const auto& szSummaryLookup = Localization::Lookup("LOC_NOTIFICATION_CLAN_DISPERSED_SUMMARY");
        szSummary = szSummaryLookup;
    }
    szSummary << pkTribe->GetTribeNameReference()->GetTribeDisplayName();
    for (auto* pkPlayer : GameCore::Player::Manager::GetInstance().GetAlive()) {
        if (!pkPlayer->IsHuman()) continue;
        if (!pkPlayer->GetVisibility().IsRevealed(pkTribe->GetCampLocation())) continue;
        GameCore::Reporting::Notification::Send(
            pkPlayer->GetID(), 0x413b5499u,
            pkTribe->GetCampLocation(), szMessage, szSummary);
    }
    LogEvent(pkTribe->GetTribeIndex(), "DESTROYED");
}
