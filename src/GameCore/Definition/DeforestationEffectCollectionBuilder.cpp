#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/DeforestationEffectCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/DeforestationEffect.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f1fc0
GameCore::Definition::DeforestationEffect * DeforestationEffectCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222b6a0
    auto* row = new DeforestationEffect();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCO2PercentModifier(query->GetInt(1));
    row->SetDeforestationEffectType(query->GetText(2));
    row->SetMaxAverageDeforestation(query->GetFloat(3));
    if (query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetName(nullptr);
    } else {
        row->SetName(query->GetText(4));
    }
    return row;
}

// Linux XP2 RVA 0x21f20c0
const char * DeforestationEffectCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from DeforestationEffects";
}

// Linux XP2 RVA 0x21f20d0
const char * DeforestationEffectCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CO2PercentModifier, DeforestationEffectType, MaxAverageDeforestation, Name FROM "
           "DeforestationEffects ORDER BY rowid";
}

} // namespace GameCore::Definition
