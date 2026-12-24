#pragma once

#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Improvement_ValidResource.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Unit.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2194c70
inline const Improvement_ValidResourceReferenceCollection & Resource::GetImprovementCollection() const {
    return m_ImprovementCollection;
}

// Linux XP2 RVA 0x21d5560
inline const Resource_HarvestReferenceCollection & Resource::GetHarvests() const {
    return m_Harvests;
}

// Linux XP2 RVA 0x2194ca0
inline const Improvement * Improvement_ValidResource::GetImprovementReference() const {
    return m_ImprovementReference;
}

// Linux XP2 RVA 0x21d5f60
inline bool Improvement_ValidResource::IsMustRemoveFeature() const {
    return m_MustRemoveFeature;
}

// Linux XP2 RVA 0x21d5fa0
inline const FeatureReferenceCollection & Improvement::GetValidFeatures() const {
    return m_ValidFeatures;
}

// Linux XP2 RVA 0x1fe2690
inline const Civic * Unit::GetPrereqCivicReference() const {
    return m_PrereqCivicReference;
}

} // namespace GameCore::Definition
