#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "au/GameCore/Definition/EraCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f7bf0
Era * EraCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22320c0
    auto* row = new Era();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetChronologyIndex(query->GetInt(1));
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetDescription(nullptr);
    } else {
        row->SetDescription(query->GetText(2));
    }
    row->SetEmbarkedUnitStrength(query->GetInt(3));
    if (query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetEraCivicBackgroundTexture(nullptr);
    } else {
        row->SetEraCivicBackgroundTexture(query->GetText(4));
    }
    row->SetEraCivicBackgroundTextureOffsetX(query->GetInt(5));
    if (query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetEraTechBackgroundTexture(nullptr);
    } else {
        row->SetEraTechBackgroundTexture(query->GetText(6));
    }
    row->SetEraTechBackgroundTextureOffsetX(query->GetInt(7));
    row->SetEraType(query->GetText(8));
    row->SetGreatPersonBaseCost(query->GetInt(9));
    row->SetName(query->GetText(10));
    if (query->ColumnType(11) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetTechTreeLayoutMethod(Optional<int>(nullptr));
    } else {
        row->SetTechTreeLayoutMethod(Optional<int>(query->GetInt(11)));
    }
    if (query->ColumnType(12) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetWarmongerLevelDescription(nullptr);
    } else {
        row->SetWarmongerLevelDescription(query->GetText(12));
    }
    row->SetWarmongerPoints(query->GetInt(13));
    return row;
}

} // namespace GameCore::Definition
