#include "GameCore/Definition/RandomEvent_Yield.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2209c80
void RandomEvent_Yield::SetFeatureType(const char* featureType) {
    m_FeatureType = featureType ? featureType : "";
    m_FeatureTypeHash = featureType ? GameCore::Utilities::MakeHash(featureType) : 0;
}

// Linux XP2 RVA 0x2209cc0
void RandomEvent_Yield::SetRandomEventType(const char* randomEventType) {
    m_RandomEventType = randomEventType ? randomEventType : "";
    m_RandomEventTypeHash = randomEventType ? GameCore::Utilities::MakeHash(randomEventType) : 0;
}

// Linux XP2 RVA 0x2209d00
void RandomEvent_Yield::SetYieldType(const char* yieldType) {
    m_YieldType = yieldType ? yieldType : "";
    m_YieldTypeHash = yieldType ? GameCore::Utilities::MakeHash(yieldType) : 0;
}

// Linux XP2 RVA 0x2246190
RandomEvent_Yield::RandomEvent_Yield() = default;

// Linux XP2 RVA 0x227f8c0
// Linux XP2 RVA 0x227f900
RandomEvent_Yield::~RandomEvent_Yield() = default;

// Linux XP2 RVA 0x231dc00
void RandomEvent_Yield::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
