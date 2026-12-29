#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/Unit.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2c458e0
OStream& operator<<(OStream& stream, const GameCore::Unit::Sight::PlotEntry& value) {
    stream << value.m_iRing;
    stream << value.m_uiIndex;
    return stream;
}

// Linux XP2 RVA 0x2c45910
IStream& operator>>(IStream& stream, GameCore::Unit::Sight::PlotEntry& value) {
    stream >> value.m_iRing;
    stream >> value.m_uiIndex;
    return stream;
}

} // namespace Serialization
