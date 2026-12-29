#pragma once

#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"
namespace GameCore::City {
inline int Citizens::GetNumUnassignedCitizens() const {
    return m_iNumUnassignedCitizens;
}
}
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Appeal.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Player.h"
#include "Civ6/Src/GameCore/Core/Common/City_Utility.h"
namespace GameCore::City {
inline const GameCore::City::Instance & Citizens::GetCity() const {
    return *m_pCity;
}
}

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
namespace GameCore::City {
inline bool Citizens::IsPlotWorked(const GameCore::Map::Plot::Instance * pPlot) const {
    return GetPlotWorkers(pPlot) > 0;
}
}
namespace GameCore::City {
inline int Citizens::GetPlotWorkers(const GameCore::PlotCoord & kLocation) const {
    return GetPlotIndexWorkers(CityHexspace::GetCityIndexFromPlot(m_pCity.get(), kLocation));
}
}
