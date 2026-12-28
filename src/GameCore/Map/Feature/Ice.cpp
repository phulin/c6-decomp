#include "GameCore/Map/Feature/Ice.hpp"
#include "AutoVariableString.hpp"
#include "au/GameCore/Map/Feature/Ice.cpp.h"

namespace GameCore::Map::Feature {





} // namespace GameCore::Map::Feature

// Linux XP2 RVA 0x2dd84e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Map::Feature::Ice & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
