#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ResolutionEffect.parts/ResolutionEffect.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ResolutionEffect.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2215060
GameCore::Definition::ResolutionEffect * ResolutionEffectCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226b470
    auto* row = new ResolutionEffect();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetModifierId(query->GetText(1));
    row->SetResolutionEffectId(query->GetInt(2));
    row->SetResolutionType(query->GetText(3));
    row->SetWhichEffect(query->GetInt(4));
    return row;
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ResolutionEffect.parts/ResolutionEffect.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2215020
void ResolutionEffect::SetModifierId(const char * modifierId) {
    if (modifierId) {
        m_ModifierId = modifierId;
    } else {
        m_ModifierId.Empty();
    }
}

// Linux XP2 RVA 0x2215040
void ResolutionEffect::SetResolutionType(const char * resolutionType) {
    if (resolutionType) {
        m_ResolutionType = resolutionType;
    } else {
        m_ResolutionType.Empty();
    }
}

// Linux XP2 RVA 0x2215140
const char * ResolutionEffectCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from ResolutionEffects";
}

// Linux XP2 RVA 0x2215150
const char * ResolutionEffectCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ModifierId, ResolutionEffectId, ResolutionType, WhichEffect FROM ResolutionEffects "
           "ORDER BY rowid";
}

} // namespace GameCore::Definition
