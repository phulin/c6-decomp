#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Quest.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2207a00
void Quest::SetInstanceDescription(const char * instanceDescription) {
    if (instanceDescription) m_InstanceDescription = instanceDescription;
    else m_InstanceDescription.Clear();
}

// Linux XP2 RVA 0x2207a60
void Quest::SetInstanceName(const char * instanceName) {
    if (instanceName) m_InstanceName = instanceName;
    else m_InstanceName.Clear();
}

// Linux XP2 RVA 0x2207ac0
void Quest::SetInstanceReward(const char * instanceReward) {
    if (instanceReward) m_InstanceReward = instanceReward;
    else m_InstanceReward.Clear();
}

// Linux XP2 RVA 0x2207ba0
GameCore::Definition::Quest * QuestCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2244210
    auto* row = new Quest();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDescription(query->GetText(1));
    row->SetIconString(query->GetText(2));
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetInstanceDescription(nullptr);
    } else {
        row->SetInstanceDescription(query->GetText(3));
    }
    if (query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetInstanceName(nullptr);
    } else {
        row->SetInstanceName(query->GetText(4));
    }
    if (query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetInstanceReward(nullptr);
    } else {
        row->SetInstanceReward(query->GetText(5));
    }
    row->SetName(query->GetText(6));
    row->SetQuestType(query->GetText(7));
    row->SetReward(query->GetText(8));
    return row;
}

// Linux XP2 RVA 0x22079c0
void Quest::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Empty();
}

// Linux XP2 RVA 0x22079e0
void Quest::SetIconString(const char * iconString) {
    if (iconString) m_IconString = iconString;
    else m_IconString.Empty();
}

// Linux XP2 RVA 0x2207b20
void Quest::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}

// Linux XP2 RVA 0x2207b40
void Quest::SetQuestType(const char * questType) {
    if (questType) {
        m_QuestType = questType;
        m_QuestTypeHash = GameCore::Utilities::MakeHash(questType);
    } else {
        m_QuestType.Empty();
        m_QuestTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2207b80
void Quest::SetReward(const char * reward) {
    if (reward) m_Reward = reward;
    else m_Reward.Empty();
}

// Linux XP2 RVA 0x2207d60
const char * QuestCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Quests";
}

// Linux XP2 RVA 0x2207d70
const char * QuestCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Description, IconString, InstanceDescription, InstanceName, InstanceReward, Name, "
           "QuestType, Reward FROM Quests ORDER BY rowid";
}

} // namespace GameCore::Definition
