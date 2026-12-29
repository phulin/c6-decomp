#pragma once

#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Instance.h"

// Linux XP2 RVA 0x2167860
inline const int GameCore::FreeCities::Instance::GetUrbanDefenses() const {
    return m_iUrbanDefenses;
}
