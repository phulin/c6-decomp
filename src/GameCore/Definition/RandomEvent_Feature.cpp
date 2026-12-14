#include "GameCore/Definition/RandomEvent_Feature.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22090f0
void RandomEvent_Feature::SetFeatureType(const char* featureType) {
    m_FeatureType = featureType ? featureType : "";
    m_FeatureTypeHash = featureType ? GameCore::Utilities::MakeHash(featureType) : 0;
}

// Linux XP2 RVA 0x2209130
void RandomEvent_Feature::SetRandomEventType(const char* randomEventType) {
    m_RandomEventType = randomEventType ? randomEventType : "";
    m_RandomEventTypeHash = randomEventType ? GameCore::Utilities::MakeHash(randomEventType) : 0;
}

// Linux XP2 RVA 0x2245d80
RandomEvent_Feature::RandomEvent_Feature() = default;

// Linux XP2 RVA 0x227f630
// Linux XP2 RVA 0x227f660
RandomEvent_Feature::~RandomEvent_Feature() = default;

// Linux XP2 RVA 0x231da80
void RandomEvent_Feature::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
