#include "AutoVariableString.hpp"
#include "GameCore/City/TerrainClassYieldImprovementModifiers.hpp"
#include "au/GameCore/City/TerrainClassYieldImprovementModifiers.cpp.h"

namespace GameCore::City {



} // namespace GameCore::City

// Linux XP2 RVA 0x28994c0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::TerrainClassYieldImprovementModifiers & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
