#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CityEvent.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CityEvent.parts/CityEvent.auto.inl"

// Linux XP2 RVA 0x210e160
int32 GameCore::Definition::CityEvent::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x231b230
const char * CityEvent::GetTypeName() const {
    return m_EventType.c_str();
}

// Linux XP2 RVA 0x21eed80
GameCore::Definition::CityEvent * CityEventCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2228420
    auto* row = new CityEvent();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetEventType(query->GetText(1));
    return row;
}

// Linux XP2 RVA 0x21eed40
void CityEvent::SetEventType(const char * eventType) {
    if (eventType) {
        m_EventType = eventType;
        m_EventTypeHash = GameCore::Utilities::MakeHash(eventType);
    } else {
        m_EventType.Empty();
        m_EventTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21eee00
const char * CityEventCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from CityEvents";
}

// Linux XP2 RVA 0x21eee10
const char * CityEventCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, EventType FROM CityEvents ORDER BY rowid";
}

} // namespace GameCore::Definition
