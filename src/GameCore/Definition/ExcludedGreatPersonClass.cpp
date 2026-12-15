#include "GameCore/Definition/ExcludedGreatPersonClass.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f8510
void ExcludedGreatPersonClass::SetGreatPersonClassType(const char* greatPersonClassType) {
    m_GreatPersonClassType = greatPersonClassType ? greatPersonClassType : "";
}

// Linux XP2 RVA 0x21f8530
void ExcludedGreatPersonClass::SetTraitType(const char* traitType) {
    m_TraitType = traitType ? traitType : "";
}

// Linux XP2 RVA 0x2233290
ExcludedGreatPersonClass::ExcludedGreatPersonClass() = default;

// Linux XP2 RVA 0x227bba0
// Linux XP2 RVA 0x227bbd0
ExcludedGreatPersonClass::~ExcludedGreatPersonClass() = default;

// Linux XP2 RVA 0x231beb0
void ExcludedGreatPersonClass::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x22928d0
    [[nodiscard]] std::int32_t ExcludedGreatPersonClass::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x22332f0
    void ExcludedGreatPersonClass::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22ca2e0
    void ExcludedGreatPersonClass::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x22928f0
    void ExcludedGreatPersonClass::SetTraitReference(const Trait* traitReference) { m_TraitReference = traitReference; }

    // Linux XP2 RVA 0x29d3cf0
    [[nodiscard]] const Trait* ExcludedGreatPersonClass::GetTraitReference() const { return m_TraitReference; }

}
