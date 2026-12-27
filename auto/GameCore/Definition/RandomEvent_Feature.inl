#pragma once
#include "GameCore/Definition/RandomEvent_Feature.hpp"
#include "String/BasicT.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::RandomEvent_Feature::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::RandomEvent_Feature::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::RandomEvent_Feature::GetRandomEventTypeHash() const {
    return m_RandomEventTypeHash;
}
inline uint32 GameCore::Definition::RandomEvent_Feature::GetFeatureTypeHash() const {
    return m_FeatureTypeHash;
}
namespace GameCore::Definition {
inline void RandomEvent_Feature::SetFeatureType(const char * featureType) {
    if (featureType) {
        m_FeatureType = featureType;
        m_FeatureTypeHash = GameCore::Utilities::MakeHash(featureType);
    } else {
        m_FeatureType.Empty();
        m_FeatureTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void RandomEvent_Feature::SetRandomEventType(const char * randomEventType) {
    if (randomEventType) {
        m_RandomEventType = randomEventType;
        m_RandomEventTypeHash = GameCore::Utilities::MakeHash(randomEventType);
    } else {
        m_RandomEventType.Empty();
        m_RandomEventTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void RandomEvent_Feature::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline RandomEvent_Feature::~RandomEvent_Feature() = default;
}
