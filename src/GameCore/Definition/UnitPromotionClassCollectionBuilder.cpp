#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/UnitPromotionClassCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "au/GameCore/Definition/UnitPromotionClassCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221dca0
GameCore::Definition::UnitPromotionClass * UnitPromotionClassCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22764e0
    auto* row = new UnitPromotionClass();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetName(query->GetText(1));
    row->SetPromotionClassType(query->GetText(2));
    return row;
}





} // namespace GameCore::Definition
