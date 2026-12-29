#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedSea.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/NamedSeaCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2204330
GameCore::Definition::NamedSea * NamedSeaCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2240970
    auto* row = new NamedSea();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetName(query->GetText(1));
    row->SetNamedSeaType(query->GetText(2));
    return row;
}

} // namespace GameCore::Definition
