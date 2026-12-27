#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "FixedPointT.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::AI {

struct CityReligionAnalysis {
    GameCore::Player::CityID CityId;
    GameCore::PlotCoord Location;
    GameCore::PlotCoord ReachableLocation;
    GameCore::FixedPoint ConversionScore;
    GameCore::FixedPoint StrengthNeededForMajority;
    bool AlreadyConverted;
    GameCore::FixedPoint CommittedConversionScore;
    ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > AssignedUnits;
    // XP2 declaration 0x2172040
    AutoVariableString toString() const;
};

} // namespace GameCore::AI
