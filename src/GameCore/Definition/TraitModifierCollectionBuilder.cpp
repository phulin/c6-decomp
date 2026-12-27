#include "GameCore/Definition/TraitModifierCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/TraitModifier.hpp"
#include "au/GameCore/Definition/TraitModifierCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221a3e0
GameCore::Definition::TraitModifier * TraitModifierCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2272b40
    auto* row = new TraitModifier();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetModifierId(query->GetText(1));
    row->SetTraitType(query->GetText(2));
    return row;
}





} // namespace GameCore::Definition
