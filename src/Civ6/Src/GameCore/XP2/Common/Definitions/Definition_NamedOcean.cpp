#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedOcean.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/NamedOceanCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2203e90
GameCore::Definition::NamedOcean * NamedOceanCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2240330
    auto* row = new NamedOcean();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetName(query->GetText(1));
    row->SetNamedOceanType(query->GetText(2));
    return row;
}

} // namespace GameCore::Definition
