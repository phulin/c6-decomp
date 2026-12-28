#pragma once
#include "GameCore/Reporting/Notification/DiplomacySession.hpp"
#include "GameCore/Reporting/Notification/Instance.inl"
#include "GameCore/Diplomacy/Deal/Item/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Messages/DiplomacySession.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Diplomacy/Statement/Instance.inl"
#include "GameCore/Player/Diplomacy.hpp"
inline GameCore::Reporting::Notification::DiplomacySession::DiplomacySession() : Instance(GameCore::Notifications::Types::NOTIFICATION_DIPLOMACY_SESSION) {}
namespace GameCore::Reporting::Notification {
inline Diplomacy::Statement::Types::Type DiplomacySession::GetStatementType() const {
    const auto* value = m_kParameters.FindVariant(0xbaef29be);
    return Diplomacy::Statement::Types::Type(value ? uint(*value) : uint(-1));
}
}
