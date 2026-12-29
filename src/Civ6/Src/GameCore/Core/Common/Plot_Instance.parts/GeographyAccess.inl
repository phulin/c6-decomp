#pragma once

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

// Linux XP2 RVA 0x2002a50
inline const GameCore::Map::Region::Instance* GameCore::Map::Plot::Instance::GetRegion() const {
    return m_pkRegion;
}

// Linux XP2 RVA 0x2003560
inline const GameCore::Map::Area::Instance* GameCore::Map::Plot::Instance::GetArea() const {
    return m_pkArea;
}

// Linux XP2 RVA 0x2a3ddd0
inline GameCore::Map::Area::Instance * GameCore::Map::Plot::Instance::GetArea() {
    return m_pkArea;
}
