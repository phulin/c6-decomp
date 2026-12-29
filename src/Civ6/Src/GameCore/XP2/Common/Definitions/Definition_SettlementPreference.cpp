#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SettlementPreference.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x210a4a0
int32 GameCore::Definition::SettlementPreference::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2217ac0
void SettlementPreference::SetPreferenceType(const char * preferenceType) {
    if (preferenceType) {
        m_PreferenceType = preferenceType;
        m_PreferenceTypeHash = GameCore::Utilities::MakeHash(preferenceType);
    } else {
        m_PreferenceType.Clear();
        m_PreferenceTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2217b40
GameCore::Definition::SettlementPreference * SettlementPreferenceCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226e4c0
    auto* row = new SettlementPreference();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPreferenceType(nullptr);
    } else {
        row->SetPreferenceType(query->GetText(1));
    }
    return row;
}

} // namespace GameCore::Definition

namespace GameCore::Definition {

// Linux XP2 RVA 0x2217be0
const char * SettlementPreferenceCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from SettlementPreferences";
}

// Linux XP2 RVA 0x2217bf0
const char * SettlementPreferenceCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, PreferenceType FROM SettlementPreferences ORDER BY rowid";
}

} // namespace GameCore::Definition
