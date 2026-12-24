#include "GameCore/Definition/CivilizationTraitCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/CivilizationTrait.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f01b0
GameCore::Definition::CivilizationTrait * CivilizationTraitCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222a7f0
    auto* row = new CivilizationTrait();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCivilizationType(query->GetText(1));
    row->SetTraitType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x21f0250
const char * CivilizationTraitCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from CivilizationTraits";
}

// Linux XP2 RVA 0x21f0260
const char * CivilizationTraitCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CivilizationType, TraitType FROM CivilizationTraits ORDER BY rowid";
}

} // namespace GameCore::Definition
