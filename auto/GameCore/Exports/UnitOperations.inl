#pragma once
#include "GameCore/Exports/UnitOperations.hpp"
#include "GameCore/Exports/Context.hpp"
namespace GameCore::Exports {
inline void UnitOperations::operator delete(void* p) { Context::Free(p); }
}
namespace GameCore::Exports {
inline unsigned int UnitOperations::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline UnitOperations::~UnitOperations() = default;
}
