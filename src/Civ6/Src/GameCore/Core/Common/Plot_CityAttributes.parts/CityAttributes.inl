#pragma once

#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"

namespace GameCore::Map::Plot {

// Linux XP2 RVA 0x27bbbf0
inline CityAttributes::CityAttributes() { Initialize(); }

// Linux XP2 RVA 0x27bbc20
inline void CityAttributes::Initialize() {
    m_kValues.m_ePlayer = -1;
    m_kValues.m_eWonderType = -1;
    m_kValues.m_idDistrict = -1;
    m_kValues.m_idWorkingCity = -1;
    m_kValues.m_idOwningCity = -1;
    m_kValues.m_uiPlotYieldEffect = 0;
    m_kValues.m_validDomains = 0;
}

} // namespace GameCore::Map::Plot
