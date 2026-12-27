#pragma once
#include "GameCore/Definition/Resource_ValidFeature.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::Resource_ValidFeature::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Resource_ValidFeature::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void Resource_ValidFeature::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline Resource_ValidFeature::~Resource_ValidFeature() = default;
}
namespace GameCore::Definition {
inline const char * Resource_ValidFeature::GetFeatureType() const {
    return m_FeatureType.c_str();
}
}
namespace GameCore::Definition {
inline void Resource_ValidFeature::SetFeatureType(const char * featureType) {
    if (featureType) m_FeatureType = featureType;
    else m_FeatureType.Empty();
}
}
namespace GameCore::Definition {
inline const char * Resource_ValidFeature::GetResourceType() const {
    return m_ResourceType.c_str();
}
}
namespace GameCore::Definition {
inline void Resource_ValidFeature::SetResourceType(const char * resourceType) {
    if (resourceType) m_ResourceType = resourceType;
    else m_ResourceType.Empty();
}
}
