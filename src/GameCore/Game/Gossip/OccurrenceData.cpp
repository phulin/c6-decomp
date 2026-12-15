#include "GameCore/Game/Gossip/OccurrenceData.hpp"

namespace GameCore::Game::Gossip {

// Linux XP2 RVA 0x29b5e30
void AnarchyData::Serialize(Output& stream, const AnarchyData& data) {
    stream.Version();
    stream(data.eOldGov, stream.rules.governments);
    stream(data.eNewGov, stream.rules.governments);
    stream(data.iTurns);
}

// Linux XP2 RVA 0x29b5e80
void AnarchyData::Serialize(Input& stream, AnarchyData& data) {
    stream.Version();
    stream(data.eNewGov, stream.rules.governments);
    stream(data.eOldGov, stream.rules.governments);
    stream(data.iTurns);
}

} // namespace GameCore::Game::Gossip
