#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameAsynch.h"
namespace GameCore::Exports {
inline unsigned int GameAsynch::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int GameAsynch::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline GameAsynch::~GameAsynch() = default;
}
