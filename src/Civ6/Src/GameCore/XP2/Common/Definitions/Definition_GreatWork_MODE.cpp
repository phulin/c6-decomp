#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork_MODE.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/GreatWork_MODECollectionBuilder.cpp.h"

namespace GameCore::Definition {

GameCore::Definition::GreatWork_MODE * GreatWork_MODECollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2239360
    auto* row = new GreatWork_MODE();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetGreatWorkType(query->GetText(1));
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetRequiredGovernor(nullptr);
    } else {
        row->SetRequiredGovernor(query->GetText(2));
    }
    return row;
}

} // namespace GameCore::Definition
