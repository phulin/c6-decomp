#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include <utility>
#include "GameCore/Definition/Trait.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x22729f0
void GameCore::Definition::Trait::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2272a00
void GameCore::Definition::Trait::SetIsInternalOnly(bool internalOnly) {
    this->m_InternalOnly = internalOnly;
}

// Linux XP2 RVA 0x2282a00
int32 GameCore::Definition::Trait::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x230c7f0
void GameCore::Definition::Trait::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x230cd20
uint32 GameCore::Definition::Trait::GetTypeHash() const {
    return m_TraitTypeHash;
}

// Linux XP2 RVA 0x263d670
uint32 GameCore::Definition::Trait::GetTraitTypeHash() const {
    return m_TraitTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x221a140
void Trait::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Clear();
}

// Linux XP2 RVA 0x221a1a0
void Trait::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Clear();
}

// Linux XP2 RVA 0x221a200
void Trait::SetTraitType(const char * traitType) {
    if (traitType) {
        m_TraitType = traitType;
        m_TraitTypeHash = GameCore::Utilities::MakeHash(traitType);
    } else {
        m_TraitType.Empty();
        m_TraitTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231ea60
void Trait::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231ea90
const char * Trait::GetTypeName() const {
    return m_TraitType.c_str();
}

// Linux XP2 RVA 0x263d5c0
const char * Trait::GetTraitType() const {
    return m_TraitType.c_str();
}

// Linux XP2 RVA 0x29d3d00
const char * Trait::GetName() const { return m_Name.IsValid() ? m_Name.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x2272960
Trait::Trait() = default;

// Linux XP2 RVA 0x2280ee0
// Linux XP2 RVA 0x2280f20
Trait::~Trait() = default;

// Linux XP2 RVA 0x2915680
const TraitModifierReferenceCollection & Trait::GetModifierCollection() const {
    return m_ModifierCollection;
}

// Linux XP2 RVA 0x23235e0
void Trait::SetModifierCollection(TraitModifierReferenceCollection && modifierCollection) {
    m_ModifierCollection = std::move(modifierCollection);
}

} // namespace GameCore::Definition
