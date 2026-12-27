#include "GameCore/Optional.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/HappinessCollectionBuilder.hpp"
#include "GameCore/Definition/Happiness.hpp"
#include "au/GameCore/Definition/HappinessCollectionBuilder.cpp.h"

namespace GameCore::Definition {





// Linux XP2 RVA 0x21fe410
Happiness * HappinessCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22397c0
    auto* row = new Happiness();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetGrowthModifier(query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL ? Optional<float>(nullptr) : Optional<float>(query->GetFloat(1)));
    row->SetHappinessType(query->GetText(2));
    row->SetMaximumAmenityScore(query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL ? Optional<int>(nullptr) : Optional<int>(query->GetInt(3)));
    row->SetMinimumAmenityScore(query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL ? Optional<int>(nullptr) : Optional<int>(query->GetInt(4)));
    row->SetName(query->GetText(5));
    row->SetNonFoodYieldModifier(query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL ? Optional<float>(nullptr) : Optional<float>(query->GetFloat(6)));
    row->SetRebellionPoints(query->GetInt(7));
    return row;
}

} // namespace GameCore::Definition
