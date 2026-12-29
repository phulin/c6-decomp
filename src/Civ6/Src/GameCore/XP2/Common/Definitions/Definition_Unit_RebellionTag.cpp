#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_RebellionTag.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221e590
void Unit_RebellionTag::SetForbiddenTag(const char * forbiddenTag) {
    if (forbiddenTag) m_ForbiddenTag = forbiddenTag;
    else m_ForbiddenTag.Clear();
}

// Linux XP2 RVA 0x221e610
GameCore::Definition::Unit_RebellionTag * Unit_RebellionTagCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2277290
    auto* row = new Unit_RebellionTag();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetForbiddenTag(nullptr);
    } else {
        row->SetForbiddenTag(query->GetText(1));
    }
    row->SetNumCreated(query->GetInt(2));
    row->SetRebellionLevel(query->GetInt(3));
    row->SetTag(query->GetText(4));
    return row;
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_RebellionTag.parts/Unit_RebellionTag.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221e5f0
void Unit_RebellionTag::SetTag(const char * tag) {
    if (tag) {
        m_Tag = tag;
    } else {
        m_Tag.Empty();
    }
}

// Linux XP2 RVA 0x221e710
const char * Unit_RebellionTagCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Unit_RebellionTags";
}

// Linux XP2 RVA 0x221e720
const char * Unit_RebellionTagCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ForbiddenTag, NumCreated, RebellionLevel, Tag FROM Unit_RebellionTags ORDER BY rowid";
}

} // namespace GameCore::Definition
