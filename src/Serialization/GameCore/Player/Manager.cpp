#include "GameCore/Player/InitializationParameters.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/Player/Manager.cpp.h"

namespace Serialization {

static const int CurrentVersion_Player_Manager = 1;

// Linux XP2 RVA 0x2b51060
OStream& operator<<(OStream& stream, const GameCore::Player::Manager& value) {
    stream << CurrentVersion_Player_Manager;
    stream << value.m_uiPlayerCount;
    for (unsigned i = 0; i < value.m_uiPlayerCount; ++i) {
        const auto* player = value.m_aIndexToPlayer[i];
        stream << player->GetID();
        stream << *player;
    }
    return stream;
}

// Linux XP2 RVA 0x2b510f0
IStream& operator>>(IStream& stream, GameCore::Player::Manager& value) {
    int version;
    unsigned count;
    stream >> version;
    stream >> count;
    value.m_uiPlayerCount = 0;
    for (unsigned i = 0; i < count; ++i) {
        GameCore::Player::InitializationParameters params;
        params.m_bSerialization = true;
        stream >> params.m_ePlayer;
        stream >> *value.InitializePlayer(params);
    }
    return stream;
}

} // namespace Serialization
