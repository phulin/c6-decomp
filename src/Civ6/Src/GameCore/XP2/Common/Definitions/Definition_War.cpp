#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_War.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221f5b0
void War::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Clear();
}

// Linux XP2 RVA 0x221f610
void War::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Clear();
}

// Linux XP2 RVA 0x221f6b0
GameCore::Definition::War * WarCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22779e0
    auto* row = new War();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetDescription(nullptr);
    } else {
        row->SetDescription(query->GetText(1));
    }
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetName(nullptr);
    } else {
        row->SetName(query->GetText(2));
    }
    row->SetWarType(query->GetText(3));
    return row;
}

} // namespace GameCore::Definition

namespace GameCore::Definition {

// Linux XP2 RVA 0x221f670
void War::SetWarType(const char * warType) {
    if (warType) {
        m_WarType = warType;
        m_WarTypeHash = GameCore::Utilities::MakeHash(warType);
    } else {
        m_WarType.Empty();
        m_WarTypeHash = 0;
    }
}

// Linux XP2 RVA 0x221f7b0
const char * WarCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Wars";
}

// Linux XP2 RVA 0x221f7c0
const char * WarCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Description, Name, WarType FROM Wars ORDER BY rowid";
}

} // namespace GameCore::Definition
