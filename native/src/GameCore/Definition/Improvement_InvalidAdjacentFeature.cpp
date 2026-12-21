#include "String/BasicT.inl"
#include "GameCore/Definition/Improvement_InvalidAdjacentFeature.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Improvement.hpp"

// Linux XP2 RVA 0x223be40
void GameCore::Definition::Improvement_InvalidAdjacentFeature::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2297430
int32 GameCore::Definition::Improvement_InvalidAdjacentFeature::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22de690
void GameCore::Definition::Improvement_InvalidAdjacentFeature::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2200030
void Improvement_InvalidAdjacentFeature::SetFeatureType(const char * featureType) {
    if (featureType) {
        m_FeatureType = featureType;
    } else {
        m_FeatureType.Empty();
    }
}

// Linux XP2 RVA 0x2200050
void Improvement_InvalidAdjacentFeature::SetImprovementType(const char * improvementType) {
    if (improvementType) {
        m_ImprovementType = improvementType;
    } else {
        m_ImprovementType.Empty();
    }
}

// Linux XP2 RVA 0x2298b50
void Improvement_InvalidAdjacentFeature::SetFeatureReference(const GameCore::Definition::Feature * featureReference) { m_FeatureReference = featureReference; }

// Linux XP2 RVA 0x2298b80
void Improvement_InvalidAdjacentFeature::SetImprovementReference(const GameCore::Definition::Improvement * improvementReference) { m_ImprovementReference = improvementReference; }

// Linux XP2 RVA 0x231ca80
void Improvement_InvalidAdjacentFeature::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2a3e4a0
const GameCore::Definition::Feature * Improvement_InvalidAdjacentFeature::GetFeatureReference() const { return m_FeatureReference; }

// Linux XP2 RVA 0x223bde0
Improvement_InvalidAdjacentFeature::Improvement_InvalidAdjacentFeature() = default;

// Linux XP2 RVA 0x227d6d0
// Linux XP2 RVA 0x227d700
Improvement_InvalidAdjacentFeature::~Improvement_InvalidAdjacentFeature() = default;

} // namespace GameCore::Definition
