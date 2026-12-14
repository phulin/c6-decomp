#include "GameCore/Cache/Game/Gossip/OccurenceString.hpp"

#include <stdexcept>

using GameCore::Cache::Game::Gossip::OccurenceString;

int main() {
    static_assert(sizeof(OccurenceString) == 0x90);
    std::weak_ptr<char> lifetime;
    {
        OccurenceString record;
        if (&record.GetShort() != &record.m_String || record.GetShort().base.buffer)
            throw std::runtime_error("short string must alias default member");
        record.GetShort().base.buffer = std::make_shared<char>('G');
        lifetime = record.m_String.base.buffer;
        record.m_uiTurn = 0x80000001u;
        record.m_eOtherPlayer = static_cast<GameCore::PlayerTypes>(7);
        record.m_eType = static_cast<GameCore::GossipTypes>(0xfffffffeu);
        OccurenceString copy(record);
        if (copy.GetTurn() != 0x80000001u || copy.GetType() != -2 ||
            copy.m_eOtherPlayer != record.m_eOtherPlayer ||
            copy.GetShort().base.buffer != record.GetShort().base.buffer)
            throw std::runtime_error("cached gossip copy");
        copy.GetShort().base.buffer.reset();
        if (lifetime.expired()) throw std::runtime_error("copy aliases source storage");
    }
    if (!lifetime.expired()) throw std::runtime_error("cached string owner leaked");
}
