#include "GameCore/AI/Trade/Player.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/Instance.hpp"
#include "Serialization/Enum.inl"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/AI/Trade/Player.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x21b4770
OStream& operator<<(OStream& stream, const GameCore::AI::Trade::Player& value) {
    const int version = 3;
    stream << version;
    stream << value.m_player->GetID();
    stream << value.m_controlId;
    stream << value.m_bestTechDrivenRoad;
    stream << value.m_turnsSinceRailroadTree;
    return stream;
}

// Linux XP2 RVA 0x21b47e0
IStream& operator>>(IStream& stream, GameCore::AI::Trade::Player& value) {
    int version;
    stream >> version;
    GameCore::PlayerTypes player;
    EnumFromStream(stream, player);
    value.m_player = &GameCore::Context::Globals::GetPlayer(player);
    stream >> value.m_controlId;
    ReadVersioned(stream, value.m_bestTechDrivenRoad, version, 2, GameCore::RouteTypes(-1));
    ReadVersioned(stream, value.m_turnsSinceRailroadTree, version, 3, -1);
    value.m_Initialized = true;
    return stream;
}

} // namespace Serialization
