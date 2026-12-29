#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/GovernorPromotionCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fb9c0
GameCore::Definition::GovernorPromotion * GovernorPromotionCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2236cd0
    auto* row = new GovernorPromotion();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsBaseAbility(query->GetBool(1));
    row->SetColumn(query->GetInt(2));
    row->SetDescription(query->GetText(3));
    row->SetGovernorPromotionType(query->GetText(4));
    row->SetLevel(query->GetInt(5));
    row->SetName(query->GetText(6));
    return row;
}

} // namespace GameCore::Definition
