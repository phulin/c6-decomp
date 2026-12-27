#include "FixedPointT.inl"
#include "AutoVariableString.hpp"
#include "GameCore/City/YieldPerTerrainType.hpp"
#include "au/GameCore/City/YieldPerTerrainType.cpp.h"

namespace GameCore::City {

// Linux XP2 RVA 0x289cd50
AutoVariableString YieldPerTerrainType::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eTerrainType=%i, m_eYieldType=%i , m_xAmount=%i",
        m_eTerrainType, m_eYieldType, m_xAmount.AsInt());
    return text;
}

} // namespace GameCore::City

// Linux XP2 RVA 0x2899380
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::YieldPerTerrainType & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
