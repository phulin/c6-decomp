#include "FAutoVariableAccess.inl"
#include "Types/Vector.inl"
#include "GameCore/Game/Gossip/Manager.hpp"
#include "GameCore/Game/Gossip/Occurrence.hpp"
#include "Serialization/FieldStreams.inl"
#include <algorithm>

namespace Serialization {

static const int CurrentVersion = 3;

// Linux XP2 RVA 0x29b1160
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::Manager& value) {
    stream << CurrentVersion;
    stream << value.m_gossipItems;
    stream << value.m_turnVisibilities;
    stream << value.m_queuedGossips;
    return stream;
}

// Linux XP2 RVA 0x29b11c0
IStream& operator>>(IStream& loadFrom, GameCore::Game::Gossip::Manager& writeTo) {
    int iVersion;
    loadFrom >> iVersion;

    auto& gossipItems = writeTo.m_gossipItems;
    gossipItems.clear();
    writeTo.m_turnVisibilities.edit().clear();
    loadFrom >> gossipItems;
    loadFrom >> writeTo.m_turnVisibilities;
    ReadVersioned(loadFrom, writeTo.m_queuedGossips, iVersion, 3, writeTo.m_queuedGossips);

    GameCore::Game::Gossip::OccurrenceList tempQueuedGossips(writeTo.m_queuedGossips);
    writeTo.m_queuedGossips.clear();
    for (auto& gossip : tempQueuedGossips) {
        auto gossipItem = std::find_if(
            gossipItems.begin(), gossipItems.end(),
            [&gossip](const std::shared_ptr<GameCore::Game::Gossip::Occurrence>& item) {
                return gossip->m_eType == item->m_eType &&
                       gossip->m_iGameTurn == item->m_iGameTurn &&
                       gossip->m_eViewedPlayer == item->m_eViewedPlayer;
            });
        if (gossipItem != gossipItems.end())
            writeTo.m_queuedGossips.push_back(*gossipItem);
    }
    return loadFrom;
}

} // namespace Serialization
