#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyReward.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f6c40
void EmergencyReward::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Clear();
}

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

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyReward.parts/EmergencyReward.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f6ca0
void EmergencyReward::SetEmergencyType(const char * emergencyType) {
    if (emergencyType) {
        m_EmergencyType = emergencyType;
        m_EmergencyTypeHash = GameCore::Utilities::MakeHash(emergencyType);
    } else {
        m_EmergencyType.Empty();
        m_EmergencyTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21f6ce0
void EmergencyReward::SetModifierID(const char * modifierID) {
    if (modifierID) {
        m_ModifierID = modifierID;
        m_ModifierIDHash = GameCore::Utilities::MakeHash(modifierID);
    } else {
        m_ModifierID.Empty();
        m_ModifierIDHash = 0;
    }
}

// Linux XP2 RVA 0x21f6e80
const char * EmergencyRewardCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from EmergencyRewards";
}

// Linux XP2 RVA 0x21f6e90
const char * EmergencyRewardCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BottomTier, Description, EmergencyType, FirstPlace, ModifierID, OnSuccess, TopTier "
           "FROM EmergencyRewards ORDER BY rowid";
}

} // namespace GameCore::Definition
