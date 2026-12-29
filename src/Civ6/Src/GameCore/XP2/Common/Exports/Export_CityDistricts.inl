#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_CityDistricts.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_CityDistricts_Reflection.h"
namespace GameCore::Exports {
inline unsigned int CityDistricts::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int CityDistricts::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline void CityDistricts::FillCache(GameCore::CityDistricts::Reflection::Constants1 *) {}
}
namespace GameCore::Exports {
inline void CityDistricts::FillCache(GameCore::CityDistricts::Reflection::Variants1 *, bool) {}
}
namespace GameCore::Exports {
inline CityDistricts::~CityDistricts() = default;
}
