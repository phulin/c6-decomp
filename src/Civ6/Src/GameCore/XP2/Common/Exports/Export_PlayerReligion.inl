#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerReligion.h"
namespace GameCore::Exports {
inline unsigned int PlayerReligion::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int PlayerReligion::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline PlayerReligion::~PlayerReligion() = default;
}
