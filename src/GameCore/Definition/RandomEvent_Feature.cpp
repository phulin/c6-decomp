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


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2245de0
    void RandomEvent_Feature::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22f9640
    void RandomEvent_Feature::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x29749e0
    [[nodiscard]] std::uint32_t RandomEvent_Feature::GetFeatureTypeHash() const { return m_FeatureTypeHash; }

    // Linux XP2 RVA 0x29749d0
    [[nodiscard]] std::uint32_t RandomEvent_Feature::GetRandomEventTypeHash() const { return m_RandomEventTypeHash; }

}
