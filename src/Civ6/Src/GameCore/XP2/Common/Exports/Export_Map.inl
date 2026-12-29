#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Map.h"
namespace GameCore::Exports {
inline unsigned int Map::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int Map::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline Map::~Map() = default;
}
