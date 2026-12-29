#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Notification.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2209590
RandomEvent_Notification * RandomEvent_NotificationCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2245ee0
    auto* row = new RandomEvent_Notification();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetCompilationRadius(nullptr);
    } else {
        row->SetCompilationRadius(query->GetInt(1));
    }
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetMaxTurn(nullptr);
    } else {
        row->SetMaxTurn(query->GetInt(2));
    }
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetMinTurn(nullptr);
    } else {
        row->SetMinTurn(query->GetInt(3));
    }
    row->SetNotificationType(query->GetText(4));
    row->SetRandomEventType(query->GetText(5));
    row->SetSummary(query->GetText(6));
    row->SetTitle(query->GetText(7));
    return row;
}

// Linux XP2 RVA 0x22094d0
void RandomEvent_Notification::SetNotificationType(const char * notificationType) {
    if (notificationType) {
        m_NotificationType = notificationType;
        m_NotificationTypeHash = GameCore::Utilities::MakeHash(notificationType);
    } else {
        m_NotificationType.Empty();
        m_NotificationTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2209510
void RandomEvent_Notification::SetRandomEventType(const char * randomEventType) {
    if (randomEventType) {
        m_RandomEventType = randomEventType;
        m_RandomEventTypeHash = GameCore::Utilities::MakeHash(randomEventType);
    } else {
        m_RandomEventType.Empty();
        m_RandomEventTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2209550
void RandomEvent_Notification::SetSummary(const char * summary) {
    if (summary) {
        m_Summary = summary;
    } else {
        m_Summary.Empty();
    }
}

// Linux XP2 RVA 0x2209570
void RandomEvent_Notification::SetTitle(const char * title) {
    if (title) {
        m_Title = title;
    } else {
        m_Title.Empty();
    }
}

// Linux XP2 RVA 0x22097a0
const char * RandomEvent_NotificationCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from RandomEvent_Notifications";
}

// Linux XP2 RVA 0x22097b0
const char * RandomEvent_NotificationCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CompilationRadius, MaxTurn, MinTurn, NotificationType, RandomEventType, Summary, Title"
           " FROM RandomEvent_Notifications ORDER BY rowid";
}

} // namespace GameCore::Definition
