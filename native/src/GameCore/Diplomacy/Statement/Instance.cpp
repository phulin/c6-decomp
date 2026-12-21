#include "GameCore/Diplomacy/Statement/Instance.hpp"
#include "Data/TypedVariantManager.hpp"
#include "Data/VariantModifierType.hpp"
#include "Data/VariantValueType.hpp"
#include "GameCore/Diplomacy/Action/StatementResult.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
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

// Linux XP2 RVA 0x29110a0
PlayerTypes Instance::GetFromPlayer() const { return m_eFromPlayer; }

// Linux XP2 RVA 0x2915470
void Instance::SetFromPlayer(PlayerTypes ePlayer) { m_eFromPlayer = ePlayer; }

// Linux XP2 RVA 0x29110b0
PlayerTypes Instance::GetToPlayer() const { return m_eToPlayer; }

// Linux XP2 RVA 0x2915480
void Instance::SetToPlayer(PlayerTypes ePlayer) { m_eToPlayer = ePlayer; }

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

// Linux XP2 RVA 0x2917d10
void Instance::SetInitiator(PlayerTypes ePlayer) { m_eInitiator = ePlayer; }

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
