#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SavingType.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x210d560
int32 GameCore::Definition::SavingType::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x231e1f0
const char * SavingType::GetTypeName() const {
    return m_SavingType.c_str();
}

// Linux XP2 RVA 0x2216f00
GameCore::Definition::SavingType * SavingTypeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226dbc0
    auto* row = new SavingType();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetSavingType(query->GetText(1));
    return row;
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SavingType.parts/SavingType.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2216ec0
void SavingType::SetSavingType(const char * savingType) {
    if (savingType) {
        m_SavingType = savingType;
        m_SavingTypeHash = GameCore::Utilities::MakeHash(savingType);
    } else {
        m_SavingType.Empty();
        m_SavingTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2216f80
const char * SavingTypeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from SavingTypes";
}

// Linux XP2 RVA 0x2216f90
const char * SavingTypeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, SavingType FROM SavingTypes ORDER BY rowid";
}

} // namespace GameCore::Definition
