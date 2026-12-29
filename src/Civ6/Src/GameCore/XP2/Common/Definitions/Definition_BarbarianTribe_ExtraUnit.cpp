#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_ExtraUnit.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_ExtraUnit.parts/BarbarianTribe_ExtraUnit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_ExtraUnit.parts/BarbarianTribe_ExtraUnitCollectionBuilder.auto.inl"

namespace GameCore::Definition {

GameCore::Definition::BarbarianTribe_ExtraUnit * BarbarianTribe_ExtraUnitCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2222910
    auto* row = new BarbarianTribe_ExtraUnit();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetNumber(query->GetInt(1));
    row->SetTribeType(query->GetText(2));
    row->SetUnitType(query->GetText(3));
    return row;
}

} // namespace GameCore::Definition
