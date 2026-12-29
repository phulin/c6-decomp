#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentSlot.parts/GovernmentSlot.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentSlot.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x29c6000
const char * GovernmentSlot::GetName() const {
    return m_Name.c_str();
}

// Linux XP2 RVA 0x21faf90
GameCore::Definition::GovernmentSlot * GovernmentSlotCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2236350
    auto* row = new GovernmentSlot();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsAllowsAnyPolicy(query->GetBool(1));
    row->SetGovernmentSlotType(query->GetText(2));
    row->SetName(query->GetText(3));
    return row;
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentSlot.parts/GovernmentSlot.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21faf30
void GovernmentSlot::SetGovernmentSlotType(const char * governmentSlotType) {
    if (governmentSlotType) {
        m_GovernmentSlotType = governmentSlotType;
        m_GovernmentSlotTypeHash = GameCore::Utilities::MakeHash(governmentSlotType);
    } else {
        m_GovernmentSlotType.Empty();
        m_GovernmentSlotTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21faf70
void GovernmentSlot::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}

// Linux XP2 RVA 0x21fb050
const char * GovernmentSlotCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GovernmentSlots";
}

// Linux XP2 RVA 0x21fb060
const char * GovernmentSlotCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AllowsAnyPolicy, GovernmentSlotType, Name FROM GovernmentSlots ORDER BY rowid";
}

} // namespace GameCore::Definition
