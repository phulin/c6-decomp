#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "au/GameCore/City/DynamicAdjacencyBonus.cpp.h"

namespace GameCore::City {

} // namespace GameCore::City

// Linux XP2 RVA 0x2899330
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::DynamicAdjacencyBonus & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
