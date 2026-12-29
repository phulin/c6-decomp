#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CityEvent.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CityEvent.parts/CityEvent.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CityEvent.parts/CityEventCollectionBuilder.auto.inl"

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

} // namespace GameCore::Definition
