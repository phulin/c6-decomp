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

namespace GameCore::Game {

// Linux XP2 RVA 0x2dcc690
void SecretSocietyManager::InitializeLogging() {
    ::String::Basic header("Turn, SecretSociety, Event");
    Context::Globals::GetLogging()->SetLogFileName(
        0x92bed9bcu, L"Game_SecretSocietyManager.csv", 0, header.c_str());
    Context::Globals::GetLogging()->SetTypeEnabled(0x92bed9bcu, true);
}

// Linux XP2 RVA 0x2dcc260
void SecretSocietyManager::Initialize(Game::IInstance* parent) {
    m_pkParent = parent;
    SecretSocietyManager::Reset();
    SubscribeToSignals();
    InitializeLogging();
}

// Linux XP2 RVA 0x2dccf70
void SecretSocietyManager::LogEvent(SecretSocietyTypes eSociety, ::String::Basic sEvent) {
    Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(0x92bed9bcu);
    if (!log || !log->IsEnabled() || !GetParent()) return;
    const auto* definition = Definitions::GetSecretSocietyDefinitions().Find(static_cast<uint32>(eSociety));
    const char* name = definition ? definition->GetName() : "None";
    const int gameTurn = GetParent()->GetCurrentGameTurn();
    ::String::Basic text("");
    text.Format("%d, %s, %s", gameTurn, name, sEvent.c_str());
    log->Message(text.c_str());
}

// Linux XP2 RVA 0x2dcd970
void SecretSocietyManager::OnGovernorAppointed(const Governor::Instance* governor) {
    if (!governor) return;
    for (const auto* society : Definitions::GetSecretSocietyDefinitions()) {
        if (!society || !society->GetGovernorReference()) continue;
        const auto type = static_cast<SecretSocietyTypes>(society->GetCollectionIndex());
        const auto required = static_cast<GovernorTypes>(society->GetGovernorReference()->GetCollectionIndex());
        if (required == governor->GetType()) JoinSociety(governor->GetOwner(), type);
    }
}

// Linux XP2 RVA 0x2dcda30
void SecretSocietyManager::OnGameEraChanged(GameCore::EraTypes eOldEra,
                                             GameCore::EraTypes eNewEra) {
    for (const GameCore::Game::SecretSociety & kSociety : m_vSecretSocieties.get()) {
        const GameCore::Definition::SecretSociety * const pkSocietyInfo =
            Definitions::GetSecretSocietyDefinitions().Find(static_cast<uint32>(kSociety.m_eType));
        if (!pkSocietyInfo || !pkSocietyInfo->GetGovernorReference()) continue;
        const GameCore::GovernorTypes eGovernor = static_cast<GameCore::GovernorTypes>(
            pkSocietyInfo->GetGovernorReference()->GetCollectionIndex());
        const GameCore::Definition::Governor * const pkGovernorInfo =
            Definitions::GetGovernorDefinitions().Find(static_cast<uint32>(eGovernor));
        if (!pkGovernorInfo) continue;
        for (const GameCore::Definition::GovernorPromotion * const pkPromotionInfo :
             pkGovernorInfo->GetPromotionCollection()) {
            const GameCore::Definition::GovernorPromotionCondition * const pkPromotionConditionInfo =
                Definitions::GetGovernorPromotionConditionDefinitions().Find(
                    pkPromotionInfo->GetGovernorPromotionTypeHash());
            if (!pkPromotionConditionInfo) continue;
            if (!pkPromotionConditionInfo->GetEarliestGameEraReference()) continue;
            const GameCore::EraTypes ePromotionEra = static_cast<GameCore::EraTypes>(
                pkPromotionConditionInfo->GetEarliestGameEraReference()->GetCollectionIndex());
            if (ePromotionEra != eNewEra) continue;
            for (GameCore::PlayerTypes eMember : kSociety.m_vMemberPlayers) {
                Localization::String szMessage = Localization::Lookup(
                    "LOC_NOTIFICATION_SECRETSOCIETY_LEVEL_UP_MESSAGE");
                Localization::String szSummary = Localization::Lookup(
                    "LOC_NOTIFICATION_SECRETSOCIETY_LEVEL_UP_SUMMARY");
                szSummary << pkSocietyInfo->GetName();
                GameCore::Reporting::Notification::Send(
                    eMember, GameCore::Reporting::Notification::Type(0x04000066u),
                    GameCore::PlotCoord(), szMessage, szSummary);
            }
        }
    }
}

// Linux XP2 RVA 0x2dcdca0
void SecretSocietyManager::OnFindWonder(GameCore::PlayerTypes ePlayer,
                                         GameCore::FeatureTypes eNaturalWonderFeature,
                                         GameCore::PlotCoord kLocation) {
    if (!Player::Manager::Get().IsMajor(ePlayer) ||
        eNaturalWonderFeature == GameCore::FeatureTypes(-1)) return;
    for (const GameCore::Definition::SecretSociety * const pkSocietyInfo :
         Definitions::GetSecretSocietyDefinitions()) {
        if (!pkSocietyInfo || pkSocietyInfo->GetDiscoverAtNaturalWonderBaseChance() <= 0) continue;
        const GameCore::SecretSocietyTypes eSociety =
            static_cast<GameCore::SecretSocietyTypes>(pkSocietyInfo->GetCollectionIndex());
        if (IsAware(ePlayer, eSociety)) continue;
        AttemptDiscoverSociety(ePlayer, eSociety, kLocation,
            pkSocietyInfo->GetDiscoverAtNaturalWonderBaseChance());
    }
}

// Linux XP2 RVA 0x2dcdda0
void SecretSocietyManager::OnImprovementDestroyedByUnit(
    GameCore::ImprovementTypes eImprovement, const GameCore::Unit::Instance * pkUnit) {
    if (!pkUnit || !Player::Manager::Get().IsMajor(pkUnit->GetOwner())) return;
    if (Context::Globals::GetMap()->GetImprovementBuilder().GetBarbarianCampImprovement() != eImprovement)
        return;
    for (const GameCore::Definition::SecretSociety * const pkSocietyInfo :
         Definitions::GetSecretSocietyDefinitions()) {
        if (!pkSocietyInfo || pkSocietyInfo->GetDiscoverAtBarbarianCampBaseChance() <= 0) continue;
        const GameCore::SecretSocietyTypes eSociety =
            static_cast<GameCore::SecretSocietyTypes>(pkSocietyInfo->GetCollectionIndex());
        if (IsAware(pkUnit->GetOwner(), eSociety)) continue;
        const GameCore::PlayerTypes ePlayer = pkUnit->GetOwner();
        AttemptDiscoverSociety(ePlayer, eSociety, pkUnit->GetLocation(),
            pkSocietyInfo->GetDiscoverAtBarbarianCampBaseChance());
    }
}

// Linux XP2 RVA 0x2dcded0
void SecretSocietyManager::OnPlayerGaveInfluenceToken(
    const GameCore::Player::Instance * pkPlayer,
    const GameCore::Player::Instance * pkRecipient, int iTokensGiven,
    GameCore::PlayerTypes eSuzerainBeforeChange, bool bLevyActiveBeforeGift) {
    if (!pkPlayer || !pkPlayer->IsMajor() || !pkRecipient ||
        !pkRecipient->IsMinor() || iTokensGiven <= 0) return;
    if (pkRecipient->GetInfluence().GetTokensReceived(pkPlayer->GetID()) != iTokensGiven) return;
    for (const GameCore::Definition::SecretSociety * const pkSocietyInfo :
         Definitions::GetSecretSocietyDefinitions()) {
        if (!pkSocietyInfo || pkSocietyInfo->GetDiscoverAtCityStateBaseChance() <= 0) continue;
        const GameCore::SecretSocietyTypes eSociety =
            static_cast<GameCore::SecretSocietyTypes>(pkSocietyInfo->GetCollectionIndex());
        if (IsAware(pkPlayer->GetID(), eSociety)) continue;
        GameCore::PlotCoord kRecipientLocation;
        kRecipientLocation.SetInvalid();
        const GameCore::City::IInstance * pkCapital = pkRecipient->GetCities().GetCapitalCity();
        if (pkCapital) kRecipientLocation = pkCapital->GetLocation();
        AttemptDiscoverSociety(pkPlayer->GetID(), eSociety, kRecipientLocation,
            pkSocietyInfo->GetDiscoverAtCityStateBaseChance());
    }
}

// Linux XP2 RVA 0x2dce070
void SecretSocietyManager::OnUnitTriggerGoodyHut(
    const GameCore::Unit::Instance * pkUnit, GameCore::GoodyHutTypes eGoodyHut) {
    if (!pkUnit || !Player::Manager::Get().IsMajor(pkUnit->GetOwner()) ||
        eGoodyHut == GameCore::GoodyHutTypes(-1)) return;
    for (const GameCore::Definition::SecretSociety * const pkSocietyInfo :
         Definitions::GetSecretSocietyDefinitions()) {
        if (!pkSocietyInfo || pkSocietyInfo->GetDiscoverAtGoodyHutBaseChance() <= 0) continue;
        const GameCore::SecretSocietyTypes eSociety =
            static_cast<GameCore::SecretSocietyTypes>(pkSocietyInfo->GetCollectionIndex());
        if (IsAware(pkUnit->GetOwner(), eSociety)) continue;
        const GameCore::PlayerTypes ePlayer = pkUnit->GetOwner();
        AttemptDiscoverSociety(ePlayer, eSociety, pkUnit->GetLocation(),
            pkSocietyInfo->GetDiscoverAtGoodyHutBaseChance());
    }
}

// Linux XP2 RVA 0x2dce190
void SecretSocietyManager::OnDiplomaticVisibilityChanged(
    const GameCore::Player::Instance * pkViewingPlayer,
    const GameCore::Player::Instance * pkViewedPlayer) {
    if (!pkViewingPlayer || !pkViewedPlayer) return;
    const GameCore::PlayerTypes eViewingPlayer = pkViewingPlayer->GetID();
    const GameCore::PlayerTypes eViewedPlayer = pkViewedPlayer->GetID();
    if (!pkViewingPlayer->GetDiplomacy().HasMet(eViewedPlayer) ||
        static_cast<int>(pkViewingPlayer->GetDiplomacy().GetVisibilityOn(eViewedPlayer)) < 3) return;
    for (const GameCore::Definition::SecretSociety * const pkSocietyInfo :
         Definitions::GetSecretSocietyDefinitions()) {
        if (!pkSocietyInfo) continue;
        const GameCore::SecretSocietyTypes eSociety =
            static_cast<GameCore::SecretSocietyTypes>(pkSocietyInfo->GetCollectionIndex());
        if (IsAware(eViewingPlayer, eSociety) || !IsMember(eViewedPlayer, eSociety)) continue;
        DiscoverSociety(eViewingPlayer, eSociety, GameCore::PlotCoord());
    }
}

uint SecretSocietyManager::ms_uiComponentIndex = ~0u;
uint SecretSocietyManager::ms_uiComponentID = 0;

// Linux XP2 RVA 0x2dcbdc0
SecretSocietyManager * SecretSocietyManager::CreateComponent() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.cpp",
        99, 51, 0) SecretSocietyManager();
}

// Linux XP2 RVA 0x2dcbfb0
SecretSocietyManager::SecretSocietyManager()
    : m_syncArchive(*this, AutoVariableString("Game::SecretSocietyManager"),
          AutoVariable::GetSyncManager()),
      m_vSecretSocieties(AutoVariableString("m_vSecretSocieties"), m_syncArchive) {
    GameCore::Player::ComponentID kComponentID(
        GameCore::PlayerTypes(-1), 0,
        GameCore::Player::ComponentID::GAME_SECRETSOCIETIESMANAGER);
    m_syncArchive.SetID(kComponentID.GetBits());
}

// Linux XP2 RVA 0x2dcc1b0
// Linux XP2 RVA 0x2dcc240
SecretSocietyManager::~SecretSocietyManager() = default;

// Linux XP2 RVA 0x2dcc280
void SecretSocietyManager::Reset() {
    m_vSecretSocieties.edit().clear();
}

// Linux XP2 RVA 0x2dcc830
bool SecretSocietyManager::IsAllowedToUse(GameCore::PlayerTypes ePlayer) const {
    if (!IsActive()) return false;
    if (Context::Globals::GetConfiguration()->IsAnyMultiplayer()) {
        if (!Player::Manager::Get().IsHuman(ePlayer)) return true;
        const auto eAllowance = Capabilities::Manager::Get().GetAllowance(ePlayer, 0x3d643d2eu);
        return eAllowance == AllowanceTypes::Full || eAllowance == AllowanceTypes::View;
    }
    return Game::GetInstance().GetLocalPlayer() == GameCore::PlayerTypes(-1) ||
        Capabilities::Manager::Get().GetAllowance(ePlayer, 0x3d643d2eu) == AllowanceTypes::Full;
}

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

// Linux XP2 RVA 0x2dcc740
void SecretSocietyManager::UnsubscribeFromSignals() {
    m_kOnGovernorAppointedHandle.Unsubscribe();
    m_kOnGameEraChangedHandle.Unsubscribe();
    m_kOnFindWonderHandle.Unsubscribe();
    m_kOnImprovementDestroyedByUnitHandle.Unsubscribe();
    m_kOnPlayerGaveInfluenceTokenHandle.Unsubscribe();
    m_kOnUnitTriggerGoodyHutHandle.Unsubscribe();
    m_kOnDiplomaticVisibilityChangedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2dcc7c0
bool SecretSocietyManager::IsMember(GameCore::PlayerTypes ePlayer,
                                    GameCore::SecretSocietyTypes eSociety) const {
    if (eSociety == GameCore::SecretSocietyTypes(-1) || !IsAllowedToUse(ePlayer)) return false;
    const GameCore::Game::SecretSociety * const pkSociety = GetSociety(eSociety);
    if (!pkSociety) return false;
    for (GameCore::PlayerTypes eMember : pkSociety->m_vMemberPlayers) {
        if (eMember == ePlayer) return true;
    }
    return false;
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

// Linux XP2 RVA 0x2dcc920
GameCore::SecretSocietyTypes SecretSocietyManager::GetSocietyMembership(
    GameCore::PlayerTypes ePlayer) const {
    const auto & vSocieties = m_vSecretSocieties.get();
    GameCore::SecretSocietyTypes eMembership = static_cast<GameCore::SecretSocietyTypes>(-1);
    if (!vSocieties.empty()) {
        for (auto it = vSocieties.begin(), itEnd = vSocieties.end(); it != itEnd; ++it) {
            if (IsMember(ePlayer, it->m_eType)) {
                eMembership = it->m_eType;
                break;
            }
        }
    }
    return eMembership;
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

// Linux XP2 RVA 0x2dcc9a0
bool SecretSocietyManager::IsMemberOfAnySociety(GameCore::PlayerTypes ePlayer) const {
    return GetSocietyMembership(ePlayer) != static_cast<GameCore::SecretSocietyTypes>(-1);
}

// Linux XP2 RVA 0x2dcc9b0
bool SecretSocietyManager::IsAware(GameCore::PlayerTypes ePlayer,
                                   GameCore::SecretSocietyTypes eSociety) const {
    if (eSociety == GameCore::SecretSocietyTypes(-1)) return false;
    const GameCore::Game::SecretSociety * pkSociety = GetSociety(eSociety);
    if (!pkSociety) return false;
    const auto & vAwarePlayers = pkSociety->m_vAwarePlayers;
    auto it = vAwarePlayers.begin();
    const auto itEnd = vAwarePlayers.end();
    for (; it != itEnd; ++it) {
        if (*it == ePlayer) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2dcca10
bool SecretSocietyManager::IsAwareOfAnySociety(GameCore::PlayerTypes ePlayer) const {
    const auto & vSocieties = m_vSecretSocieties.get();
    if (!vSocieties.empty()) {
        for (auto it = vSocieties.begin(), itEnd = vSocieties.end(); it != itEnd; ++it) {
            if (IsAware(ePlayer, it->m_eType)) return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2dcca80
GameCore::Game::SecretSociety * SecretSocietyManager::EditSociety(
    GameCore::SecretSocietyTypes eSociety) {
    if (eSociety == GameCore::SecretSocietyTypes(-1) || m_vSecretSocieties.get().empty()) return nullptr;
    auto & vSocieties = m_vSecretSocieties.edit();
    for (GameCore::Game::SecretSociety & kSociety : vSocieties) {
        if (kSociety.m_eType == eSociety) return &kSociety;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2dccaf0
void SecretSocietyManager::CreateSociety(GameCore::SecretSocietyTypes eSociety,
                                         GameCore::PlotCoord kDiscoveryLocation) {
    if (GetSociety(eSociety) || !GetParent()) return;
    GameCore::Game::SecretSociety kSociety(eSociety);
    kSociety.m_iTurnFounded = GetParent()->GetCurrentGameTurn();
    kSociety.m_kLocationFounded = kDiscoveryLocation;
    m_vSecretSocieties.edit().push_back(kSociety);
}

// Linux XP2 RVA 0x2dcd090
void SecretSocietyManager::DiscoverSociety(GameCore::PlayerTypes ePlayer,
                                          GameCore::SecretSocietyTypes eSociety,
                                          GameCore::PlotCoord kDiscoveryLocation) {
    if (!Player::Manager::Get().IsMajor(ePlayer) ||
        eSociety == GameCore::SecretSocietyTypes(-1) || !IsAllowedToUse(ePlayer)) return;
    bool bFirstDiscoveryForPlayer = !IsAwareOfAnySociety(ePlayer);
    if (!GetSociety(eSociety)) CreateSociety(eSociety, kDiscoveryLocation);
    GameCore::Game::SecretSociety * pkSociety = EditSociety(eSociety);
    if (!pkSociety || IsAware(ePlayer, eSociety)) return;
    pkSociety->m_vAwarePlayers.push_back(ePlayer);
    if (bFirstDiscoveryForPlayer)
        Player::Governors::Edit(ePlayer).ChangeGovernorPoints(1);

    Reporting::Event::Send(Reporting::Event::Type(0xeace7288u), static_cast<int>(ePlayer),
        static_cast<int>(eSociety));
    Reporting::Notification::Send(ePlayer,
        Reporting::Notification::Type(0xc9d2ed78u),
        Reporting::Value(0xd6fcf3e4u, static_cast<int>(ePlayer)),
        Reporting::Value(0xa1fbc372u, static_cast<int>(eSociety)),
        Reporting::Value(0x38f292c8u, bFirstDiscoveryForPlayer));
    EditParent()->GetSignals().OnPlayerDiscoveredSecretSociety.Dispatch(ePlayer, eSociety);
    String::Basic sEvent;
    sEvent.Format("Discovered by Player %d", ePlayer);
    LogEvent(eSociety, sEvent);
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

    Reporting::Event::Send(Reporting::Event::Type(0x83d6ba74u), static_cast<int>(ePlayer),
        static_cast<int>(eSociety));
    Reporting::Notification::Send(ePlayer,
        Reporting::Notification::Type(0x5edb214eu),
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
            Reporting::Notification::Type(0x918e668au), GameCore::PlotCoord(),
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

// Linux XP2 RVA 0x2dcd7f0
void SecretSocietyManager::LeaveSociety(GameCore::PlayerTypes ePlayer,
                                        GameCore::SecretSocietyTypes eSociety) {
    if (!Player::Manager::Get().IsMajor(ePlayer)) return;
    GameCore::Game::SecretSociety * pkSociety = EditSociety(eSociety);
    if (!pkSociety || !IsAware(ePlayer, eSociety) || !IsMember(ePlayer, eSociety)) return;
    eastl::remove(pkSociety->m_vMemberPlayers.begin(), pkSociety->m_vMemberPlayers.end(), ePlayer);
    Reporting::Event::Send(Reporting::Event::Type(0x6de27f3du), static_cast<int>(ePlayer),
        static_cast<int>(eSociety));
    EditParent()->GetSignals().OnPlayerLeftSecretSociety.Dispatch(ePlayer, eSociety);
    String::Basic sEvent;
    sEvent.Format("Player %d Leaves", ePlayer);
    LogEvent(eSociety, sEvent);
}

// Linux XP2 RVA 0x2dce2b0
GameCore::SecretSocietyTypes SecretSocietyManager::AreMembersOfSameSociety(
    GameCore::PlayerTypes ePlayer1, GameCore::PlayerTypes ePlayer2) const {
    const auto & vSocieties = m_vSecretSocieties.get();
    GameCore::SecretSocietyTypes eSociety = static_cast<GameCore::SecretSocietyTypes>(-1);
    if (!vSocieties.empty()) {
        for (auto it = vSocieties.begin(), itEnd = vSocieties.end(); it != itEnd; ++it) {
            const bool bPlayer1Member = IsMember(ePlayer1, it->m_eType);
            const bool bPlayer2Member = IsMember(ePlayer2, it->m_eType);
            if (bPlayer1Member && bPlayer2Member) {
                eSociety = it->m_eType;
                break;
            }
        }
    }
    return eSociety;
}

// Linux XP2 RVA 0x2dce350
bool SecretSocietyManager::IsKnownMemberOfDifferentSociety(
    GameCore::PlayerTypes eViewingPlayer, GameCore::PlayerTypes eOtherPlayer) const {
    if (!m_vSecretSocieties.get().empty()) {
        if (IsMemberOfAnySociety(eViewingPlayer) && IsMemberOfAnySociety(eOtherPlayer)) {
            for (const GameCore::Game::SecretSociety & kSociety : m_vSecretSocieties.get()) {
                if (IsMember(eViewingPlayer, kSociety.m_eType)) continue;
                if (!IsAware(eViewingPlayer, kSociety.m_eType)) continue;
                if (IsMember(eOtherPlayer, kSociety.m_eType)) return true;
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x2dce430
int SecretSocietyManager::GetNumPlayersInSociety(GameCore::SecretSocietyTypes society) const {
    if (society == GameCore::SecretSocietyTypes(-1)) return 0;
    const GameCore::Game::SecretSociety * pkSociety = GetSociety(society);
    return pkSociety ? pkSociety->m_vMemberPlayers.size() : 0;
}

// Linux XP2 RVA 0x2dcc720
void SecretSocietyManager::Uninitialize() {
    SecretSocietyManager::Reset();
    UnsubscribeFromSignals();
}

// Linux XP2 RVA 0x2dcbd00
const GameCore::Game::SecretSocietyManager & SecretSocietyManager::Get() {
    return *static_cast<const SecretSocietyManager*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2dcbd20
GameCore::Game::SecretSocietyManager & SecretSocietyManager::Edit() {
    return *static_cast<SecretSocietyManager*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2dcbd40
void SecretSocietyManager::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}

// Linux XP2 RVA 0x2dcc7a0
const GameCore::Game::Instance * SecretSocietyManager::GetParent() const {
    return static_cast<Game::Instance*>(m_pkParent);
}

// Linux XP2 RVA 0x2dcc7b0
GameCore::Game::Instance * SecretSocietyManager::EditParent() {
    return static_cast<Game::Instance*>(m_pkParent);
}

} // namespace GameCore::Game

namespace GameCore::Game {

// Linux XP2 RVA 0x2dcd950
bool SecretSocietyManager::IsActive() const {
    return Capabilities::Manager::Get().HasCapability(0x3d643d2eu);
}

} // namespace GameCore::Game
