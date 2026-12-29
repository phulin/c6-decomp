#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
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
