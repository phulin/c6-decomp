#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Quest.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Quest.cpp.h"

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

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/QuestCollectionBuilder.cpp.h"

namespace GameCore::Definition {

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

} // namespace GameCore::Definition
