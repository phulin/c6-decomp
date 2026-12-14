#include "GameCore/Definition/Feature_Remove.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f9430
void Feature_Remove::SetFeatureType(const char* featureType) {
    m_FeatureType = featureType ? featureType : "";
}

// Linux XP2 RVA 0x21f9450
void Feature_Remove::SetYieldType(const char* yieldType) {
    m_YieldType = yieldType ? yieldType : "";
}

// Linux XP2 RVA 0x2234b40
Feature_Remove::Feature_Remove() = default;

// Linux XP2 RVA 0x227bf50
// Linux XP2 RVA 0x227bf80
Feature_Remove::~Feature_Remove() = default;

// Linux XP2 RVA 0x231bfa0
void Feature_Remove::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
