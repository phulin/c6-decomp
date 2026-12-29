#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_RebellionTag.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/Unit_RebellionTag.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221e590
void Unit_RebellionTag::SetForbiddenTag(const char * forbiddenTag) {
    if (forbiddenTag) m_ForbiddenTag = forbiddenTag;
    else m_ForbiddenTag.Clear();
}

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/Unit_RebellionTagCollectionBuilder.cpp.h"

namespace GameCore::Definition {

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
