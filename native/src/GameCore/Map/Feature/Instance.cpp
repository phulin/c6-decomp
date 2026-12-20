#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Feature/Instance.hpp"

namespace GameCore::Map {

// Linux XP2 RVA 0x2bcae60
Feature::Instance::Instance(GameCore::Map::Plot::Instance * pkOwner) : m_pkOwner(pkOwner) {}

// Linux XP2 RVA 0x2c8af80
bool Feature::Instance::IsValid() const {
    return m_pkOwner != nullptr;
}

// Linux XP2 RVA 0x293b370
GameCore::FeatureTypes Feature::Instance::GetType() const {
    return m_pkOwner->GetFeatureType();
}

// Linux XP2 RVA 0x293b380
const GameCore::Map::FeatureLayout * Feature::Instance::GetLayout() const {
    return m_pkOwner->GetFeatureLayout();
}

// Linux XP2 RVA 0x293b3c0
const GameCore::Map::Feature::Instance::PropertyMap & Feature::Instance::GetProperties() const {
    return m_pkOwner->GetDynamicProperties(Properties::Feature);
}

// Linux XP2 RVA 0x293b420
GameCore::Map::Feature::Instance::PropertyMap & Feature::Instance::EditProperties() {
    return m_pkOwner->EditDynamicProperties(Properties::Feature);
}

} // namespace GameCore::Map
