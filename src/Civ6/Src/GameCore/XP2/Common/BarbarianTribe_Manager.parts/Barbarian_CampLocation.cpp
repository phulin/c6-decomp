#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "au/GameCore/Barbarian/CampLocation.cpp.h"

namespace GameCore::Barbarian {

} // namespace GameCore::Barbarian

// Linux XP2 RVA 0x28316d0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Barbarian::CampLocation & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
