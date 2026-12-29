#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "au/GameCore/City/TerrainModifiers.cpp.h"

// Linux XP2 RVA 0x2899420
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::TerrainModifiers & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore {

} // namespace GameCore
