#include "String/BasicT.inl"
#include "GameCore/Definition/TraitModifier.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2272ba0
void GameCore::Definition::TraitModifier::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x230d000
void GameCore::Definition::TraitModifier::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x23233a0
int32 GameCore::Definition::TraitModifier::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x29156b0
uint32 GameCore::Definition::TraitModifier::GetModifierIdHash() const {
    return m_ModifierIdHash;
}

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

// Linux XP2 RVA 0x231eac0
void TraitModifier::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2272b40
TraitModifier::TraitModifier() = default;

// Linux XP2 RVA 0x2280f70
// Linux XP2 RVA 0x2280fa0
TraitModifier::~TraitModifier() = default;

} // namespace GameCore::Definition
