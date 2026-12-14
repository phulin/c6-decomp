#include "GameCore/Definition/excluded_adjacency.hpp"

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
