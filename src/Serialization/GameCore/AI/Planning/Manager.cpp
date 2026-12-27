#include "GameCore/AI/Planning/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/Instance.hpp"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/AI/Planning/Manager.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x21b7560
OStream& operator<<(OStream& stream, const GameCore::AI::Planning::Manager& value) {
    const unsigned int version = 1;
    stream << version;
    stream << value.m_player->GetID();
    return stream;
}

// Linux XP2 RVA 0x21b75b0
IStream& operator>>(IStream& stream, GameCore::AI::Planning::Manager& value) {
    unsigned int version;
    stream >> version;
    int player;
    stream >> player;
    value.m_player = &GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes(player));
    value.InitializeSignals();
    value.InitArchive();
    value.m_Initialized = true;
    return stream;
}

} // namespace Serialization
