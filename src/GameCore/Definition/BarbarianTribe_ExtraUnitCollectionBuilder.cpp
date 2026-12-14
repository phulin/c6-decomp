#include "GameCore/Definition/BarbarianTribe_ExtraUnitCollectionBuilder.hpp"
#include "Database/interfaces.hpp"
#include "GameCore/Definition/barbarian_tribe_extra_unit.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ea6b0
BarbarianTribe_ExtraUnit* BarbarianTribe_ExtraUnitCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1* query) {
    auto row = std::make_unique<BarbarianTribe_ExtraUnit>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetNumber(query->GetInt(1));
    row->SetTribeType(query->GetText(2));
    row->SetUnitType(query->GetText(3));
    return row.release();
}

// Linux XP2 RVA 0x21ea770
const char* BarbarianTribe_ExtraUnitCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from BarbarianTribe_ExtraUnits";
}

// Linux XP2 RVA 0x21ea780
const char* BarbarianTribe_ExtraUnitCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Number, TribeType, UnitType FROM BarbarianTribe_ExtraUnits ORDER BY rowid";
}

} // namespace GameCore::Definition
