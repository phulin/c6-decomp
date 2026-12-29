#include "Civ6/Src/GameCore/XP2/Common/Game_Gossip_OccurrenceHandlers.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Game/Gossip/AgendaData.cpp.h"

namespace Serialization {

static const int CurrentVersion_Game_Gossip_AgendaData = 6;

// Linux XP2 RVA 0x29b5d30
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::AgendaData& value) {
    stream << CurrentVersion_Game_Gossip_AgendaData;
    stream << static_cast<int>(value.eAgendaLeader);
    stream << static_cast<int>(value.eOtherLeader);
    stream << static_cast<int>(value.eOtherPlayer);
    stream << value.uiModifierHash;
    return stream;
}

// Linux XP2 RVA 0x29b5da0
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::AgendaData& value) {
    int version;
    stream >> version;
    int leader;
    stream >> leader;
    value.eAgendaLeader = static_cast<GameCore::LeaderTypes>(leader);
    stream >> leader;
    value.eOtherLeader = static_cast<GameCore::LeaderTypes>(leader);
    ReadVersioned(stream, value.eOtherPlayer, version, 5, GameCore::PlayerTypes::NO_PLAYER);
    stream >> value.uiModifierHash;
    return stream;
}

} // namespace Serialization
