#include "GameCore/Definition/feature_yield_change.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f9800
void Feature_YieldChange::SetFeatureType(const char* featureType) {
    m_FeatureType = featureType ? featureType : "";
    m_FeatureTypeHash = featureType ? c6::initialization::MakeHash(featureType) : 0;
}

// Linux XP2 RVA 0x21f9840
void Feature_YieldChange::SetYieldType(const char* yieldType) {
    m_YieldType = yieldType ? yieldType : "";
    m_YieldTypeHash = yieldType ? c6::initialization::MakeHash(yieldType) : 0;
}

// Linux XP2 RVA 0x2234ed0
Feature_YieldChange::Feature_YieldChange() = default;

// Linux XP2 RVA 0x227c040
// Linux XP2 RVA 0x227c070
Feature_YieldChange::~Feature_YieldChange() = default;

// Linux XP2 RVA 0x231c070
void Feature_YieldChange::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
