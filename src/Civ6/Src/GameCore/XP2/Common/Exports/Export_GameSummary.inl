#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameSummary.h"
namespace GameCore::Exports {
inline unsigned int GameSummary::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int GameSummary::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline GameSummary::~GameSummary() = default;
}
