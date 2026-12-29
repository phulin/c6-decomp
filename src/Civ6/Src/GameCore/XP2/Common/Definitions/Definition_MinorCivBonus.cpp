#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MinorCivBonus.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/MinorCivBonus.cpp.h"
#include "au/GameCore/Definition/MinorCivBonusCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22027a0
GameCore::Definition::MinorCivBonus * MinorCivBonusCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223ecc0
    auto* row = new MinorCivBonus();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetMinorCivBonusType(query->GetText(1));
    row->SetName(query->GetText(2));
    return row;
}

} // namespace GameCore::Definition
