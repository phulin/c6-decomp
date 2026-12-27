#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/Improvement_TourismCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Improvement_Tourism.hpp"
#include "au/GameCore/Definition/Improvement_TourismCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22003b0
GameCore::Definition::Improvement_Tourism * Improvement_TourismCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223c0c0
    auto* row = new Improvement_Tourism();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetImprovementType(query->GetText(1));
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqCivic(nullptr);
    } else {
        row->SetPrereqCivic(query->GetText(2));
    }
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqTech(nullptr);
    } else {
        row->SetPrereqTech(query->GetText(3));
    }
    row->SetScalingFactor(query->GetInt(4));
    row->SetTourismSource(query->GetText(5));
    return row;
}





} // namespace GameCore::Definition
