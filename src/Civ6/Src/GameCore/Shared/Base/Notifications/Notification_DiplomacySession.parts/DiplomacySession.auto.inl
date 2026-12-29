#pragma once
#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_DiplomacySession.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacySession.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
inline GameCore::Reporting::Notification::DiplomacySession::DiplomacySession() : Instance(GameCore::Notifications::Types::NOTIFICATION_DIPLOMACY_SESSION) {}
namespace GameCore::Reporting::Notification {
inline Diplomacy::Statement::Types::Type DiplomacySession::GetStatementType() const {
    const auto* value = m_kParameters.FindVariant(0xbaef29be);
    return Diplomacy::Statement::Types::Type(value ? uint(*value) : uint(-1));
}
}
