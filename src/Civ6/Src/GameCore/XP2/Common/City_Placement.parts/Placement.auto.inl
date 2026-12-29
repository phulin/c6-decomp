#pragma once
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Appeal.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.h"
namespace GameCore::City {
inline GameCore::City::Placement::PLACEMENT_RESULT Placement::IsValidLocation(GameCore::City::Instance * pkInstance, int iX, int iY) {
    const GameCore::PlotCoord kPrevLocation = pkInstance->GetLocation();
    if (kPrevLocation.IsValid()) return INVALID_LOCATION;
    return IsValidFoundLocation(pkInstance->GetOwner(), iX, iY) ? VALID_LOCATION : INVALID_LOCATION;
}
}
namespace GameCore::City {
inline GameCore::City::Placement::PLACEMENT_RESULT Placement::Set(GameCore::City::Instance * pkInstance, const GameCore::PlotCoord & kWhere, bool bCopyingCity) {
    return Set(pkInstance, kWhere.x, kWhere.y, bCopyingCity);
}
}
namespace GameCore::City {
inline GameCore::City::Placement::PLACEMENT_RESULT Placement::Set(GameCore::District::Instance * pkInstance, const GameCore::PlotCoord & kWhere) {
    return Set(pkInstance, kWhere.x, kWhere.y);
}
}
namespace GameCore::City {
inline GameCore::City::Placement::PLACEMENT_RESULT Placement::IsValidFoundLocation(GameCore::PlayerTypes ePlayer, const GameCore::PlotCoord & kWhere) {
    return IsValidFoundLocation(ePlayer, kWhere.x, kWhere.y);
}
}
