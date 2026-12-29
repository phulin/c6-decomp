#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/GoodyHutCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fa140
GameCore::Definition::GoodyHut * GoodyHutCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22357a0
    auto* row = new GoodyHut();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetGoodyHutType(query->GetText(1));
    row->SetImprovementType(query->GetText(2));
    row->SetIsShowMoment(query->GetBool(3));
    row->SetWeight(query->GetInt(4));
    return row;
}

} // namespace GameCore::Definition
