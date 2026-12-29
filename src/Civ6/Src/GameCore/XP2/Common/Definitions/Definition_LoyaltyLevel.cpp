#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_LoyaltyLevel.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/LoyaltyLevel.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2201950
void LoyaltyLevel::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Clear();
}

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/LoyaltyLevelCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2201a10
GameCore::Definition::LoyaltyLevel * LoyaltyLevelCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223e130
    auto* row = new LoyaltyLevel();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetDescription(nullptr);
    } else {
        row->SetDescription(query->GetText(1));
    }
    row->SetGrowthChange(query->GetFloat(2));
    row->SetIdentityChange(query->GetFloat(3));
    row->SetLoyaltyLevelType(query->GetText(4));
    row->SetLoyaltyMax(query->GetInt(5));
    row->SetLoyaltyMin(query->GetInt(6));
    row->SetName(query->GetText(7));
    row->SetYieldChange(query->GetFloat(8));
    return row;
}

} // namespace GameCore::Definition
