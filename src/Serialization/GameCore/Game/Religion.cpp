#include "GameCore/Game/Religion.hpp"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/Game/Religion.cpp.h"

namespace Serialization {

static const int CurrentVersion_Game_Religion = 7;

// Linux XP2 RVA 0x2a157c0
OStream& operator<<(OStream& stream, const GameCore::Game::Religion& value) {
    stream << CurrentVersion_Game_Religion;
    stream << value.m_nextPantheonFounder;
    stream << value.m_iMinimumFaithForNextPantheon;
    stream << value.m_kReligions;
    return stream;
}

// Linux XP2 RVA 0x2a15820
IStream& operator>>(IStream& stream, GameCore::Game::Religion& value) {
    int version;
    stream >> version;
    stream >> value.m_nextPantheonFounder;
    stream >> value.m_iMinimumFaithForNextPantheon;
    stream >> value.m_kReligions;
    return stream;
}

} // namespace Serialization
