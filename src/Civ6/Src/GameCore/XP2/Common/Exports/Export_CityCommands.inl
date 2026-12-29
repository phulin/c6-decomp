#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_CityCommands.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
namespace GameCore::Exports {
inline void CityCommands::operator delete(void* p) { Context::Free(p); }
}
namespace GameCore::Exports {
inline unsigned int CityCommands::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline CityCommands::~CityCommands() = default;
}
