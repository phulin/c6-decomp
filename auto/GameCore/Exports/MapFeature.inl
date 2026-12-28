#pragma once
#include "GameCore/Exports/MapFeature.hpp"
#include "GameCore/Exports/Context.hpp"
namespace GameCore::Exports {
inline void MapFeature::operator delete(void* p) { Context::Free(p); }
}
namespace GameCore::Exports {
inline unsigned int MapFeature::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline MapFeature::~MapFeature() = default;
}
