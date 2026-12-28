#include "GameCore/Game/NationalParks.hpp"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/Game/NationalParks.cpp.h"

namespace Serialization {

static const int CurrentVersion_Game_NationalParks = 1;

// Linux XP2 RVA 0x2a049b0
OStream& operator<<(OStream& stream, const GameCore::Game::NationalParks& value) {
    stream << CurrentVersion_Game_NationalParks;
    stream << value.m_kParks;
    return stream;
}

// Linux XP2 RVA 0x2a049f0
IStream& operator>>(IStream& stream, GameCore::Game::NationalParks& value) {
    int version;
    stream >> version;
    stream >> value.m_kParks;
    return stream;
}

} // namespace Serialization
