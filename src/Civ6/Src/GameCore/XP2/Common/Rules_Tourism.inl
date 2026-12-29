#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Rules_Tourism.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
namespace GameCore::Rules {
inline int Tourism::CalculateTourismBonusYield(int tourism, int modifier) {
    return static_cast<int>(static_cast<uint>(tourism) * (100u + modifier)) / 100;
}
}
namespace GameCore::Rules {
inline int Tourism::ComputeDieRollModifier(const Unit::Instance* band, const PlotCoord& location) {
    if (!band->GetPlot()) return 0;
    Context::Globals::GetPlayer(band->GetOwner());
    return CalculateLevel(band, location) - 1;
}
}
