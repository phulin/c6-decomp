#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology_XP2.parts/Technology_XP2.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Technology_XP2.cpp.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology_XP2.h"
#include "au/GameCore/Definition/Technology_XP2CollectionBuilder.cpp.h"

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
