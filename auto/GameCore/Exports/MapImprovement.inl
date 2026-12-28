#pragma once
#include "GameCore/Exports/MapImprovement.hpp"
#include "GameCore/Exports/Context.hpp"
namespace GameCore::Exports {
inline void MapImprovement::operator delete(void* p) { Context::Free(p); }
}
namespace GameCore::Exports {
inline unsigned int MapImprovement::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline MapImprovement::~MapImprovement() = default;
}
