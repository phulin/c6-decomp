#pragma once
#include "GameCore/City/Placement.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Rules/Appeal/Instance.hpp"
#include "GameCore/Rules/Cities/Instance.hpp"
#include "GameCore/Rules/Improvements/Instance.hpp"
#include "GameCore/Rules/Placement/Instance.hpp"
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
