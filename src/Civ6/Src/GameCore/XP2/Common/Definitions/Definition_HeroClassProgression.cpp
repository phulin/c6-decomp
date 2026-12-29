#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClassProgression.h"
#include "au/GameCore/Definition/HeroClassProgressionCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fec90
HeroClassProgression * HeroClassProgressionCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2239c50
    auto* row = new HeroClassProgression();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetAbilityCharges(nullptr);
    } else {
        row->SetAbilityCharges(query->GetInt(1));
    }
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetCombatStrength(nullptr);
    } else {
        row->SetCombatStrength(query->GetInt(2));
    }
    row->SetEraType(query->GetText(3));
    row->SetHeroClassType(query->GetText(4));
    if (query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetRangedCombatStrength(nullptr);
    } else {
        row->SetRangedCombatStrength(query->GetInt(5));
    }
    return row;
}

} // namespace GameCore::Definition
