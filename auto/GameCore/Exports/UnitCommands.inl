#pragma once
#include "GameCore/Exports/UnitCommands.hpp"
#include "GameCore/Exports/Context.hpp"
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
