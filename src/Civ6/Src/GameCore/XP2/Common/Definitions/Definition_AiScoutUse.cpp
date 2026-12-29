#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.parts/AiScoutUse.auto.inl"

// Linux XP2 RVA 0x210f9c0
int32 GameCore::Definition::AiScoutUse::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e8d30
GameCore::Definition::AiScoutUse * AiScoutUseCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2221810
    auto* row = new AiScoutUse();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetScoutUseType(query->GetText(1));
    return row;
}

// Linux XP2 RVA 0x21e8cf0
void AiScoutUse::SetScoutUseType(const char * scoutUseType) {
    if (scoutUseType) {
        m_ScoutUseType = scoutUseType;
        m_ScoutUseTypeHash = GameCore::Utilities::MakeHash(scoutUseType);
    } else {
        m_ScoutUseType.Empty();
        m_ScoutUseTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21e8db0
const char * AiScoutUseCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from AiScoutUses";
}

// Linux XP2 RVA 0x21e8dc0
const char * AiScoutUseCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ScoutUseType FROM AiScoutUses ORDER BY rowid";
}

} // namespace GameCore::Definition
