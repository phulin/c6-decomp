#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/GreatWorkObjectTypeCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fdb00
GameCore::Definition::GreatWorkObjectType * GreatWorkObjectTypeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2238f90
    auto* row = new GreatWorkObjectType();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetGreatWorkObjectType(query->GetText(1));
    row->SetIconString(query->GetText(2));
    row->SetName(query->GetText(3));
    row->SetPseudoYieldType(query->GetText(4));
    row->SetValue(query->GetInt(5));
    return row;
}

} // namespace GameCore::Definition
