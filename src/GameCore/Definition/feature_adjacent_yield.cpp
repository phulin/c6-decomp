#include "GameCore/Definition/feature_adjacent_yield.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f9220
void Feature_AdjacentYield::SetFeatureType(const char* featureType) {
    m_FeatureType = featureType ? featureType : "";
}

// Linux XP2 RVA 0x21f9240
void Feature_AdjacentYield::SetYieldType(const char* yieldType) {
    m_YieldType = yieldType ? yieldType : "";
}

// Linux XP2 RVA 0x2234970
Feature_AdjacentYield::Feature_AdjacentYield() = default;

// Linux XP2 RVA 0x227beb0
// Linux XP2 RVA 0x227bee0
Feature_AdjacentYield::~Feature_AdjacentYield() = default;

// Linux XP2 RVA 0x231bf30
void Feature_AdjacentYield::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
