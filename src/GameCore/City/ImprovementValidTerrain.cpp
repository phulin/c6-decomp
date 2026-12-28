#include "AutoVariableString.hpp"
#include "GameCore/City/ImprovementValidTerrain.hpp"
#include "au/GameCore/City/ImprovementValidTerrain.cpp.h"

namespace GameCore::City {



} // namespace GameCore::City

// Linux XP2 RVA 0x2899470
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::ImprovementValidTerrain & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
