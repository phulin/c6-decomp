#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Victory.parts/Victory.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Victory.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221ec30
void Victory::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Clear();
}

// Linux XP2 RVA 0x221ec90
void Victory::SetIcon(const char * icon) {
    if (icon) m_Icon = icon;
    else m_Icon.Clear();
}

// Linux XP2 RVA 0x221ed70
Victory * VictoryCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2277620
    auto* row = new Victory();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetBlurb(query->GetText(1));
    row->SetCriticalPercentage(query->GetInt(2));
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetDescription(nullptr);
    } else {
        row->SetDescription(query->GetText(3));
    }
    row->SetIsEnabledByDefault(query->GetBool(4));
    if (query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetIcon(nullptr);
    } else {
        row->SetIcon(query->GetText(5));
    }
    row->SetName(query->GetText(6));
    if (query->ColumnType(7) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetIsOneMoreTurn(Optional<bool>(nullptr));
    } else {
        row->SetIsOneMoreTurn(Optional<bool>(query->GetBool(7)));
    }
    row->SetRequirementSetId(query->GetText(8));
    row->SetIsRequiresMultipleTeams(query->GetBool(9));
    row->SetVictoryType(query->GetText(10));
    return row;
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Victory.parts/Victory.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221ec10
void Victory::SetBlurb(const char * blurb) {
    if (blurb) m_Blurb = blurb;
    else m_Blurb.Empty();
}

// Linux XP2 RVA 0x221ecf0
void Victory::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}

// Linux XP2 RVA 0x221ed10
void Victory::SetRequirementSetId(const char * requirementSetId) {
    if (requirementSetId) m_RequirementSetId = requirementSetId;
    else m_RequirementSetId.Empty();
}

// Linux XP2 RVA 0x221ed30
void Victory::SetVictoryType(const char * victoryType) {
    if (victoryType) {
        m_VictoryType = victoryType;
        m_VictoryTypeHash = GameCore::Utilities::MakeHash(victoryType);
    } else {
        m_VictoryType.Empty();
        m_VictoryTypeHash = 0;
    }
}

// Linux XP2 RVA 0x221ef90
const char * VictoryCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Victories";
}

// Linux XP2 RVA 0x221efa0
const char * VictoryCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Blurb, CriticalPercentage, Description, EnabledByDefault, Icon, Name, OneMoreTurn, "
           "RequirementSetId, RequiresMultipleTeams, VictoryType FROM Victories ORDER BY rowid";
}

} // namespace GameCore::Definition
