#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_CityCitizens.h"
namespace GameCore::Exports {
inline unsigned int CityCitizens::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int CityCitizens::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline void CityCitizens::FillCache(GameCore::CityCitizens::Reflection::Constants1 *) {}
}
namespace GameCore::Exports {
inline void CityCitizens::FillCache(GameCore::CityCitizens::Reflection::Variants1 *, bool) {}
}
namespace GameCore::Exports {
inline CityCitizens::~CityCitizens() = default;
}
