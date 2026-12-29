#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CoastalLowland.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CoastalLowland.parts/CoastalLowland.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f0370
GameCore::Definition::CoastalLowland * CoastalLowlandCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222a860
    auto* row = new CoastalLowland();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCoastalLowlandType(query->GetText(1));
    row->SetDescription(query->GetText(2));
    row->SetFloodedEvent(query->GetText(3));
    row->SetName(query->GetText(4));
    row->SetSubmergedEvent(query->GetText(5));
    return row;
}

// Linux XP2 RVA 0x21f0270
void CoastalLowland::SetCoastalLowlandType(const char * coastalLowlandType) {
    if (coastalLowlandType) {
        m_CoastalLowlandType = coastalLowlandType;
        m_CoastalLowlandTypeHash = GameCore::Utilities::MakeHash(coastalLowlandType);
    } else {
        m_CoastalLowlandType.Empty();
        m_CoastalLowlandTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21f02b0
void CoastalLowland::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Empty();
}

// Linux XP2 RVA 0x21f02d0
void CoastalLowland::SetFloodedEvent(const char * floodedEvent) {
    if (floodedEvent) {
        m_FloodedEvent = floodedEvent;
        m_FloodedEventHash = GameCore::Utilities::MakeHash(floodedEvent);
    } else {
        m_FloodedEvent.Empty();
        m_FloodedEventHash = 0;
    }
}

// Linux XP2 RVA 0x21f0310
void CoastalLowland::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}

// Linux XP2 RVA 0x21f0330
void CoastalLowland::SetSubmergedEvent(const char * submergedEvent) {
    if (submergedEvent) {
        m_SubmergedEvent = submergedEvent;
        m_SubmergedEventHash = GameCore::Utilities::MakeHash(submergedEvent);
    } else {
        m_SubmergedEvent.Empty();
        m_SubmergedEventHash = 0;
    }
}

// Linux XP2 RVA 0x21f0470
const char * CoastalLowlandCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from CoastalLowlands";
}

// Linux XP2 RVA 0x21f0480
const char * CoastalLowlandCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CoastalLowlandType, Description, FloodedEvent, Name, SubmergedEvent FROM "
           "CoastalLowlands ORDER BY rowid";
}

} // namespace GameCore::Definition
