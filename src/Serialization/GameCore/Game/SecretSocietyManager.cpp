#include "FAutoVariableAccess.inl"
#include "GameCore/Game/SecretSocietyManager.hpp"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/Game/SecretSocietyManager.cpp.h"

namespace Serialization {

static const int CurrentVersion = 1;

// Linux XP2 RVA 0x2dcbc80
OStream& operator<<(OStream& stream, const GameCore::Game::SecretSocietyManager& value) {
    stream << CurrentVersion;
    stream << value.m_vSecretSocieties.get();
    return stream;
}

// Linux XP2 RVA 0x2dcbcc0
IStream& operator>>(IStream& stream, GameCore::Game::SecretSocietyManager& value) {
    int version;
    stream >> version;
    stream >> value.m_vSecretSocieties.edit();
    return stream;
}

} // namespace Serialization
