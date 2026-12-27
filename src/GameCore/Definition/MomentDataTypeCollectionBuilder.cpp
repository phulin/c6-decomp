#include "GameCore/Optional.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/MomentDataTypeCollectionBuilder.hpp"
#include "GameCore/Definition/MomentDataType.hpp"
#include "au/GameCore/Definition/MomentDataTypeCollectionBuilder.cpp.h"

namespace GameCore::Definition {





// Linux XP2 RVA 0x2203070
MomentDataType * MomentDataTypeCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223f320
    auto* row = new MomentDataType();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetMomentDataType(query->GetText(1));
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetName(nullptr);
    } else {
        row->SetName(query->GetInt(2));
    }
    return row;
}

} // namespace GameCore::Definition
