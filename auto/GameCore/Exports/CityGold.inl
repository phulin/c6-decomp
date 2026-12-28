#pragma once
#include "GameCore/Exports/CityGold.hpp"
#include "GameCore/CityGold/Reflection/Variants1.hpp"
namespace GameCore::Exports {
inline unsigned int CityGold::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int CityGold::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline void CityGold::FillCache(GameCore::CityGold::Reflection::Constants1 *) {}
}
namespace GameCore::Exports {
inline void CityGold::FillCache(GameCore::CityGold::Reflection::Variants1 *, bool) {}
}
namespace GameCore::Exports {
inline CityGold::~CityGold() = default;
}
