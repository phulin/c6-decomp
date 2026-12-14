#include "GameCore/Definition/improvement_invalid_adjacent_feature.hpp"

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
