#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationLeader.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21efe30
GameCore::Definition::CivilizationLeader * CivilizationLeaderCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222a4b0
    auto* row = new CivilizationLeader();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCapitalName(query->GetText(1));
    row->SetCivilizationType(query->GetText(2));
    row->SetLeaderType(query->GetText(3));
    return row;
}

// Linux XP2 RVA 0x21efdd0
void CivilizationLeader::SetCapitalName(const char * capitalName) {
    if (capitalName) {
        m_CapitalName = capitalName;
    } else {
        m_CapitalName.Empty();
    }
}

// Linux XP2 RVA 0x21efdf0
void CivilizationLeader::SetCivilizationType(const char * civilizationType) {
    if (civilizationType) {
        m_CivilizationType = civilizationType;
    } else {
        m_CivilizationType.Empty();
    }
}

// Linux XP2 RVA 0x21efe10
void CivilizationLeader::SetLeaderType(const char * leaderType) {
    if (leaderType) {
        m_LeaderType = leaderType;
    } else {
        m_LeaderType.Empty();
    }
}

// Linux XP2 RVA 0x21efef0
const char * CivilizationLeaderCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from CivilizationLeaders";
}

// Linux XP2 RVA 0x21eff00
const char * CivilizationLeaderCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CapitalName, CivilizationType, LeaderType FROM CivilizationLeaders ORDER BY rowid";
}

} // namespace GameCore::Definition
