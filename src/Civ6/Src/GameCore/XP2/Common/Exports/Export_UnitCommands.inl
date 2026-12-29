#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_UnitCommands.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
namespace GameCore::Exports {
inline void UnitCommands::operator delete(void* p) { Context::Free(p); }
}
namespace GameCore::Exports {
inline UnitCommands::~UnitCommands() = default;
}
namespace GameCore::Exports {
inline unsigned int UnitCommands::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
