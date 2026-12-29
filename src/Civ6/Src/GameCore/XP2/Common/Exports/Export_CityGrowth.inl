#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_CityGrowth.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_CityGrowth_Reflection.h"
namespace GameCore::Exports {
inline unsigned int CityGrowth::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int CityGrowth::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline void CityGrowth::FillCache(GameCore::CityGrowth::Reflection::Constants1 *) {}
}
namespace GameCore::Exports {
inline void CityGrowth::FillCache(GameCore::CityGrowth::Reflection::Variants1 *, bool) {}
}
namespace GameCore::Exports {
inline CityGrowth::~CityGrowth() = default;
}
