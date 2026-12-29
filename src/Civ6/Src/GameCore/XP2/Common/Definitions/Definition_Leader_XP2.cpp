#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader_XP2.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22017f0
void Leader_XP2::SetMinorCivBonusType(const char * minorCivBonusType) {
    if (minorCivBonusType) m_MinorCivBonusType = minorCivBonusType;
    else m_MinorCivBonusType.Clear();
}

// Linux XP2 RVA 0x231cd20
const char * Leader_XP2::GetTypeName() const {
    return m_LeaderType.c_str();
}

// Linux XP2 RVA 0x2201850
GameCore::Definition::Leader_XP2 * Leader_XP2CollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223e0b0
    auto* row = new Leader_XP2();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetLeaderType(query->GetText(1));
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetMinorCivBonusType(nullptr);
    } else {
        row->SetMinorCivBonusType(query->GetText(2));
    }
    row->SetIsOceanStart(query->GetBool(3));
    return row;
}

// Linux XP2 RVA 0x22017b0
void Leader_XP2::SetLeaderType(const char * leaderType) {
    if (leaderType) {
        m_LeaderType = leaderType;
        m_LeaderTypeHash = GameCore::Utilities::MakeHash(leaderType);
    } else {
        m_LeaderType.Empty();
        m_LeaderTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2201930
const char * Leader_XP2CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Leaders_XP2";
}

// Linux XP2 RVA 0x2201940
const char * Leader_XP2CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, LeaderType, MinorCivBonusType, OceanStart FROM Leaders_XP2 ORDER BY rowid";
}

} // namespace GameCore::Definition
