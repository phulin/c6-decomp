#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Damage.h"
#include "au/GameCore/Definition/RandomEvent_DamageCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2208d20
RandomEvent_Damage * RandomEvent_DamageCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2245b00
    auto* row = new RandomEvent_Damage();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetCoastalLowlandPercentage(nullptr);
    } else {
        row->SetCoastalLowlandPercentage(query->GetInt(1));
    }
    row->SetDamageType(query->GetText(2));
    row->SetExtraRangePercentage(query->GetInt(3));
    row->SetFalloutDuration(query->GetInt(4));
    row->SetMaxHP(query->GetInt(5));
    if (query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetMaxTurn(nullptr);
    } else {
        row->SetMaxTurn(query->GetInt(6));
    }
    row->SetMinHP(query->GetInt(7));
    if (query->ColumnType(8) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetMinTurn(nullptr);
    } else {
        row->SetMinTurn(query->GetInt(8));
    }
    row->SetPercentage(query->GetInt(9));
    row->SetRandomEventType(query->GetText(10));
    return row;
}

} // namespace GameCore::Definition
