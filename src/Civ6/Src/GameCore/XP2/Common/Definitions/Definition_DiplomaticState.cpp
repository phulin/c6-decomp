#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticState.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/DiplomaticStateCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f3480
GameCore::Definition::DiplomaticState * DiplomaticStateCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222c9e0
    auto* row = new DiplomaticState();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDiplomaticYieldBonus(query->GetInt(1));
    row->SetName(query->GetText(2));
    row->SetRelationshipLevel(query->GetInt(3));
    row->SetStateType(query->GetText(4));
    return row;
}

} // namespace GameCore::Definition
