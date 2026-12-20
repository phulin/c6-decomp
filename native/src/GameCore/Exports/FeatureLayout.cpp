#include "GameCore/Exports/FeatureLayout.hpp"
#include "GameCore/Map/FeatureLayout.hpp"
#include "GameCore/Messages/Manager.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c85b30
FeatureLayout::FeatureLayout(GameCore::Map::FeatureLayout * pkFeatureLayout)
    : m_pkFeatureLayout(pkFeatureLayout), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c85bd0
void FeatureLayout::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c85c80
unsigned int FeatureLayout::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c85c90
unsigned int FeatureLayout::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports
