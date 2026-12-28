#include "GameCore/ParentPtr.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "Serialization/Enum.inl"
#include "GameCore/Player/Quests.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/Player/Quests.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2b5cbe0
IStream& operator>>(IStream& stream, GameCore::Player::Quests& value) {
    int version;
    stream >> version;
    GameCore::PlayerTypes player = GameCore::PlayerTypes::NO_PLAYER;
    EnumFromStream(stream, player);
    value.Initialize(&GameCore::Context::Globals::GetPlayer(player));
    return stream;
}

static const int CurrentVersion_Player_Quests = 1;

// Linux XP2 RVA 0x2b5cb40
OStream& operator<<(OStream& stream, const GameCore::Player::Quests& value) {
    stream << CurrentVersion_Player_Quests;
    const auto player = value.m_pPlayer != nullptr
        ? value.m_pPlayer->GetID() : GameCore::PlayerTypes::NO_PLAYER;
    EnumToStream(stream, player);
    return stream;
}

} // namespace Serialization
