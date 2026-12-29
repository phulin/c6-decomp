#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_CityBuildings.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_CityBuildings_Reflection.h"
namespace GameCore::Exports {
inline unsigned int CityBuildings::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int CityBuildings::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline void CityBuildings::FillCache(GameCore::CityBuildings::Reflection::Constants1 *) {}
}
namespace GameCore::Exports {
inline void CityBuildings::FillCache(GameCore::CityBuildings::Reflection::Variants1 *, bool) {}
}
namespace GameCore::Exports {
inline CityBuildings::~CityBuildings() = default;
}
