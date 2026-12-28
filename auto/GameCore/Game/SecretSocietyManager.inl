#pragma once
#include "GameCore/Game/SecretSocietyManager.hpp"
#include "FAutoVariableAccess.inl"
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
inline void SecretSocietyManager::InitializeLogging() {
    ::String::Basic header("Turn, SecretSociety, Event");
    Context::Globals::GetLogging()->SetLogFileName(
        0x92bed9bcu, L"Game_SecretSocietyManager.csv", 0, header.c_str());
    Context::Globals::GetLogging()->SetTypeEnabled(0x92bed9bcu, true);
}
}
namespace GameCore::Game {
inline void SecretSocietyManager::OnGovernorAppointed(const Governor::Instance* governor) {
    if (!governor) return;
    for (const auto* society : Definitions::GetSecretSocietyDefinitions()) {
        if (!society || !society->GetGovernorReference()) continue;
        const auto type = static_cast<SecretSocietyTypes>(society->GetCollectionIndex());
        const auto required = static_cast<GovernorTypes>(society->GetGovernorReference()->GetCollectionIndex());
        if (required == governor->GetType()) JoinSociety(governor->GetOwner(), type);
    }
}
}
namespace GameCore::Game {
inline SecretSocietyManager * SecretSocietyManager::CreateComponent() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.cpp",
        99, 51, 0) SecretSocietyManager();
}
}
namespace GameCore::Game {
}
namespace GameCore::Game {
inline bool SecretSocietyManager::IsAllowedToUse(GameCore::PlayerTypes ePlayer) const {
    if (!IsActive()) return false;
    if (Context::Globals::GetConfiguration()->IsAnyMultiplayer()) {
        if (!Player::Manager::Get().IsHuman(ePlayer)) return true;
        const auto eAllowance = Capabilities::Manager::Get().GetAllowance(ePlayer, 0x3d643d2eu);
        return eAllowance == AllowanceTypes::Full || eAllowance == AllowanceTypes::View;
    }
    return Game::GetInstance().GetLocalPlayer() == GameCore::PlayerTypes(-1) ||
        Capabilities::Manager::Get().GetAllowance(ePlayer, 0x3d643d2eu) == AllowanceTypes::Full;
}
}
namespace GameCore::Game {
inline bool SecretSocietyManager::IsMember(GameCore::PlayerTypes ePlayer,
                                    GameCore::SecretSocietyTypes eSociety) const {
    if (eSociety == GameCore::SecretSocietyTypes(-1) || !IsAllowedToUse(ePlayer)) return false;
    const GameCore::Game::SecretSociety * const pkSociety = GetSociety(eSociety);
    if (!pkSociety) return false;
    for (GameCore::PlayerTypes eMember : pkSociety->m_vMemberPlayers) {
        if (eMember == ePlayer) return true;
    }
    return false;
}
}
namespace GameCore::Game {
inline GameCore::SecretSocietyTypes SecretSocietyManager::GetSocietyMembership(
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
}
namespace GameCore::Game {
inline bool SecretSocietyManager::IsAware(GameCore::PlayerTypes ePlayer,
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
}
namespace GameCore::Game {
inline bool SecretSocietyManager::IsAwareOfAnySociety(GameCore::PlayerTypes ePlayer) const {
    const auto & vSocieties = m_vSecretSocieties.get();
    if (!vSocieties.empty()) {
        for (auto it = vSocieties.begin(), itEnd = vSocieties.end(); it != itEnd; ++it) {
            if (IsAware(ePlayer, it->m_eType)) return true;
        }
    }
    return false;
}
}
namespace GameCore::Game {
inline GameCore::Game::SecretSociety * SecretSocietyManager::EditSociety(
    GameCore::SecretSocietyTypes eSociety) {
    if (eSociety == GameCore::SecretSocietyTypes(-1) || m_vSecretSocieties.get().empty()) return nullptr;
    auto & vSocieties = m_vSecretSocieties.edit();
    for (GameCore::Game::SecretSociety & kSociety : vSocieties) {
        if (kSociety.m_eType == eSociety) return &kSociety;
    }
    return nullptr;
}
}
namespace GameCore::Game {
inline int SecretSocietyManager::GetNumPlayersInSociety(GameCore::SecretSocietyTypes society) const {
    if (society == GameCore::SecretSocietyTypes(-1)) return 0;
    const GameCore::Game::SecretSociety * pkSociety = GetSociety(society);
    return pkSociety ? pkSociety->m_vMemberPlayers.size() : 0;
}
}
namespace GameCore::Game {
inline const GameCore::Game::SecretSocietyManager & SecretSocietyManager::Get() {
    return *static_cast<const SecretSocietyManager*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}
}
namespace GameCore::Game {
inline GameCore::Game::SecretSocietyManager & SecretSocietyManager::Edit() {
    return *static_cast<SecretSocietyManager*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}
}
namespace GameCore::Game {
inline void SecretSocietyManager::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}
}
namespace GameCore::Game {
inline void SecretSocietyManager::Initialize(Game::IInstance* parent) {
    m_pkParent = parent;
    SecretSocietyManager::Reset();
    SubscribeToSignals();
    InitializeLogging();
}
}
namespace GameCore::Game {
inline void SecretSocietyManager::LogEvent(SecretSocietyTypes eSociety, ::String::Basic sEvent) {
    Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(0x92bed9bcu);
    if (!log || !log->IsEnabled() || !GetParent()) return;
    const auto* definition = Definitions::GetSecretSocietyDefinitions().Find(static_cast<uint32>(eSociety));
    const char* name = definition ? definition->GetName() : "None";
    const int gameTurn = GetParent()->GetCurrentGameTurn();
    ::String::Basic text("");
    text.Format("%d, %s, %s", gameTurn, name, sEvent.c_str());
    log->Message(text.c_str());
}
}
namespace GameCore::Game {
inline void SecretSocietyManager::OnGameEraChanged(GameCore::EraTypes eOldEra,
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
                    eMember, 0x04000066u,
                    GameCore::PlotCoord(), szMessage, szSummary);
            }
        }
    }
}
}
namespace GameCore::Game {
inline void SecretSocietyManager::OnFindWonder(GameCore::PlayerTypes ePlayer,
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
}
namespace GameCore::Game {
inline void SecretSocietyManager::OnImprovementDestroyedByUnit(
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
}
namespace GameCore::Game {
inline void SecretSocietyManager::OnPlayerGaveInfluenceToken(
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
}
namespace GameCore::Game {
inline void SecretSocietyManager::OnUnitTriggerGoodyHut(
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
}
namespace GameCore::Game {
inline void SecretSocietyManager::OnDiplomaticVisibilityChanged(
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
}
namespace GameCore::Game {
inline SecretSocietyManager::SecretSocietyManager()
    : m_syncArchive(*this, AutoVariableString("Game::SecretSocietyManager"),
          AutoVariable::GetSyncManager()),
      m_vSecretSocieties(AutoVariableString("m_vSecretSocieties"), m_syncArchive) {
    GameCore::Player::ComponentID kComponentID(
        GameCore::PlayerTypes(-1), 0,
        GameCore::Player::ComponentID::GAME_SECRETSOCIETIESMANAGER);
    m_syncArchive.SetID(kComponentID.GetBits());
}
}
namespace GameCore::Game {
inline void SecretSocietyManager::Reset() {
    m_vSecretSocieties.edit().clear();
}
}
namespace GameCore::Game {
inline void SecretSocietyManager::UnsubscribeFromSignals() {
    m_kOnGovernorAppointedHandle.Unsubscribe();
    m_kOnGameEraChangedHandle.Unsubscribe();
    m_kOnFindWonderHandle.Unsubscribe();
    m_kOnImprovementDestroyedByUnitHandle.Unsubscribe();
    m_kOnPlayerGaveInfluenceTokenHandle.Unsubscribe();
    m_kOnUnitTriggerGoodyHutHandle.Unsubscribe();
    m_kOnDiplomaticVisibilityChangedHandle.Unsubscribe();
}
}
namespace GameCore::Game {
inline bool SecretSocietyManager::IsMemberOfAnySociety(GameCore::PlayerTypes ePlayer) const {
    return GetSocietyMembership(ePlayer) != static_cast<GameCore::SecretSocietyTypes>(-1);
}
}
namespace GameCore::Game {
inline void SecretSocietyManager::CreateSociety(GameCore::SecretSocietyTypes eSociety,
                                         GameCore::PlotCoord kDiscoveryLocation) {
    if (GetSociety(eSociety) || !GetParent()) return;
    GameCore::Game::SecretSociety kSociety(eSociety);
    kSociety.m_iTurnFounded = GetParent()->GetCurrentGameTurn();
    kSociety.m_kLocationFounded = kDiscoveryLocation;
    m_vSecretSocieties.edit().push_back(kSociety);
}
}
namespace GameCore::Game {
inline void SecretSocietyManager::DiscoverSociety(GameCore::PlayerTypes ePlayer,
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

    Reporting::Event::Send(0xeace7288u, static_cast<int>(ePlayer),
        static_cast<int>(eSociety));
    Reporting::Notification::Send(ePlayer,
        0xc9d2ed78u,
        Reporting::Value(0xd6fcf3e4u, static_cast<int>(ePlayer)),
        Reporting::Value(0xa1fbc372u, static_cast<int>(eSociety)),
        Reporting::Value(0x38f292c8u, bFirstDiscoveryForPlayer));
    EditParent()->GetSignals().OnPlayerDiscoveredSecretSociety.Dispatch(ePlayer, eSociety);
    String::Basic sEvent;
    sEvent.Format("Discovered by Player %d", ePlayer);
    LogEvent(eSociety, sEvent);
}
}
namespace GameCore::Game {
inline void SecretSocietyManager::LeaveSociety(GameCore::PlayerTypes ePlayer,
                                        GameCore::SecretSocietyTypes eSociety) {
    if (!Player::Manager::Get().IsMajor(ePlayer)) return;
    GameCore::Game::SecretSociety * pkSociety = EditSociety(eSociety);
    if (!pkSociety || !IsAware(ePlayer, eSociety) || !IsMember(ePlayer, eSociety)) return;
    eastl::remove(pkSociety->m_vMemberPlayers.begin(), pkSociety->m_vMemberPlayers.end(), ePlayer);
    Reporting::Event::Send(0x6de27f3du, static_cast<int>(ePlayer),
        static_cast<int>(eSociety));
    EditParent()->GetSignals().OnPlayerLeftSecretSociety.Dispatch(ePlayer, eSociety);
    String::Basic sEvent;
    sEvent.Format("Player %d Leaves", ePlayer);
    LogEvent(eSociety, sEvent);
}
}
namespace GameCore::Game {
inline GameCore::SecretSocietyTypes SecretSocietyManager::AreMembersOfSameSociety(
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
}
namespace GameCore::Game {
inline bool SecretSocietyManager::IsKnownMemberOfDifferentSociety(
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
}
namespace GameCore::Game {
inline void SecretSocietyManager::Uninitialize() {
    SecretSocietyManager::Reset();
    UnsubscribeFromSignals();
}
}
namespace GameCore::Game {
inline const GameCore::Game::Instance * SecretSocietyManager::GetParent() const {
    return static_cast<Game::Instance*>(m_pkParent);
}
}
namespace GameCore::Game {
inline GameCore::Game::Instance * SecretSocietyManager::EditParent() {
    return static_cast<Game::Instance*>(m_pkParent);
}
}
namespace GameCore::Game {
inline bool SecretSocietyManager::IsActive() const {
    return Capabilities::Manager::Get().HasCapability(0x3d643d2eu);
}
}
