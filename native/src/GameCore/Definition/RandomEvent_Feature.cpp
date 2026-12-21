#include "String/BasicT.inl"
#include "GameCore/Definition/RandomEvent_Feature.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2245de0
void GameCore::Definition::RandomEvent_Feature::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22f9640
void GameCore::Definition::RandomEvent_Feature::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x29749d0
uint32 GameCore::Definition::RandomEvent_Feature::GetRandomEventTypeHash() const {
    return m_RandomEventTypeHash;
}

// Linux XP2 RVA 0x29749e0
uint32 GameCore::Definition::RandomEvent_Feature::GetFeatureTypeHash() const {
    return m_FeatureTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x22090f0
void RandomEvent_Feature::SetFeatureType(const char * featureType) {
    if (featureType) {
        m_FeatureType = featureType;
        m_FeatureTypeHash = GameCore::Utilities::MakeHash(featureType);
    } else {
        m_FeatureType.Empty();
        m_FeatureTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2209130
void RandomEvent_Feature::SetRandomEventType(const char * randomEventType) {
    if (randomEventType) {
        m_RandomEventType = randomEventType;
        m_RandomEventTypeHash = GameCore::Utilities::MakeHash(randomEventType);
    } else {
        m_RandomEventType.Empty();
        m_RandomEventTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231da80
void RandomEvent_Feature::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2245d80
RandomEvent_Feature::RandomEvent_Feature() = default;

// Linux XP2 RVA 0x227f630
// Linux XP2 RVA 0x227f660
RandomEvent_Feature::~RandomEvent_Feature() = default;

} // namespace GameCore::Definition
