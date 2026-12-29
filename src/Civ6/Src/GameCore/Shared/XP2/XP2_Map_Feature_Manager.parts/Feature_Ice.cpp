#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "au/GameCore/Map/Feature/Ice.cpp.h"

namespace GameCore::Map::Feature {

} // namespace GameCore::Map::Feature

// Linux XP2 RVA 0x2dd84e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Map::Feature::Ice & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
