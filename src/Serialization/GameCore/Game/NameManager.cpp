#include "GameCore/Game/NameManager.hpp"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/Game/NameManager.cpp.h"

namespace Serialization {

static const unsigned int CurrentVersion_Game_NameManager = 1;

// Linux XP2 RVA 0x29ff7f0
OStream& operator<<(OStream& stream, const GameCore::Game::NameManager& value) {
    stream << CurrentVersion_Game_NameManager;
    stream << value.m_UsedCityNames;
    return stream;
}

// Linux XP2 RVA 0x29ff830
IStream& operator>>(IStream& stream, GameCore::Game::NameManager& value) {
    unsigned int version;
    stream >> version;
    stream >> value.m_UsedCityNames;
    return stream;
}

} // namespace Serialization
