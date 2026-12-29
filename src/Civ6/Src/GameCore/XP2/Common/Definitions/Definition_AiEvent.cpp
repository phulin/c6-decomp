#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiEvent.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiEvent.parts/AiEvent.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e87b0
GameCore::Definition::AiEvent * AiEventCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2221480
    auto* row = new AiEvent();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetEventType(query->GetText(1));
    return row;
}

// Linux XP2 RVA 0x21e8770
void AiEvent::SetEventType(const char * eventType) {
    if (eventType) {
        m_EventType = eventType;
        m_EventTypeHash = GameCore::Utilities::MakeHash(eventType);
    } else {
        m_EventType.Empty();
        m_EventTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21e8830
const char * AiEventCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from AiEvents";
}

// Linux XP2 RVA 0x21e8840
const char * AiEventCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, EventType FROM AiEvents ORDER BY rowid";
}

} // namespace GameCore::Definition
