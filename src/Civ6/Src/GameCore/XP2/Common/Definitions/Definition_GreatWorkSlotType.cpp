#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkSlotType.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/GreatWorkSlotType.cpp.h"
#include "au/GameCore/Definition/GreatWorkSlotTypeCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fdc80
GameCore::Definition::GreatWorkSlotType * GreatWorkSlotTypeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2239280
    auto* row = new GreatWorkSlotType();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetGreatWorkSlotType(query->GetText(1));
    return row;
}

} // namespace GameCore::Definition
