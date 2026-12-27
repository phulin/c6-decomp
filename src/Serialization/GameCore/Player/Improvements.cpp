#include "GameCore/Player/Improvements.hpp"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/Player/Improvements.cpp.h"

namespace Serialization {

static const int CurrentVersion = 1;

// Linux XP2 RVA 0x2b1cd70
OStream& operator<<(OStream& stream, const GameCore::Player::Improvements& value) {
    stream << CurrentVersion;
    stream << value.m_aiImprovements;
    stream << value.m_uiImprovementArraySize;
    return stream;
}

// Linux XP2 RVA 0x2b1cdc0
IStream& operator>>(IStream& stream, GameCore::Player::Improvements& value) {
    int version;
    stream >> version;
    stream >> value.m_aiImprovements;
    stream >> value.m_uiImprovementArraySize;
    return stream;
}

} // namespace Serialization
