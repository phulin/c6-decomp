#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Gossip_Occurrence.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Game/Gossip/Manager.cpp.h"
#include <algorithm>

namespace Serialization {

static const int CurrentVersion_Game_Gossip_Manager = 3;

// Linux XP2 RVA 0x29b1160
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::Manager& value) {
    stream << CurrentVersion_Game_Gossip_Manager;
    stream << value.m_gossipItems;
    stream << value.m_turnVisibilities;
    stream << value.m_queuedGossips;
    return stream;
}

// Linux XP2 RVA 0x29b11c0
IStream& operator>>(IStream& loadFrom, GameCore::Game::Gossip::Manager& writeTo) {
    int iVersion;
    loadFrom >> iVersion;

    writeTo.m_gossipItems.clear();
    writeTo.m_turnVisibilities.edit().clear();
    loadFrom >> writeTo.m_gossipItems;
    loadFrom >> writeTo.m_turnVisibilities;
    ReadVersioned(loadFrom, writeTo.m_queuedGossips, iVersion, 3, writeTo.m_queuedGossips);

    GameCore::Game::Gossip::OccurrenceList tempQueuedGossips(writeTo.m_queuedGossips);
    writeTo.m_queuedGossips.clear();
    for (auto& gossip : tempQueuedGossips) {
        auto gossipItem = std::find_if(
            writeTo.m_gossipItems.begin(), writeTo.m_gossipItems.end(),
            [&gossip](const std::shared_ptr<GameCore::Game::Gossip::Occurrence>& item) {
                return gossip->m_eType == item->m_eType &&
                       gossip->m_iGameTurn == item->m_iGameTurn &&
                       gossip->m_eViewedPlayer == item->m_eViewedPlayer;
            });
        if (!(gossipItem != writeTo.m_gossipItems.end())) continue;
        writeTo.m_queuedGossips.push_back(*gossipItem);
    }
    return loadFrom;
}

} // namespace Serialization
