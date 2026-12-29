#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/LeaderCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2201490
GameCore::Definition::Leader * LeaderCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223d960
    auto* row = new Leader();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetInheritFrom(nullptr);
    } else {
        row->SetInheritFrom(query->GetText(1));
    }
    row->SetIsIsBarbarianLeader(query->GetBool(2));
    row->SetLeaderType(query->GetText(3));
    row->SetName(query->GetText(4));
    if (query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetOperationList(nullptr);
    } else {
        row->SetOperationList(query->GetText(5));
    }
    row->SetSameSexPercentage(query->GetInt(6));
    row->SetSceneLayers(query->GetInt(7));
    row->SetSex(query->GetText(8));
    return row;
}

} // namespace GameCore::Definition
