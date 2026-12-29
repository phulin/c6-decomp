#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TargetType.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2219420
GameCore::Definition::TargetType * TargetTypeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2270970
    auto* row = new TargetType();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetTargetType(query->GetText(1));
    return row;
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TargetType.parts/TargetType.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22193e0
void TargetType::SetTargetType(const char * targetType) {
    if (targetType) {
        m_TargetType = targetType;
        m_TargetTypeHash = GameCore::Utilities::MakeHash(targetType);
    } else {
        m_TargetType.Empty();
        m_TargetTypeHash = 0;
    }
}

// Linux XP2 RVA 0x22194a0
const char * TargetTypeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from TargetTypes";
}

// Linux XP2 RVA 0x22194b0
const char * TargetTypeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, TargetType FROM TargetTypes ORDER BY rowid";
}

} // namespace GameCore::Definition
