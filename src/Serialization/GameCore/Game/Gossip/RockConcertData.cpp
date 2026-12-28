#include "GameCore/Game/Gossip/RockConcertData.hpp"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/Game/Gossip/RockConcertData.cpp.h"

namespace Serialization {

static const int CurrentVersion_Game_Gossip_RockConcertData = 6;

// Linux XP2 RVA 0x29b66f0
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::RockConcertData& value) {
    stream << CurrentVersion_Game_Gossip_RockConcertData;
    stream << value.eBandPlayer;
    stream << value.cityID;
    stream << value.szBandName;
    stream << value.eResult;
    return stream;
}

// Linux XP2 RVA 0x29b6750
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::RockConcertData& value) {
    int version;
    stream >> version;
    stream >> value.eBandPlayer;
    stream >> value.cityID;
    stream >> value.szBandName;
    stream >> value.eResult;
    return stream;
}

} // namespace Serialization
