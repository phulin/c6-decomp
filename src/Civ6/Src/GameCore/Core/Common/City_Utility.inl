#pragma once

#include "Civ6/Src/GameCore/Core/Common/City_Utility.h"

namespace GameCore::City {

// Linux XP2 RVA 0x1fe6e30
inline uint CityHexspace::ComputePlotsFromRadius(int iRadius) {
    if (iRadius == 0) return 1;
    if (iRadius > 0) return 6u * iRadius + ComputePlotsFromRadius(iRadius - 1);
    return 0;
}

} // namespace GameCore::City

namespace GameCore::City {
inline uint CityHexspace::GetNumPlots() {
    return ComputePlotsFromRadius(3);
}
}
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/WrapCoordDifference.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
