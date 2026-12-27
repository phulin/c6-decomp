#include "GameCore/Definition/District_XP2CollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/District_XP2.hpp"
#include "au/GameCore/Definition/District_XP2CollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f5c20
GameCore::Definition::District_XP2 * District_XP2CollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2230e30
    auto* row = new District_XP2();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAttackRange(query->GetInt(1));
    row->SetIsCanal(query->GetBool(2));
    row->SetDistrictType(query->GetText(3));
    row->SetIsOnePerRiver(query->GetBool(4));
    row->SetIsPreventsDrought(query->GetBool(5));
    row->SetIsPreventsFloods(query->GetBool(6));
    return row;
}





} // namespace GameCore::Definition
