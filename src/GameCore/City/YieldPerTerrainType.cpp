#include "FixedPointT.inl"
#include "AutoVariableString.hpp"
#include "GameCore/City/YieldPerTerrainType.hpp"
#include "au/GameCore/City/YieldPerTerrainType.cpp.h"

namespace GameCore::City {



} // namespace GameCore::City

// Linux XP2 RVA 0x2899380
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::YieldPerTerrainType & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
