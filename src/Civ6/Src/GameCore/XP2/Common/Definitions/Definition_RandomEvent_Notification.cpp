#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Notification.parts/RandomEvent_Notification.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/RandomEvent_Notification.cpp.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Notification.h"
#include "au/GameCore/Definition/RandomEvent_NotificationCollectionBuilder.cpp.h"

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

} // namespace GameCore::Definition
