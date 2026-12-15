#include "GameCore/Definition/Improvement_InvalidAdjacentFeature.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2200030
void Improvement_InvalidAdjacentFeature::SetFeatureType(const char* featureType) {
    m_FeatureType = featureType ? featureType : "";
}

// Linux XP2 RVA 0x2200050
void Improvement_InvalidAdjacentFeature::SetImprovementType(const char* improvementType) {
    m_ImprovementType = improvementType ? improvementType : "";
}

// Linux XP2 RVA 0x223bde0
Improvement_InvalidAdjacentFeature::Improvement_InvalidAdjacentFeature() = default;

// Linux XP2 RVA 0x227d6d0
// Linux XP2 RVA 0x227d700
Improvement_InvalidAdjacentFeature::~Improvement_InvalidAdjacentFeature() = default;

// Linux XP2 RVA 0x231ca80
void Improvement_InvalidAdjacentFeature::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2297430
    [[nodiscard]] std::int32_t Improvement_InvalidAdjacentFeature::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x223be40
    void Improvement_InvalidAdjacentFeature::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22de690
    void Improvement_InvalidAdjacentFeature::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2298b50
    void Improvement_InvalidAdjacentFeature::SetFeatureReference(const Feature* featureReference) { m_FeatureReference = featureReference; }

    // Linux XP2 RVA 0x2298b80
    void Improvement_InvalidAdjacentFeature::SetImprovementReference(const Improvement* improvementReference) { m_ImprovementReference = improvementReference; }

    // Linux XP2 RVA 0x2a3e4a0
    [[nodiscard]] const Feature* Improvement_InvalidAdjacentFeature::GetFeatureReference() const { return m_FeatureReference; }

}
