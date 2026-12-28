#include "FAutoVariableAccess.inl"
#include "GameCore/Game/SecretSocietyManager.hpp"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/Game/SecretSocietyManager.cpp.h"

namespace Serialization {

static const int CurrentVersion_Game_SecretSocietyManager = 1;

// Linux XP2 RVA 0x2dcbc80
OStream& operator<<(OStream& stream, const GameCore::Game::SecretSocietyManager& value) {
    stream << CurrentVersion_Game_SecretSocietyManager;
    stream << value.m_vSecretSocieties.get();
    return stream;
}



} // namespace Serialization
