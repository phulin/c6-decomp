#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Game/SecretSociety.cpp.h"
#include "au/Serialization/GameCore/Game/SecretSocietyManager.cpp.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Reconstruction/inc/c6elems.hpp"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.parts/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.parts/Type.inl"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "au/GameCore/Game/SecretSocietyManager.cpp.h"
#include "Reconstruction/src/AutoVariable/ToString.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "au/GameCore/Game/SecretSociety.cpp.h"

namespace Serialization {

static const int CurrentVersion = 1;

// Linux XP2 RVA 0x2dcbba0
OStream& operator<<(OStream& stream, const GameCore::Game::SecretSociety& value) {
    stream << CurrentVersion;
    stream << value.m_eType;
    stream << value.m_iLevel;
    stream << value.m_iTurnFounded;
    stream << value.m_kLocationFounded;
    stream << value.m_vMemberPlayers;
    stream << value.m_vAwarePlayers;
    return stream;
}

// Linux XP2 RVA 0x2dcbc10
IStream& operator>>(IStream& stream, GameCore::Game::SecretSociety& value) {
    int version;
    stream >> version;
    stream >> value.m_eType;
    stream >> value.m_iLevel;
    stream >> value.m_iTurnFounded;
    stream >> value.m_kLocationFounded;
    stream >> value.m_vMemberPlayers;
    stream >> value.m_vAwarePlayers;
    return stream;
}

// Linux XP2 RVA 0x2dcbc80
OStream& operator<<(OStream& stream, const GameCore::Game::SecretSocietyManager& value) {
    stream << CurrentVersion;
    stream << value.m_vSecretSocieties.get();
    return stream;
}

} // namespace Serialization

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

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::Game {

void SecretSocietyManager::InitializeLogging() {
    ::String::Basic header("Turn, SecretSociety, Event");
    Context::Globals::GetLogging()->SetLogFileName(
        0x92bed9bcu, L"Game_SecretSocietyManager.csv", 0, header.c_str());
    Context::Globals::GetLogging()->SetTypeEnabled(0x92bed9bcu, true);
}

void SecretSocietyManager::OnGovernorAppointed(const Governor::Instance* governor) {
    if (!governor) return;
    for (const auto* society : Definitions::GetSecretSocietyDefinitions()) {
        if (!society || !society->GetGovernorReference()) continue;
        const auto type = static_cast<SecretSocietyTypes>(society->GetCollectionIndex());
        const auto required = static_cast<GovernorTypes>(society->GetGovernorReference()->GetCollectionIndex());
        if (required == governor->GetType()) JoinSociety(governor->GetOwner(), type);
    }
}

SecretSocietyManager * SecretSocietyManager::CreateComponent() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_XP1("Game_SecretSocietyManager.cpp"),
        99, 51, 0) SecretSocietyManager();
}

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

bool SecretSocietyManager::IsAwareOfAnySociety(GameCore::PlayerTypes ePlayer) const {
    const auto & vSocieties = m_vSecretSocieties.get();
    if (!vSocieties.empty()) {
        for (auto it = vSocieties.begin(), itEnd = vSocieties.end(); it != itEnd; ++it) {
            if (IsAware(ePlayer, it->m_eType)) return true;
        }
    }
    return false;
}

GameCore::Game::SecretSociety * SecretSocietyManager::EditSociety(
    GameCore::SecretSocietyTypes eSociety) {
    if (eSociety == GameCore::SecretSocietyTypes(-1) || m_vSecretSocieties.get().empty()) return nullptr;
    auto & vSocieties = m_vSecretSocieties.edit();
    for (GameCore::Game::SecretSociety & kSociety : vSocieties) {
        if (kSociety.m_eType == eSociety) return &kSociety;
    }
    return nullptr;
}

void SecretSocietyManager::Initialize(Game::IInstance* parent) {
    m_pkParent = parent;
    SecretSocietyManager::Reset();
    SubscribeToSignals();
    InitializeLogging();
}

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
                    eMember, 0x04000066u,
                    GameCore::PlotCoord(), szMessage, szSummary);
            }
        }
    }
}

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

SecretSocietyManager::SecretSocietyManager()
    : m_syncArchive(*this, AutoVariableString("Game::SecretSocietyManager"),
          AutoVariable::GetSyncManager()),
      m_vSecretSocieties(AutoVariableString("m_vSecretSocieties"), m_syncArchive) {
    GameCore::Player::ComponentID kComponentID(
        GameCore::PlayerTypes(-1), 0,
        GameCore::Player::ComponentID::GAME_SECRETSOCIETIESMANAGER);
    m_syncArchive.SetID(kComponentID.GetBits());
}

void SecretSocietyManager::Reset() {
    m_vSecretSocieties.edit().clear();
}

bool SecretSocietyManager::IsMemberOfAnySociety(GameCore::PlayerTypes ePlayer) const {
    return GetSocietyMembership(ePlayer) != static_cast<GameCore::SecretSocietyTypes>(-1);
}

void SecretSocietyManager::CreateSociety(GameCore::SecretSocietyTypes eSociety,
                                         GameCore::PlotCoord kDiscoveryLocation) {
    if (GetSociety(eSociety) || !GetParent()) return;
    GameCore::Game::SecretSociety kSociety(eSociety);
    kSociety.m_iTurnFounded = GetParent()->GetCurrentGameTurn();
    kSociety.m_kLocationFounded = kDiscoveryLocation;
    m_vSecretSocieties.edit().push_back(kSociety);
}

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

void SecretSocietyManager::Uninitialize() {
    SecretSocietyManager::Reset();
    UnsubscribeFromSignals();
}

} // namespace GameCore::Game

// Linux XP2 RVA 0x2dce460
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::SecretSociety & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::Game {

AutoVariableString SecretSociety::toString() const {
    AutoVariableString text;
    text.reserve(0x200);
    text.sprintf("m_eType = %i, m_iLevel = %i, m_iTurnFounded = %d, m_kLocationFounded = (%d,%d)",
        m_eType, m_iLevel, m_iTurnFounded, m_kLocationFounded.x, m_kLocationFounded.y);
    text += ", m_vMemberPlayers = ";
    AutoVariable::toStringVec(text, m_vMemberPlayers);
    text += ", m_vAwarePlayers = ";
    AutoVariable::toStringVec(text, m_vAwarePlayers);
    return text;
}

} // namespace GameCore::Game
