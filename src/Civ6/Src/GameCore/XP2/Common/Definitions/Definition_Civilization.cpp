#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/CivilizationCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21efa90
GameCore::Definition::Civilization * CivilizationCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2229950
    auto* row = new Civilization();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAdjective(query->GetText(1));
    row->SetCivilizationType(query->GetText(2));
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetDescription(nullptr);
    } else {
        row->SetDescription(query->GetText(3));
    }
    if (query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetEthnicity(nullptr);
    } else {
        row->SetEthnicity(query->GetText(4));
    }
    row->SetName(query->GetText(5));
    row->SetRandomCityNameDepth(query->GetInt(6));
    row->SetStartingCivilizationLevelType(query->GetText(7));
    return row;
}

} // namespace GameCore::Definition
