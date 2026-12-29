#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyReward.parts/EmergencyReward.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/EmergencyReward.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f6c40
void EmergencyReward::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Clear();
}

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyReward.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/EmergencyRewardCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f6d20
GameCore::Definition::EmergencyReward * EmergencyRewardCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2231c20
    auto* row = new EmergencyReward();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsBottomTier(query->GetBool(1));
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetDescription(nullptr);
    } else {
        row->SetDescription(query->GetText(2));
    }
    row->SetEmergencyType(query->GetText(3));
    row->SetIsFirstPlace(query->GetBool(4));
    row->SetModifierID(query->GetText(5));
    row->SetIsOnSuccess(query->GetBool(6));
    row->SetIsTopTier(query->GetBool(7));
    return row;
}

} // namespace GameCore::Definition
