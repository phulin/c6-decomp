#include "GameCore/Definition/ResolutionEffectCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/ResolutionEffect.hpp"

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
