#include "FAutoVariableAccess.inl"
#include "GameCore/Player/PromiseData.hpp"
#include "c6elems.hpp"
#include "FAutoArchiveClassContainer.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "AutoVariable/Functions.hpp"
#include "FixedPointT.inl"
#include "FixedPointT.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Game/SecretSocietyManager.hpp"
#include "GameCore/Context/Logging.inl"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Governor/Instance.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.inl"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Governor.hpp"
#include "GameCore/Definition/GovernorPromotion.hpp"
#include "GameCore/Definition/GovernorPromotionCondition.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/SecretSociety.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Value.hpp"
#include "Localization/String.hpp"
#include "Localization/Functions.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Definition/AiScoutUse.hpp"
#include "au/GameCore/Game/SecretSocietyManager.cpp.h"

namespace GameCore::Game {





















uint SecretSocietyManager::ms_uiComponentIndex = ~0u;
uint SecretSocietyManager::ms_uiComponentID = 0;











// Linux XP2 RVA 0x2dcc2a0
void SecretSocietyManager::SubscribeToSignals() {
    if (!GetParent() || !IsActive()) return;
    GameCore::Game::Signals & kSignals = EditParent()->GetSignals();
    m_kOnGovernorAppointedHandle = kSignals.OnGovernorAppointed.Subscribe(
        Message::Slot(this, &SecretSocietyManager::OnGovernorAppointed));
    m_kOnGameEraChangedHandle = kSignals.OnGameEraChanged.Subscribe(
        Message::Slot(this, &SecretSocietyManager::OnGameEraChanged));
    m_kOnFindWonderHandle = kSignals.OnFindWonder.Subscribe(
        Message::Slot(this, &SecretSocietyManager::OnFindWonder));
    m_kOnImprovementDestroyedByUnitHandle = kSignals.OnImprovementDestroyedByUnit.Subscribe(
        Message::Slot(this, &SecretSocietyManager::OnImprovementDestroyedByUnit));
    m_kOnPlayerGaveInfluenceTokenHandle = kSignals.OnPlayerGaveInfluenceToken.Subscribe(
        Message::Slot(this, &SecretSocietyManager::OnPlayerGaveInfluenceToken));
    m_kOnUnitTriggerGoodyHutHandle = kSignals.OnUnitTriggerGoodyHut.Subscribe(
        Message::Slot(this, &SecretSocietyManager::OnUnitTriggerGoodyHut));
    m_kOnDiplomaticVisibilityChangedHandle = kSignals.OnDiplomaticVisibilityChanged.Subscribe(
        Message::Slot(this, &SecretSocietyManager::OnDiplomaticVisibilityChanged));
}





// Linux XP2 RVA 0x2dcc8c0
const GameCore::Game::SecretSociety * SecretSocietyManager::GetSociety(
    GameCore::SecretSocietyTypes eSociety) const {
    if (eSociety == GameCore::SecretSocietyTypes(-1)) return nullptr;
    const auto & vSocieties = m_vSecretSocieties.get();
    if (!vSocieties.empty()) {
        for (const GameCore::Game::SecretSociety & kSociety : vSocieties) {
            if (kSociety.m_eType == eSociety) return &kSociety;
        }
    }
    return nullptr;
}



// Linux XP2 RVA 0x2dccb90
void SecretSocietyManager::AttemptDiscoverSociety(
    GameCore::PlayerTypes ePlayer, GameCore::SecretSocietyTypes eSociety,
    GameCore::PlotCoord kDiscoveryLocation, int iFinalPercentChanceMultiplier) {
    if (!Player::Manager::Get().IsMajor(ePlayer) ||
        eSociety == GameCore::SecretSocietyTypes(-1) || !IsAllowedToUse(ePlayer)) return;

    const int iDiscoverChanceProximityMax = 50;
    const int iDiscoverChanceProximityMin = 10;
    const int iDiscoverChanceProximityChangePerPreviousDiscovery = 20;
    int iDiscoverChanceProximity = iDiscoverChanceProximityMax;
    if (kDiscoveryLocation.IsValid()) {
        const Map::Instance * const pkMap = Context::Globals::GetMap();
        if (pkMap) {
            const Map::Plot::Instance * const pkDiscoveryLocation = pkMap->GetPlot(kDiscoveryLocation);
            if (pkDiscoveryLocation &&
                pkDiscoveryLocation->GetContinentType() != GameCore::ContinentTypes(-1)) {
                for (const GameCore::Game::SecretSociety & kSociety : m_vSecretSocieties.get()) {
                    if (!kSociety.m_kLocationFounded.IsValid() || kSociety.m_eType == eSociety) continue;
                    const Map::Plot::Instance * const pkLocationFounded =
                        pkMap->GetPlot(kSociety.m_kLocationFounded);
                    if (pkLocationFounded &&
                        pkLocationFounded->GetContinentType() == pkDiscoveryLocation->GetContinentType()) {
                        iDiscoverChanceProximity -= iDiscoverChanceProximityChangePerPreviousDiscovery;
                    }
                }
            }
        }
    }
    const int proximity = iDiscoverChanceProximity > iDiscoverChanceProximityMin
        ? iDiscoverChanceProximity : iDiscoverChanceProximityMin;
    iDiscoverChanceProximity = proximity < iDiscoverChanceProximityMax ? proximity : iDiscoverChanceProximityMax;

    const int iDiscoverChanceAwarenessMax = 50;
    const int iDiscoverChanceAwarenessMin = 10;
    int iDiscoverChanceAwareness = iDiscoverChanceAwarenessMax;
    const GameCore::Game::SecretSociety * pkSociety = GetSociety(eSociety);
    if (pkSociety) {
        int iNumAware = pkSociety->m_vAwarePlayers.size();
        int iNumMajors = Player::Manager::GetInstance().GetWasEverAliveMajorsCount();
        if (iNumMajors > 0 && iNumMajors >= iNumAware) {
            FixedPoint xAwareRatio = FixedPoint(iNumAware) / FixedPoint(iNumMajors);
            FixedPoint xUnawareRatio = FixedPoint(1) - xAwareRatio;
            iDiscoverChanceAwareness =
                (xUnawareRatio * FixedPoint(iDiscoverChanceAwarenessMax)).AsInt();
        }
    }
    const int awareness = iDiscoverChanceAwareness > iDiscoverChanceAwarenessMin
        ? iDiscoverChanceAwareness : iDiscoverChanceAwarenessMin;
    iDiscoverChanceAwareness = awareness < iDiscoverChanceAwarenessMax ? awareness : iDiscoverChanceAwarenessMax;

    const int iDiscoverChanceMax = 100;
    FixedPoint xDiscoverChance(iDiscoverChanceProximity + iDiscoverChanceAwareness);
    xDiscoverChance = xDiscoverChance.ScaleByPercentage(
        FixedPoint(iFinalPercentChanceMultiplier), nullptr);
    // The original clamp evaluates its lower bound again on the uncapped path.
    const int iDiscoverChance =
        (xDiscoverChance.AsInt() > 0 ? xDiscoverChance.AsInt() : 0) < iDiscoverChanceMax
            ? (xDiscoverChance.AsInt() > 0 ? xDiscoverChance.AsInt() : 0) : iDiscoverChanceMax;

    String::Basic sEvent;
    sEvent.Format("Attempted Discovery by Player %d (chance = %d out of %d)",
        ePlayer, iDiscoverChance, iDiscoverChanceMax);
    LogEvent(eSociety, sEvent);
    int iRoll = EditParent()->GetRandNum(
        100, "Rolling for chance to discover a Secret Society");
    if (iDiscoverChance > iRoll) DiscoverSociety(ePlayer, eSociety, kDiscoveryLocation);
}













// Linux XP2 RVA 0x2dcd310
void SecretSocietyManager::JoinSociety(GameCore::PlayerTypes ePlayer,
                                      GameCore::SecretSocietyTypes eSociety) {
    if (!Player::Manager::Get().IsMajor(ePlayer) || !IsAllowedToUse(ePlayer)) return;
    GameCore::Game::SecretSociety * pkSociety = EditSociety(eSociety);
    if (!pkSociety) return;
    const GameCore::Definition::SecretSociety * const pkSocietyInfo =
        Definitions::GetSecretSocietyDefinitions().Find(static_cast<uint32>(eSociety));
    if (!pkSocietyInfo || !IsAware(ePlayer, eSociety) ||
        IsMember(ePlayer, eSociety) || IsMemberOfAnySociety(ePlayer)) return;
    pkSociety->m_vMemberPlayers.push_back(ePlayer);

    Reporting::Event::Send(0x83d6ba74u, static_cast<int>(ePlayer),
        static_cast<int>(eSociety));
    Reporting::Notification::Send(ePlayer,
        0x5edb214eu,
        Reporting::Value(0xd6fcf3e4u, static_cast<int>(ePlayer)),
        Reporting::Value(0xa1fbc372u, static_cast<int>(eSociety)));
    EditParent()->GetSignals().OnPlayerJoinedSecretSociety.Dispatch(ePlayer, eSociety);

    for (GameCore::PlayerTypes eMember : pkSociety->m_vMemberPlayers) {
        if (eMember == ePlayer) continue;
        const GameCore::Player::Instance & kPlayer = Player::Manager::Get().GetPlayer(ePlayer);
        const GameCore::Player::Instance & kMember = Player::Manager::Get().GetPlayer(eMember);
        if (!kPlayer.IsAlive() || !kMember.IsAlive()) continue;
        if (!kPlayer.GetDiplomacy().HasMet(eMember) ||
            !kMember.GetDiplomacy().HasMet(ePlayer)) continue;
        Localization::String szMessage = Localization::Lookup(
            "LOC_NOTIFICATION_SECRETSOCIETY_LEADER_JOINED_MESSAGE");
        szMessage << kPlayer.GetConfiguration().GetPlayerName();
        szMessage << pkSocietyInfo->GetName();
        Localization::String szSummary = Localization::Lookup(
            "LOC_NOTIFICATION_SECRETSOCIETY_LEADER_JOINED_SUMMARY");
        szSummary << kPlayer.GetConfiguration().GetPlayerName();
        szSummary << pkSocietyInfo->GetName();
        Reporting::Notification::Send(eMember,
            0x918e668au, GameCore::PlotCoord(),
            szMessage, szSummary);
    }

    String::Basic sEvent;
    sEvent.Format("Player %d Joins", ePlayer);
    LogEvent(eSociety, sEvent);
    for (GameCore::Player::Instance * pkOtherPlayer :
         Player::Manager::Get().GetWasEverAliveMajors()) {
        if (!pkOtherPlayer || pkOtherPlayer->GetID() == ePlayer) continue;
        if (!pkOtherPlayer->GetDiplomacy().HasMet(ePlayer) ||
            static_cast<int>(pkOtherPlayer->GetDiplomacy().GetVisibilityOn(ePlayer)) < 3) continue;
        if (IsAware(pkOtherPlayer->GetID(), eSociety)) continue;
        DiscoverSociety(pkOtherPlayer->GetID(), eSociety, GameCore::PlotCoord());
    }
}





















} // namespace GameCore::Game

namespace GameCore::Game {



} // namespace GameCore::Game

#include "AutoVariableBodies.hpp"
