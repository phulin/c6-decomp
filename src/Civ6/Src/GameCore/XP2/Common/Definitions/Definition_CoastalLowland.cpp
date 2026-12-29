#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CoastalLowland.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CoastalLowland.parts/CoastalLowland.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CoastalLowland.parts/CoastalLowlandCollectionBuilder.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f0370
GameCore::Definition::CoastalLowland * CoastalLowlandCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222a860
    auto* row = new CoastalLowland();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCoastalLowlandType(query->GetText(1));
    row->SetDescription(query->GetText(2));
    row->SetFloodedEvent(query->GetText(3));
    row->SetName(query->GetText(4));
    row->SetSubmergedEvent(query->GetText(5));
    return row;
}

} // namespace GameCore::Definition
