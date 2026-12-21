#include "GameCore/Definition/PseudoYieldCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/PseudoYield.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2207900
GameCore::Definition::PseudoYield * PseudoYieldCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22441b0
    auto* row = new PseudoYield();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDefaultValue(query->GetFloat(1));
    row->SetPseudoYieldType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x22079a0
const char * PseudoYieldCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from PseudoYields";
}

// Linux XP2 RVA 0x22079b0
const char * PseudoYieldCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, DefaultValue, PseudoYieldType FROM PseudoYields ORDER BY rowid";
}

} // namespace GameCore::Definition
