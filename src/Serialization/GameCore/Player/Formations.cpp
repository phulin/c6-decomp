#include "GameCore/Player/Formations.hpp"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/Player/Formations.cpp.h"

namespace Serialization {

static const int CurrentVersion_Player_Formations = 1;

// Linux XP2 RVA 0x2b04d70
OStream& operator<<(OStream& stream, const GameCore::Player::Formations& value) {
    stream << CurrentVersion_Player_Formations;
    stream << value.m_kFormations;
    return stream;
}

// Linux XP2 RVA 0x2b04da0
IStream& operator>>(IStream& stream, GameCore::Player::Formations& value) {
    int version;
    stream >> version;
    stream >> value.m_kFormations;
    return stream;
}

} // namespace Serialization
