#include "GameCore/Diplomacy/Statement/Instance.inl"
#include "Data/TypedVariantManager.hpp"
#include "Data/TypedVariantVectorMap.hpp"
#include "Data/VariantModifierType.hpp"
#include "Data/VariantValueType.hpp"
#include "GameCore/Diplomacy/Action/StatementResult.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Diplomacy/Session/Instance.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "Localization/String.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"

namespace GameCore::Diplomacy::Statement {

// Linux XP2 RVA 0x2918110
// Linux XP2 RVA 0x2918120
Instance::~Instance() = default;

// Linux XP2 RVA 0x29156d0
Types::Type Instance::GetType() const { return m_eType; }

// Linux XP2 RVA 0x29156e0
SubTypes::Type Instance::GetSubType() const { return m_eSubType; }

// Linux XP2 RVA 0x291b2a0
void Instance::SetSubType(SubTypes::Type eSubType) { m_eSubType = eSubType; }

// Linux XP2 RVA 0x29199b0
const AI::AiStateInformation& Instance::GetAiInformation() const { return m_xAiStateInformation; }

// Linux XP2 RVA 0x2915490
void Instance::SetAiInformation(const AI::AiStateInformation& info) { m_xAiStateInformation = info; }

// Linux XP2 RVA 0x29151a0
SessionID Instance::GetSessionID() const { return m_idSession; }

// Linux XP2 RVA 0x2917d00
void Instance::SetSessionID(SessionID id) { m_idSession = id; }

// Linux XP2 RVA 0x29156c0
PlayerTypes Instance::GetInitiator() const { return m_eInitiator; }

// Linux XP2 RVA 0x2915180
ResponseTypes::Type Instance::GetResponseType() const { return m_eResponseType; }

// Linux XP2 RVA 0x2915190
void Instance::SetResponseType(ResponseTypes::Type eResponseType) { m_eResponseType = eResponseType; }

// Linux XP2 RVA 0x2918620
void Instance::ProcessResultAction() {}

// Linux XP2 RVA 0x2918080
Instance::Instance()
    : m_eType(Types::Type::NO_DIPLOMACY_TYPE), m_eSubType(SubTypes::Type::NONE), m_eInitiator(PlayerTypes::NO_PLAYER),
      m_eFromPlayer(PlayerTypes::NO_PLAYER), m_eToPlayer(PlayerTypes::NO_PLAYER), m_idSession(~0u),
      m_eFromPlayerMood(MoodTypes::Type::UNDEFINED), m_eToPlayerMood(MoodTypes::Type::UNDEFINED),
      m_eResponseType(ResponseTypes::Type::NONE) {}

// Linux XP2 RVA 0x29180d0
Instance::Instance(Types::Type eType)
    : m_eType(eType), m_eSubType(SubTypes::Type::NONE), m_eInitiator(PlayerTypes::NO_PLAYER),
      m_eFromPlayer(PlayerTypes::NO_PLAYER), m_eToPlayer(PlayerTypes::NO_PLAYER), m_idSession(~0u),
      m_eFromPlayerMood(MoodTypes::Type::UNDEFINED), m_eToPlayerMood(MoodTypes::Type::UNDEFINED),
      m_eResponseType(ResponseTypes::Type::NONE) {}

// Linux XP2 RVA 0x2918130
PlayerTypes Instance::GetOtherPlayer(PlayerTypes ePlayer) const { return GetFromPlayer() == ePlayer ? GetToPlayer() : GetFromPlayer(); }

// Linux XP2 RVA 0x2918160
InitiatorTypes::Type Instance::GetInitiatorType() const {
    const auto& players = Player::Manager::GetInstance();
    if (!players.IsValid(GetInitiator())) return InitiatorTypes::Type::NO_INITIATOR_TYPE;
    return players.GetPlayer(GetInitiator()).IsHuman() ? InitiatorTypes::Type::HUMAN : InitiatorTypes::Type::AI;
}

// Linux XP2 RVA 0x29181c0
void Instance::Process(GameCore::Diplomacy::Session::Instance* pkSession) {
    if (GetResponseType() == ResponseTypes::Type::INITIAL) {
        auto& players = Player::Manager::GetInstance();
        if (players.GetPlayer(GetToPlayer()).IsHuman() &&
            GetFromPlayer() == GameCore::Context::Globals::GetLocalPlayer()) {
            Manager::CloseSession(GetSessionID());
            return;
        }
    }
    if (GetToPlayer() != GameCore::Context::Globals::GetLocalPlayer()) return;

    ParameterMap kParameters;
    ToVariants(kParameters, pkSession);
    GameCore::Reporting::Event::Send(0xfc731e25u, kParameters);
}

// Linux XP2 RVA 0x2918290
void Instance::ToVariants(ParameterMap& kMap, const GameCore::Diplomacy::Session::Instance* pkSession) const {
    kMap.SetVariant(0xbaef29beu, static_cast<uint>(m_eType));
    kMap.SetVariant(0x1226a98fu, static_cast<uint>(m_eSubType));
    kMap.SetVariant(0x381588cbu, static_cast<int>(m_eInitiator));
    kMap.SetVariant(0x9c594affu, static_cast<int>(m_eFromPlayer));
    kMap.SetVariant(0x18383f56u, static_cast<int>(m_eToPlayer));
    kMap.SetVariant(0x7f30e862u, m_idSession);
    kMap.SetVariant(0xb387e941u, static_cast<uint>(m_eFromPlayerMood));
    kMap.SetVariant(0x47ed08aau, static_cast<uint>(m_eToPlayerMood));
    kMap.SetVariant(0x9bba1fc1u, static_cast<uint>(m_eResponseType));
    kMap.SetVariant(0xec12c74au, static_cast<uint>(m_xAiStateInformation.iStatementReasonHash));
    kMap.SetVariant(0xaa26a82au, m_xAiStateInformation.iModifierHash);
    if (pkSession) {
        const auto* previous = pkSession->GetResponseStatement(GetToPlayer());
        kMap.SetVariant(0x27035944u, !previous || previous->GetType() != GetType());
        kMap.SetVariant(0x9ec5f4e8u,
                        pkSession->GetStatementCount(GetToPlayer(), GameCore::Diplomacy::ANY_DIRECTION));
    }
}

// Linux XP2 RVA 0x2918420
void Instance::FromVariants(const ParameterMap& kMap) {
    if (const auto* value = kMap.FindVariant(0xbaef29beu))
        m_eType = static_cast<Types::Type>(static_cast<uint>(*value));
    if (kMap.FindVariant(0x1226a98fu))
        m_eSubType = static_cast<SubTypes::Type>(static_cast<uint>(kMap.GetVariant(0x1226a98fu)));
    if (kMap.FindVariant(0x381588cbu))
        m_eInitiator = static_cast<PlayerTypes>(static_cast<int>(kMap.GetVariant(0x381588cbu)));
    if (const auto* value = kMap.FindVariant(0x9c594affu))
        m_eFromPlayer = static_cast<PlayerTypes>(static_cast<int>(*value));
    if (const auto* value = kMap.FindVariant(0x18383f56u))
        m_eToPlayer = static_cast<PlayerTypes>(static_cast<int>(*value));
    if (const auto* value = kMap.FindVariant(0x7f30e862u))
        m_idSession = static_cast<GameCore::Diplomacy::SessionID>(static_cast<uint>(*value));
    if (const auto* value = kMap.FindVariant(0xb387e941u))
        m_eFromPlayerMood = static_cast<MoodTypes::Type>(static_cast<uint>(*value));
    if (const auto* value = kMap.FindVariant(0x47ed08aau))
        m_eToPlayerMood = static_cast<MoodTypes::Type>(static_cast<uint>(*value));
    if (const auto* value = kMap.FindVariant(0x9bba1fc1u))
        m_eResponseType = static_cast<ResponseTypes::Type>(static_cast<uint>(*value));
    if (const auto* value = kMap.FindVariant(0xec12c74au))
        m_xAiStateInformation.iStatementReasonHash = static_cast<AI::AiReasonTypes::Type>(static_cast<uint>(*value));
    if (const auto* value = kMap.FindVariant(0xaa26a82au))
        m_xAiStateInformation.iModifierHash = static_cast<uint>(*value);
}

// Linux XP2 RVA 0x29185b0
Instance* Instance::MakeResponse(ResponseTypes::Type eResponseType) const { return MakeResponse(eResponseType, m_eSubType, nullptr); }

// Linux XP2 RVA 0x29185c0
Instance* Instance::MakeResponse(ResponseTypes::Type eResponseType, SubTypes::Type eSubType) const { return MakeResponse(eResponseType, eSubType, nullptr); }

// Linux XP2 RVA 0x29185d0
Instance* Instance::MakeResponse(ResponseTypes::Type eResponseType, SubTypes::Type eSubType, Instance* pkDestination) const {
    auto* response = pkDestination ? pkDestination : Manager::Create(m_eType);
    response->m_eSubType = eSubType;
    response->m_eInitiator = m_eInitiator;
    response->m_eFromPlayer = m_eToPlayer;
    response->m_eToPlayer = m_eFromPlayer;
    response->m_eFromPlayerMood = m_eToPlayerMood;
    response->m_eToPlayerMood = m_eFromPlayerMood;
    response->m_idSession = m_idSession;
    response->m_eResponseType = eResponseType;
    return response;
}

// Linux XP2 RVA 0x2918630
void Instance::SendResultAction() { Manager::SendAction(Action::StatementResult::Create(*this)); }

// Linux XP2 RVA 0x2918640
void Instance::SendNotification(const GameCore::Diplomacy::Session::Instance* pkSession, bool bIsProcessing) const {
    if (bIsProcessing) return;

    ParameterMap kParameters;
    ToVariants(kParameters, pkSession);
    Localization::String kMessage;
    Localization::String kSummary;
    if (GetNotificationText(kMessage, kSummary)) {
        GameCore::Reporting::Notification::Send(GetToPlayer(), GameCore::Reporting::Notification::Type(0xe661da67u),
                                                kMessage, kSummary, kParameters);
    } else {
        GameCore::Reporting::Notification::Send(GetToPlayer(), GameCore::Reporting::Notification::Type(0xe661da67u),
                                                kParameters);
    }
    GameCore::Reporting::Notification::Manager::Edit().Update(GetToPlayer());
}

// Linux XP2 RVA 0x2918ae0
void Instance::Register() {
    auto& manager = *::Data::TypedVariantManager::GetDefault();
    manager.RegisterKey("StatementType", ::Data::VariantValueType::dvt_UInt32, ::Data::VariantModifierType::dvt_NoModifiers);
    manager.RegisterKey("StatementSubType", ::Data::VariantValueType::dvt_UInt32, ::Data::VariantModifierType::dvt_NoModifiers);
    manager.RegisterKey("Initiator", ::Data::VariantValueType::dvt_UInt32, ::Data::VariantModifierType::dvt_NoModifiers);
    manager.RegisterKey("FromPlayer", ::Data::VariantValueType::dvt_Int32, ::Data::VariantModifierType::dvt_NoModifiers);
    manager.RegisterKey("ToPlayer", ::Data::VariantValueType::dvt_Int32, ::Data::VariantModifierType::dvt_NoModifiers);
    manager.RegisterKey("SessionID", ::Data::VariantValueType::dvt_UInt32, ::Data::VariantModifierType::dvt_NoModifiers);
    manager.RegisterKey("FromPlayerMood", ::Data::VariantValueType::dvt_UInt32, ::Data::VariantModifierType::dvt_NoModifiers);
    manager.RegisterKey("ToPlayerMood", ::Data::VariantValueType::dvt_UInt32, ::Data::VariantModifierType::dvt_NoModifiers);
    manager.RegisterKey("ResponseType", ::Data::VariantValueType::dvt_UInt32, ::Data::VariantModifierType::dvt_NoModifiers);
    manager.RegisterKey("AiReason", ::Data::VariantValueType::dvt_UInt32, ::Data::VariantModifierType::dvt_NoModifiers);
    manager.RegisterKey("AiModifier", ::Data::VariantValueType::dvt_UInt32, ::Data::VariantModifierType::dvt_NoModifiers);
    manager.RegisterKey("IsFirstStatementOfType", ::Data::VariantValueType::dvt_UInt32, ::Data::VariantModifierType::dvt_NoModifiers);
    manager.RegisterKey("SessionStatementIndex", ::Data::VariantValueType::dvt_UInt32, ::Data::VariantModifierType::dvt_NoModifiers);
}

} // namespace GameCore::Diplomacy::Statement
