#include "GameCore/Game/ParkData.hpp"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/Game/ParkData.cpp.h"

namespace Serialization {

static const int CurrentVersion_Game_ParkData = 1;

// Linux XP2 RVA 0x2a048f0
OStream& operator<<(OStream& stream, const GameCore::Game::ParkData& value) {
    stream << CurrentVersion_Game_ParkData;
    stream << value.m_eFounder;
    stream << value.m_iTurnFounded;
    stream << value.m_aPlotIndices;
    stream << value.m_szName;
    return stream;
}

// Linux XP2 RVA 0x2a04950
IStream& operator>>(IStream& stream, GameCore::Game::ParkData& value) {
    int version;
    stream >> version;
    stream >> value.m_eFounder;
    stream >> value.m_iTurnFounded;
    stream >> value.m_aPlotIndices;
    stream >> value.m_szName;
    return stream;
}

} // namespace Serialization
