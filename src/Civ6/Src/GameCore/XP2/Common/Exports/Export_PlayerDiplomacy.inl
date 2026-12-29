#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerDiplomacy.h"
namespace GameCore::Exports {
inline unsigned int PlayerDiplomacy::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int PlayerDiplomacy::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    operator delete(this);
    return 0;
}
}
