#include "GameCore/Optional.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/HeroClassProgressionCollectionBuilder.hpp"
#include "GameCore/Definition/HeroClassProgression.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fee60
const char * HeroClassProgressionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from HeroClassProgressions";
}

// Linux XP2 RVA 0x21fee70
const char * HeroClassProgressionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AbilityCharges, CombatStrength, EraType, HeroClassType, RangedCombatStrength FROM "
           "HeroClassProgressions ORDER BY rowid";
}

// Linux XP2 RVA 0x21fec90
HeroClassProgression * HeroClassProgressionCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2239c50
    auto* row = new HeroClassProgression();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAbilityCharges(query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL ? Optional<int>(nullptr) : Optional<int>(query->GetInt(1)));
    row->SetCombatStrength(query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL ? Optional<int>(nullptr) : Optional<int>(query->GetInt(2)));
    row->SetEraType(query->GetText(3));
    row->SetHeroClassType(query->GetText(4));
    row->SetRangedCombatStrength(query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL ? Optional<int>(nullptr) : Optional<int>(query->GetInt(5)));
    return row;
}

} // namespace GameCore::Definition
