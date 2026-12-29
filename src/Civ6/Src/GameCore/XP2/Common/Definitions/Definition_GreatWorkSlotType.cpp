#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkSlotType.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"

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

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkSlotType.parts/GreatWorkSlotType.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fdc40
void GreatWorkSlotType::SetGreatWorkSlotType(const char * greatWorkSlotType) {
    if (greatWorkSlotType) {
        m_GreatWorkSlotType = greatWorkSlotType;
        m_GreatWorkSlotTypeHash = GameCore::Utilities::MakeHash(greatWorkSlotType);
    } else {
        m_GreatWorkSlotType.Empty();
        m_GreatWorkSlotTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21fdd00
const char * GreatWorkSlotTypeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GreatWorkSlotTypes";
}

// Linux XP2 RVA 0x21fdd10
const char * GreatWorkSlotTypeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, GreatWorkSlotType FROM GreatWorkSlotTypes ORDER BY rowid";
}

} // namespace GameCore::Definition
