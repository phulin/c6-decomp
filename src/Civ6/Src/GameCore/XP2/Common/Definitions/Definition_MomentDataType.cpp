#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MomentDataType.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231cfd0
const char * MomentDataType::GetTypeName() const {
    return m_MomentDataType.c_str();
}

// Linux XP2 RVA 0x2203070
MomentDataType * MomentDataTypeCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223f320
    auto* row = new MomentDataType();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetMomentDataType(query->GetText(1));
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetName(nullptr);
    } else {
        row->SetName(query->GetInt(2));
    }
    return row;
}

// Linux XP2 RVA 0x2203030
void MomentDataType::SetMomentDataType(const char * momentDataType) {
    if (momentDataType) {
        m_MomentDataType = momentDataType;
        m_MomentDataTypeHash = GameCore::Utilities::MakeHash(momentDataType);
    } else {
        m_MomentDataType.Empty();
        m_MomentDataTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2203160
const char * MomentDataTypeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from MomentDataTypes";
}

// Linux XP2 RVA 0x2203170
const char * MomentDataTypeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, MomentDataType, Name FROM MomentDataTypes ORDER BY rowid";
}

} // namespace GameCore::Definition
