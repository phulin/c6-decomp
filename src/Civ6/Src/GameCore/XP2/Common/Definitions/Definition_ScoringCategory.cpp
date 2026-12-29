#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringCategory.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/ScoringCategoryCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22171c0
GameCore::Definition::ScoringCategory * ScoringCategoryCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226dca0
    auto* row = new ScoringCategory();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCategoryType(query->GetText(1));
    row->SetMultiplier(query->GetFloat(2));
    row->SetName(query->GetText(3));
    return row;
}

} // namespace GameCore::Definition
