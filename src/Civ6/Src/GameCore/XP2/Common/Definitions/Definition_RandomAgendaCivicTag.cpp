#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaCivicTag.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2207ef0
GameCore::Definition::RandomAgendaCivicTag * RandomAgendaCivicTagCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22445e0
    auto* row = new RandomAgendaCivicTag();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAgendaTag(query->GetText(1));
    row->SetCivicType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x2207eb0
void RandomAgendaCivicTag::SetAgendaTag(const char * agendaTag) {
    if (agendaTag) {
        m_AgendaTag = agendaTag;
    } else {
        m_AgendaTag.Empty();
    }
}

// Linux XP2 RVA 0x2207ed0
void RandomAgendaCivicTag::SetCivicType(const char * civicType) {
    if (civicType) {
        m_CivicType = civicType;
    } else {
        m_CivicType.Empty();
    }
}

// Linux XP2 RVA 0x2207f90
const char * RandomAgendaCivicTagCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from RandomAgendaCivicTags";
}

// Linux XP2 RVA 0x2207fa0
const char * RandomAgendaCivicTagCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AgendaTag, CivicType FROM RandomAgendaCivicTags ORDER BY rowid";
}

} // namespace GameCore::Definition
