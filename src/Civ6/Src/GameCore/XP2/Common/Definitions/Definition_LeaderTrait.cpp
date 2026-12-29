#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_LeaderTrait.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22016f0
GameCore::Definition::LeaderTrait * LeaderTraitCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223e040
    auto* row = new LeaderTrait();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetLeaderType(query->GetText(1));
    row->SetTraitType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x22016b0
void LeaderTrait::SetLeaderType(const char * leaderType) {
    if (leaderType) {
        m_LeaderType = leaderType;
    } else {
        m_LeaderType.Empty();
    }
}

// Linux XP2 RVA 0x22016d0
void LeaderTrait::SetTraitType(const char * traitType) {
    if (traitType) {
        m_TraitType = traitType;
    } else {
        m_TraitType.Empty();
    }
}

// Linux XP2 RVA 0x2201790
const char * LeaderTraitCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from LeaderTraits";
}

// Linux XP2 RVA 0x22017a0
const char * LeaderTraitCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, LeaderType, TraitType FROM LeaderTraits ORDER BY rowid";
}

} // namespace GameCore::Definition
