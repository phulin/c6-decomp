#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_FeatureLayout.h"
#include "Civ6/Src/GameCore/Core/Common/Map_FeaturePlots.h"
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
