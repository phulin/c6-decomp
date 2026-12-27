#include "AutoVariableString.hpp"
#include "GameCore/Barbarian/CampLocation.hpp"
#include "au/GameCore/Barbarian/CampLocation.cpp.h"





namespace GameCore::Barbarian {










// Linux XP2 RVA 0x2833270
AutoVariableString CampLocation::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_iPlotIndex=%i", m_iPlotIndex);
    return text;
}

} // namespace GameCore::Barbarian

// Linux XP2 RVA 0x28316d0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Barbarian::CampLocation & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
