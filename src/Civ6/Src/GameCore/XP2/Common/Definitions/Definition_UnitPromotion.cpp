#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/UnitPromotionCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221daa0
GameCore::Definition::UnitPromotion * UnitPromotionCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22761c0
    auto* row = new UnitPromotion();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetColumn(query->GetInt(1));
    row->SetDescription(query->GetText(2));
    row->SetLevel(query->GetInt(3));
    row->SetName(query->GetText(4));
    if (query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPromotionClass(nullptr);
    } else {
        row->SetPromotionClass(query->GetText(5));
    }
    if (query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetSpecialization(nullptr);
    } else {
        row->SetSpecialization(query->GetText(6));
    }
    row->SetUnitPromotionType(query->GetText(7));
    return row;
}

} // namespace GameCore::Definition
