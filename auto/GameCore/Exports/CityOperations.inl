#pragma once
#include "GameCore/Exports/CityOperations.hpp"
#include "GameCore/Exports/Context.hpp"
namespace GameCore::Exports {
inline void CityOperations::operator delete(void* p) { Context::Free(p); }
}
namespace GameCore::Exports {
inline unsigned int CityOperations::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline CityOperations::~CityOperations() = default;
}
