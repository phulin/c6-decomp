#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_CityBuildQueue.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_CityBuildQueue_Reflection.h"
namespace GameCore::Exports {
inline unsigned int CityBuildQueue::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int CityBuildQueue::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline void CityBuildQueue::FillCache(GameCore::CityBuildQueue::Reflection::Constants1 *) {}
}
namespace GameCore::Exports {
inline void CityBuildQueue::FillCache(GameCore::CityBuildQueue::Reflection::Variants1 *, bool) {}
}
namespace GameCore::Exports {
inline CityBuildQueue::~CityBuildQueue() = default;
}
