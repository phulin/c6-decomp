#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_InfluenceMap.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/InfluenceMap.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Ai_InfluenceMap.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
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
