#pragma once

#include "Civ6/Src/GameCore/Core/Exports/Export_MapImprovement.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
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
