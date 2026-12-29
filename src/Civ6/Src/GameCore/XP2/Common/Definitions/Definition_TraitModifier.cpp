#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TraitModifier.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/TraitModifier.cpp.h"
#include "au/GameCore/Definition/TraitModifierCollectionBuilder.cpp.h"

// Linux XP2 RVA 0x29156b0
uint32 GameCore::Definition::TraitModifier::GetModifierIdHash() const {
    return m_ModifierIdHash;
}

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
