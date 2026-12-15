#include "GameCore/Definition/ExcludedAdjacency.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f82f0
void ExcludedAdjacency::SetTraitType(const char* traitType) {
    m_TraitType = traitType ? traitType : "";
}

// Linux XP2 RVA 0x21f8310
void ExcludedAdjacency::SetYieldChangeId(const char* yieldChangeId) {
    m_YieldChangeId = yieldChangeId ? yieldChangeId : "";
}

// Linux XP2 RVA 0x2232fb0
ExcludedAdjacency::ExcludedAdjacency() = default;

// Linux XP2 RVA 0x227bb00
// Linux XP2 RVA 0x227bb30
ExcludedAdjacency::~ExcludedAdjacency() = default;

// Linux XP2 RVA 0x231be90
void ExcludedAdjacency::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2292820
    [[nodiscard]] std::int32_t ExcludedAdjacency::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2233010
    void ExcludedAdjacency::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22c9ce0
    void ExcludedAdjacency::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2292840
    void ExcludedAdjacency::SetTraitReference(const Trait* traitReference) { m_TraitReference = traitReference; }

    // Linux XP2 RVA 0x2a414b0
    [[nodiscard]] const Trait* ExcludedAdjacency::GetTraitReference() const { return m_TraitReference; }

    // Linux XP2 RVA 0x2a41490
    [[nodiscard]] const char* ExcludedAdjacency::GetYieldChangeId() const { return m_YieldChangeId.c_str(); }

}
