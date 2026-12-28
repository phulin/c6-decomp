#pragma once
#include "GameCore/Exports/FeatureLayout.hpp"
#include "GameCore/Map/FeatureLayout.hpp"
namespace GameCore::Exports {
inline unsigned int FeatureLayout::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int FeatureLayout::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline FeatureLayout::~FeatureLayout() = default;
}
