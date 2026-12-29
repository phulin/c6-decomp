#pragma once

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

// Linux XP2 RVA 0x213d220
inline int GameCore::Map::Plot::Instance::GetUnitCount() const {
    return m_kVariants.m_cUnitCount;
}
