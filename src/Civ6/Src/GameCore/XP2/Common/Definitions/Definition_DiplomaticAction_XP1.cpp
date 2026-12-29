#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction_XP1.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/DiplomaticAction_XP1CollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f2e40
GameCore::Definition::DiplomaticAction_XP1 * DiplomaticAction_XP1CollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222c2c0
    auto* row = new DiplomaticAction_XP1();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetAllianceType(nullptr);
    } else {
        row->SetAllianceType(query->GetText(1));
    }
    row->SetDiplomaticActionType(query->GetText(2));
    row->SetIsRequiresAllianceSoonToEnd(query->GetBool(3));
    row->SetIsRequiresBrokenPromise(query->GetBool(4));
    row->SetIsRequiresDifferentLateGovernment(query->GetBool(5));
    if (query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetRequiresGoldenAgeCommemorationType(nullptr);
    } else {
        row->SetRequiresGoldenAgeCommemorationType(query->GetText(6));
    }
    return row;
}

} // namespace GameCore::Definition
