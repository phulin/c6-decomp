#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Strategy.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Gossip/StrategyData.hpp"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/Game/Gossip/StrategyData.cpp.h"

namespace Serialization {

static const int CurrentVersion_Game_Gossip_StrategyData = 6;

// Linux XP2 RVA 0x29b6850
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::StrategyData& value) {
    stream << CurrentVersion_Game_Gossip_StrategyData;
    WriteIndexToHash(stream, static_cast<unsigned int>(value.iStrategy), GameCore::Definitions::GetStrategyDefinitions());
    stream << value.bStarted;
    return stream;
}

// Linux XP2 RVA 0x29b68a0
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::StrategyData& value) {
    int version;
    stream >> version;
    value.iStrategy = static_cast<int>(ReadHashToIndex(stream, GameCore::Definitions::GetStrategyDefinitions()));
    stream >> value.bStarted;
    return stream;
}

} // namespace Serialization
