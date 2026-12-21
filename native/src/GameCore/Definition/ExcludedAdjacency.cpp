#include "String/BasicT.inl"
#include "GameCore/Definition/ExcludedAdjacency.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Trait.hpp"

// Linux XP2 RVA 0x2233010
void GameCore::Definition::ExcludedAdjacency::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2292820
int32 GameCore::Definition::ExcludedAdjacency::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22c9ce0
void GameCore::Definition::ExcludedAdjacency::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f82f0
void ExcludedAdjacency::SetTraitType(const char * traitType) {
    if (traitType) {
        m_TraitType = traitType;
    } else {
        m_TraitType.Empty();
    }
}

// Linux XP2 RVA 0x21f8310
void ExcludedAdjacency::SetYieldChangeId(const char * yieldChangeId) {
    if (yieldChangeId) {
        m_YieldChangeId = yieldChangeId;
    } else {
        m_YieldChangeId.Empty();
    }
}

// Linux XP2 RVA 0x2292840
void ExcludedAdjacency::SetTraitReference(const GameCore::Definition::Trait * traitReference) { m_TraitReference = traitReference; }

// Linux XP2 RVA 0x231be90
void ExcludedAdjacency::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2a41490
const char * ExcludedAdjacency::GetYieldChangeId() const { return m_YieldChangeId.c_str(); }

// Linux XP2 RVA 0x2a414b0
const GameCore::Definition::Trait * ExcludedAdjacency::GetTraitReference() const { return m_TraitReference; }

// Linux XP2 RVA 0x2232fb0
ExcludedAdjacency::ExcludedAdjacency() = default;

// Linux XP2 RVA 0x227bb00
// Linux XP2 RVA 0x227bb30
ExcludedAdjacency::~ExcludedAdjacency() = default;

} // namespace GameCore::Definition
