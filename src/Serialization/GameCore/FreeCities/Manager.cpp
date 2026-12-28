#include "FAutoVariableAccess.inl"
#include "GameCore/FreeCities/Instance.hpp"
#include "GameCore/FreeCities/Manager.hpp"
#include "GameCore/ParentPtr.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "Serialization/Enum.inl"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/FreeCities/Manager.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x294d890
OStream& operator<<(OStream& stream, const GameCore::FreeCities::Manager& value) {
    const int version = 3;
    stream << version;
    if (value.m_player.get()) {
        stream << value.m_player->GetID();
    } else {
        stream << -1;
    }
    EnumToStream(stream, value.m_priority.get());
    stream << value.m_freeCities;
    return stream;
}

// Linux XP2 RVA 0x294d930
IStream& operator>>(IStream& stream, GameCore::FreeCities::Manager& value) {
    int version;
    stream >> version;
    GameCore::PlayerTypes player = static_cast<GameCore::PlayerTypes>(-1);
    ReadVersioned(stream, player, version, 2, static_cast<GameCore::PlayerTypes>(62));
    if (GameCore::Player::Manager::GetInstance().IsValid(player)) {
        value.m_player = &GameCore::Player::Manager::GetInstance().GetPlayer(player);
    } else {
        value.m_player = nullptr;
    }
    if (version >= 3) EnumFromStream(stream, value.m_priority.edit());
    stream >> value.m_freeCities;
    value.InitializeSignals();
    return stream;
}

} // namespace Serialization
