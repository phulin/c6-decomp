#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_XP2.h"
#include "au/GameCore/Definition/Project_XP2CollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2207160
Project_XP2 * Project_XP2CollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2243880
    auto* row = new Project_XP2();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetCreateBuilding(nullptr);
    } else {
        row->SetCreateBuilding(query->GetText(1));
    }
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetIsFullyPoweredWhileActive(Optional<bool>(nullptr));
    } else {
        row->SetIsFullyPoweredWhileActive(Optional<bool>(query->GetBool(2)));
    }
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetMaxSimultaneousInstances(Optional<int>(nullptr));
    } else {
        row->SetMaxSimultaneousInstances(Optional<int>(query->GetInt(3)));
    }
    row->SetProjectType(query->GetText(4));
    row->SetReligiousPressureModifier(query->GetInt(5));
    if (query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetRequiredBuilding(nullptr);
    } else {
        row->SetRequiredBuilding(query->GetText(6));
    }
    row->SetRequiredPowerWhileActive(query->GetInt(7));
    row->SetIsUnlocksFromEffect(query->GetBool(8));
    return row;
}

} // namespace GameCore::Definition
