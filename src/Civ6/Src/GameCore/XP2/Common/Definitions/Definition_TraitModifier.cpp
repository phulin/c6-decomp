#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TraitModifier.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"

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

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TraitModifier.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221a380
void TraitModifier::SetModifierId(const char * modifierId) {
    if (modifierId) {
        m_ModifierId = modifierId;
        m_ModifierIdHash = GameCore::Utilities::MakeHash(modifierId);
    } else {
        m_ModifierId.Empty();
        m_ModifierIdHash = 0;
    }
}

// Linux XP2 RVA 0x221a3c0
void TraitModifier::SetTraitType(const char * traitType) {
    if (traitType) {
        m_TraitType = traitType;
    } else {
        m_TraitType.Empty();
    }
}

// Linux XP2 RVA 0x221a480
const char * TraitModifierCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from TraitModifiers";
}

// Linux XP2 RVA 0x221a490
const char * TraitModifierCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ModifierId, TraitType FROM TraitModifiers ORDER BY rowid";
}

} // namespace GameCore::Definition
