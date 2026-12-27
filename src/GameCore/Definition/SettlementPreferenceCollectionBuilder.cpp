#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/SettlementPreferenceCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/SettlementPreference.hpp"
#include "au/GameCore/Definition/SettlementPreferenceCollectionBuilder.cpp.h"

namespace GameCore::Definition {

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
