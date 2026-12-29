#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyGoalText.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f67a0
void EmergencyGoalText::SetGoalDescription(const char * goalDescription) {
    if (goalDescription) m_GoalDescription = goalDescription;
    else m_GoalDescription.Clear();
}

// Linux XP2 RVA 0x21f6840
void EmergencyGoalText::SetListGoal(const char * listGoal) {
    if (listGoal) m_ListGoal = listGoal;
    else m_ListGoal.Clear();
}

// Linux XP2 RVA 0x21f68a0
void EmergencyGoalText::SetShortGoalDescription(const char * shortGoalDescription) {
    if (shortGoalDescription) m_ShortGoalDescription = shortGoalDescription;
    else m_ShortGoalDescription.Clear();
}

// Linux XP2 RVA 0x21f6900
void EmergencyGoalText::SetShortTargetGoalDescription(const char * shortTargetGoalDescription) {
    if (shortTargetGoalDescription) m_ShortTargetGoalDescription = shortTargetGoalDescription;
    else m_ShortTargetGoalDescription.Clear();
}

// Linux XP2 RVA 0x21f6960
void EmergencyGoalText::SetTargetListGoal(const char * targetListGoal) {
    if (targetListGoal) m_TargetListGoal = targetListGoal;
    else m_TargetListGoal.Clear();
}

// Linux XP2 RVA 0x21f69c0
void EmergencyGoalText::SetTentativeGoalDescription(const char * tentativeGoalDescription) {
    if (tentativeGoalDescription) m_TentativeGoalDescription = tentativeGoalDescription;
    else m_TentativeGoalDescription.Clear();
}

// Linux XP2 RVA 0x231bc80
const char * EmergencyGoalText::GetTypeName() const {
    return m_GoalType.c_str();
}

// Linux XP2 RVA 0x21f6a20
GameCore::Definition::EmergencyGoalText * EmergencyGoalTextCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2231b10
    auto* row = new EmergencyGoalText();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetGoalDescription(nullptr);
    } else {
        row->SetGoalDescription(query->GetText(1));
    }
    row->SetGoalType(query->GetText(2));
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetListGoal(nullptr);
    } else {
        row->SetListGoal(query->GetText(3));
    }
    if (query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetShortGoalDescription(nullptr);
    } else {
        row->SetShortGoalDescription(query->GetText(4));
    }
    if (query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetShortTargetGoalDescription(nullptr);
    } else {
        row->SetShortTargetGoalDescription(query->GetText(5));
    }
    if (query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetTargetListGoal(nullptr);
    } else {
        row->SetTargetListGoal(query->GetText(6));
    }
    if (query->ColumnType(7) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetTentativeGoalDescription(nullptr);
    } else {
        row->SetTentativeGoalDescription(query->GetText(7));
    }
    return row;
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyGoalText.parts/EmergencyGoalText.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f6800
void EmergencyGoalText::SetGoalType(const char * goalType) {
    if (goalType) {
        m_GoalType = goalType;
        m_GoalTypeHash = GameCore::Utilities::MakeHash(goalType);
    } else {
        m_GoalType.Empty();
        m_GoalTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21f6c20
const char * EmergencyGoalTextCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from EmergencyGoalTexts";
}

// Linux XP2 RVA 0x21f6c30
const char * EmergencyGoalTextCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, GoalDescription, GoalType, ListGoal, ShortGoalDescription, ShortTargetGoalDescription,"
           " TargetListGoal, TentativeGoalDescription FROM EmergencyGoalTexts ORDER BY rowid";
}

} // namespace GameCore::Definition
