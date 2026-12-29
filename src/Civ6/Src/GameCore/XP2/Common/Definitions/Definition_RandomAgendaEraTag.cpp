#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaEraTag.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2207ff0
GameCore::Definition::RandomAgendaEraTag * RandomAgendaEraTagCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2244650
    auto* row = new RandomAgendaEraTag();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAgendaTag(query->GetText(1));
    row->SetEraType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x2207fb0
void RandomAgendaEraTag::SetAgendaTag(const char * agendaTag) {
    if (agendaTag) {
        m_AgendaTag = agendaTag;
    } else {
        m_AgendaTag.Empty();
    }
}

// Linux XP2 RVA 0x2207fd0
void RandomAgendaEraTag::SetEraType(const char * eraType) {
    if (eraType) {
        m_EraType = eraType;
    } else {
        m_EraType.Empty();
    }
}

// Linux XP2 RVA 0x2208090
const char * RandomAgendaEraTagCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from RandomAgendaEraTags";
}

// Linux XP2 RVA 0x22080a0
const char * RandomAgendaEraTagCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AgendaTag, EraType FROM RandomAgendaEraTags ORDER BY rowid";
}

} // namespace GameCore::Definition
