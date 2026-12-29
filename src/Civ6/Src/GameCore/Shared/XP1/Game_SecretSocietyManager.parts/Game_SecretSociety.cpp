#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Game/SecretSociety.cpp.h"

namespace Serialization {

static const int CurrentVersion_Game_SecretSociety = 1;

// Linux XP2 RVA 0x2dcbba0
OStream& operator<<(OStream& stream, const GameCore::Game::SecretSociety& value) {
    stream << CurrentVersion_Game_SecretSociety;
    stream << value.m_eType;
    stream << value.m_iLevel;
    stream << value.m_iTurnFounded;
    stream << value.m_kLocationFounded;
    stream << value.m_vMemberPlayers;
    stream << value.m_vAwarePlayers;
    return stream;
}

// Linux XP2 RVA 0x2dcbc10
IStream& operator>>(IStream& stream, GameCore::Game::SecretSociety& value) {
    int version;
    stream >> version;
    stream >> value.m_eType;
    stream >> value.m_iLevel;
    stream >> value.m_iTurnFounded;
    stream >> value.m_kLocationFounded;
    stream >> value.m_vMemberPlayers;
    stream >> value.m_vAwarePlayers;
    return stream;
}

} // namespace Serialization
