#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAiType.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231ef50
const char * UnitAiType::GetTypeName() const {
    return m_AiType.c_str();
}

// Linux XP2 RVA 0x221c680
UnitAiType * UnitAiTypeCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22755f0
    auto* row = new UnitAiType();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAiType(query->GetText(1));
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetIsPriority(Optional<bool>(nullptr));
    } else {
        row->SetIsPriority(Optional<bool>(query->GetBool(2)));
    }
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetTypeValue(Optional<int>(nullptr));
    } else {
        row->SetTypeValue(Optional<int>(query->GetInt(3)));
    }
    return row;
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAiType.parts/UnitAiType.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221c640
void UnitAiType::SetAiType(const char * aiType) {
    if (aiType) {
        m_AiType = aiType;
        m_AiTypeHash = GameCore::Utilities::MakeHash(aiType);
    } else {
        m_AiType.Empty();
        m_AiTypeHash = 0;
    }
}

// Linux XP2 RVA 0x221c7d0
const char * UnitAiTypeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from UnitAiTypes";
}

// Linux XP2 RVA 0x221c7e0
const char * UnitAiTypeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AiType, Priority, TypeValue FROM UnitAiTypes ORDER BY rowid";
}

} // namespace GameCore::Definition
