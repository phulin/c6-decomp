#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerTechs.h"
namespace GameCore::Exports {
inline unsigned int PlayerTechs::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int PlayerTechs::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline PlayerTechs::~PlayerTechs() = default;
}
