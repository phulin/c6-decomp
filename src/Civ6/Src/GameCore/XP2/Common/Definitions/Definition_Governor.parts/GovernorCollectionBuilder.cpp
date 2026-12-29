#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "au/GameCore/Definition/GovernorCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fb540
Governor * GovernorCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2236850
    auto* row = new Governor();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsAssignCityState(query->GetBool(1));
    row->SetDescription(query->GetText(2));
    row->SetGovernorType(query->GetText(3));
    row->SetIdentityPressure(query->GetInt(4));
    row->SetImage(query->GetText(5));
    row->SetName(query->GetText(6));
    row->SetShortTitle(query->GetText(7));
    row->SetTitle(query->GetText(8));
    if (query->ColumnType(9) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetTraitType(nullptr);
    } else {
        row->SetTraitType(query->GetText(9));
    }
    row->SetTransitionStrength(query->GetInt(10));
    return row;
}

} // namespace GameCore::Definition
