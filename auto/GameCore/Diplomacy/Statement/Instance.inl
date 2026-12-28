#pragma once
#include "GameCore/Diplomacy/Statement/Instance.hpp"
#include "GameCore/Diplomacy/Statement/Instance.inl"
#include "GameCore/Diplomacy/Session/Instance.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "GameCore/Player/Instance.hpp"
namespace GameCore::Diplomacy::Statement {
inline void Instance::SetSubType(SubTypes::Type eSubType) { m_eSubType = eSubType; }
}
namespace GameCore::Diplomacy::Statement {
inline const AI::AiStateInformation& Instance::GetAiInformation() const { return m_xAiStateInformation; }
}
namespace GameCore::Diplomacy::Statement {
inline void Instance::SetAiInformation(const AI::AiStateInformation& info) { m_xAiStateInformation = info; }
}
namespace GameCore::Diplomacy::Statement {
inline SessionID Instance::GetSessionID() const { return m_idSession; }
}
namespace GameCore::Diplomacy::Statement {
inline void Instance::SetSessionID(SessionID id) { m_idSession = id; }
}
namespace GameCore::Diplomacy::Statement {
inline PlayerTypes Instance::GetInitiator() const { return m_eInitiator; }
}
namespace GameCore::Diplomacy::Statement {
inline ResponseTypes::Type Instance::GetResponseType() const { return m_eResponseType; }
}
namespace GameCore::Diplomacy::Statement {
inline void Instance::SetResponseType(ResponseTypes::Type eResponseType) { m_eResponseType = eResponseType; }
}
namespace GameCore::Diplomacy::Statement {
inline void Instance::ProcessResultAction() {}
}
namespace GameCore::Diplomacy::Statement {
inline Instance::Instance()
    : m_eType(Types::Type::NO_DIPLOMACY_TYPE), m_eSubType(SubTypes::Type::NONE), m_eInitiator(PlayerTypes::NO_PLAYER),
      m_eFromPlayer(PlayerTypes::NO_PLAYER), m_eToPlayer(PlayerTypes::NO_PLAYER), m_idSession(~0u),
      m_eFromPlayerMood(MoodTypes::Type::UNDEFINED), m_eToPlayerMood(MoodTypes::Type::UNDEFINED),
      m_eResponseType(ResponseTypes::Type::NONE) {}
}
