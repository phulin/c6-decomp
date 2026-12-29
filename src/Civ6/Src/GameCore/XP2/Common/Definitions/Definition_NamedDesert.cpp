#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedDesert.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/NamedDesertCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22037a0
GameCore::Definition::NamedDesert * NamedDesertCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223f9d0
    auto* row = new NamedDesert();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetName(query->GetText(1));
    row->SetNamedDesertType(query->GetText(2));
    return row;
}

} // namespace GameCore::Definition
