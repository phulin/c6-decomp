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
inline ClansManager::ClansManager() = default;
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
