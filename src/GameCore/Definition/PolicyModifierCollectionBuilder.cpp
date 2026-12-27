#include "GameCore/Definition/PolicyModifierCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/PolicyModifier.hpp"
#include "au/GameCore/Definition/PolicyModifierCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2205770
GameCore::Definition::PolicyModifier * PolicyModifierCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2241bb0
    auto* row = new PolicyModifier();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetModifierId(query->GetText(1));
    row->SetPolicyType(query->GetText(2));
    return row;
}





} // namespace GameCore::Definition
