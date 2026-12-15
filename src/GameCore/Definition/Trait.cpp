#include "GameCore/Definition/Trait.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221a140
void Trait::SetDescription(const char* description) {
    if (description) m_Description = description;
    else m_Description.reset();
}

// Linux XP2 RVA 0x221a1a0
void Trait::SetName(const char* name) {
    if (name) m_Name = name;
    else m_Name.reset();
}

// Linux XP2 RVA 0x221a200
void Trait::SetTraitType(const char* traitType) {
    m_TraitType = traitType ? traitType : "";
    m_TraitTypeHash = traitType ? GameCore::Utilities::MakeHash(traitType) : 0;
}

// Linux XP2 RVA 0x2272960
Trait::Trait() = default;

// Linux XP2 RVA 0x2280ee0
// Linux XP2 RVA 0x2280f20
Trait::~Trait() = default;

// Linux XP2 RVA 0x231ea60
void Trait::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231ea90
const char* Trait::GetTypeName() const {
    return m_TraitType.c_str();
}

// Linux XP2 RVA 0x263d5c0
const char* Trait::GetTraitType() const {
    return m_TraitType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2282a00
    [[nodiscard]] std::int32_t Trait::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x22729f0
    void Trait::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x230c7f0
    void Trait::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2272a00
    void Trait::SetIsInternalOnly(bool internalOnly) { m_InternalOnly = internalOnly; }

    // Linux XP2 RVA 0x2915680
    [[nodiscard]] const TraitModifierReferenceCollection& Trait::GetModifierCollection() const { return m_ModifierCollection; }

    // Linux XP2 RVA 0x23235e0
    void Trait::SetModifierCollection(TraitModifierReferenceCollection&& modifierCollection) { m_ModifierCollection = std::move(modifierCollection); }

    // Linux XP2 RVA 0x29d3d00
    [[nodiscard]] const char* Trait::GetName() const { return m_Name ? m_Name->c_str() : nullptr; }

    // Linux XP2 RVA 0x263d670
    [[nodiscard]] std::uint32_t Trait::GetTraitTypeHash() const { return m_TraitTypeHash; }

    // Linux XP2 RVA 0x230cd20
    [[nodiscard]] std::uint32_t Trait::GetTypeHash() const { return m_TraitTypeHash; }

}
