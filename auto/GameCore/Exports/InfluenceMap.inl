#pragma once
#include "GameCore/Exports/InfluenceMap.hpp"
#include "GameCore/AI/InfluenceMap.hpp"
#include "GameCore/Cache/AI/InfluenceMap.hpp"
#include "GameCore/Exports/Context.hpp"
namespace GameCore::Exports {
inline void InfluenceMap::operator delete(void* p) { Context::Free(p); }
}
namespace GameCore::Exports {
inline InfluenceMap::~InfluenceMap() = default;
}
namespace GameCore::Exports {
inline unsigned int InfluenceMap::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
