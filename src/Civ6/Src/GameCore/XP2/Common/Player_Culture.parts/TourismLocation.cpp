#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Player/TourismLocation.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2a6df50
OStream& operator<<(OStream& stream, const GameCore::Player::TourismLocation& value) {
    stream << value.m_iPlotIndex;
    stream << value.m_iLifetimeTourism;
    stream << value.m_aTouristCounts;
    return stream;
}

// Linux XP2 RVA 0x2a6df90
IStream& operator>>(IStream& stream, GameCore::Player::TourismLocation& value) {
    stream >> value.m_iPlotIndex;
    stream >> value.m_iLifetimeTourism;
    stream >> value.m_aTouristCounts;
    return stream;
}

} // namespace Serialization
