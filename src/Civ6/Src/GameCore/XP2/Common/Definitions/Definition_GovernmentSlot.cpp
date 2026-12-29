#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentSlot.parts/GovernmentSlot.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/GovernmentSlot.cpp.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentSlot.h"
#include "au/GameCore/Definition/GovernmentSlotCollectionBuilder.cpp.h"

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
