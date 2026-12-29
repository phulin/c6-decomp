#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Notification.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2d2e8c0
bool GameCore::Definition::Notification::IsVisibleInUI() const {
    return m_VisibleInUI;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x22048d0
void Notification::SetGroupType(const char * groupType) {
    if (groupType) {
        m_GroupType = groupType;
        m_GroupTypeHash = GameCore::Utilities::MakeHash(groupType);
    } else {
        m_GroupType.Clear();
        m_GroupTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2204950
void Notification::SetIcon(const char * icon) {
    if (icon) m_Icon = icon;
    else m_Icon.Clear();
}

// Linux XP2 RVA 0x22049b0
void Notification::SetMessage(const char * message) {
    if (message) m_Message = message;
    else m_Message.Clear();
}

// Linux XP2 RVA 0x2204a50
void Notification::SetSeverityType(const char * severityType) {
    if (severityType) {
        m_SeverityType = severityType;
        m_SeverityTypeHash = GameCore::Utilities::MakeHash(severityType);
    } else {
        m_SeverityType.Clear();
        m_SeverityTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2204ad0
void Notification::SetSubType(const char * subType) {
    if (subType) {
        m_SubType = subType;
        m_SubTypeHash = GameCore::Utilities::MakeHash(subType);
    } else {
        m_SubType.Clear();
        m_SubTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2204b50
void Notification::SetSummary(const char * summary) {
    if (summary) m_Summary = summary;
    else m_Summary.Clear();
}

// Linux XP2 RVA 0x2cd0340
const char * Notification::GetIcon() const {
    return m_Icon.IsValid() ? m_Icon.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x2204bb0
GameCore::Definition::Notification * NotificationCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2241040
    auto* row = new Notification();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsAutoActivate(query->GetBool(1));
    row->SetIsAutoNotify(query->GetBool(2));
    row->SetIsExpiresEndOfNextTurn(query->GetBool(3));
    row->SetIsExpiresEndOfTurn(query->GetBool(4));
    if (query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetGroupType(nullptr);
    } else {
        row->SetGroupType(query->GetText(5));
    }
    if (query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetIcon(nullptr);
    } else {
        row->SetIcon(query->GetText(6));
    }
    if (query->ColumnType(7) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetMessage(nullptr);
    } else {
        row->SetMessage(query->GetText(7));
    }
    row->SetNotificationType(query->GetText(8));
    if (query->ColumnType(9) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetSeverityType(nullptr);
    } else {
        row->SetSeverityType(query->GetText(9));
    }
    row->SetIsShowIconSinglePlayer(query->GetBool(10));
    if (query->ColumnType(11) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetSubType(nullptr);
    } else {
        row->SetSubType(query->GetText(11));
    }
    if (query->ColumnType(12) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetSummary(nullptr);
    } else {
        row->SetSummary(query->GetText(12));
    }
    row->SetIsVisibleInUI(query->GetBool(13));
    return row;
}

// Linux XP2 RVA 0x2204a10
void Notification::SetNotificationType(const char * notificationType) {
    if (notificationType) {
        m_NotificationType = notificationType;
        m_NotificationTypeHash = GameCore::Utilities::MakeHash(notificationType);
    } else {
        m_NotificationType.Empty();
        m_NotificationTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2204e60
const char * NotificationCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Notifications";
}

// Linux XP2 RVA 0x2204e70
const char * NotificationCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AutoActivate, AutoNotify, ExpiresEndOfNextTurn, ExpiresEndOfTurn, GroupType, Icon, "
           "Message, NotificationType, SeverityType, ShowIconSinglePlayer, SubType, Summary, VisibleInUI FROM "
           "Notifications ORDER BY rowid";
}

} // namespace GameCore::Definition
