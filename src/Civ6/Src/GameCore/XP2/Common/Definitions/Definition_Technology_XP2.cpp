#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology_XP2.parts/Technology_XP2.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology_XP2.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231e8f0
const char * Technology_XP2::GetTypeName() const {
    return m_TechnologyType.c_str();
}

// Linux XP2 RVA 0x2219b00
GameCore::Definition::Technology_XP2 * Technology_XP2CollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2271e70
    auto* row = new Technology_XP2();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsHiddenUntilPrereqComplete(query->GetBool(1));
    row->SetIsRandomPrereqs(query->GetBool(2));
    row->SetTechnologyType(query->GetText(3));
    return row;
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology_XP2.parts/Technology_XP2.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2219ac0
void Technology_XP2::SetTechnologyType(const char * value) {
    if (value) {
        m_TechnologyType = value;
        m_TechnologyTypeHash = GameCore::Utilities::MakeHash(value);
    } else {
        m_TechnologyType.Empty();
        m_TechnologyTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2219bc0
const char * Technology_XP2CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Technologies_XP2";
}

// Linux XP2 RVA 0x2219bd0
const char * Technology_XP2CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, HiddenUntilPrereqComplete, RandomPrereqs, TechnologyType FROM Technologies_XP2 ORDER "
           "BY rowid";
}

} // namespace GameCore::Definition
