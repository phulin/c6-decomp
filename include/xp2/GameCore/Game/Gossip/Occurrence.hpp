#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Game::Gossip {

class Occurrence {
protected:
    Occurrence() = default;
public:
    // XP2 declaration 0x29b3850
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
    // XP2 declaration 0x29b6df0
    virtual void Read(Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x29b6e30
    virtual void Write(Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x29c3a80
    GameCore::GossipTypes GetType() const;
    // XP2 declaration 0x29c7e20
    Occurrence(GameCore::GossipTypes eType, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c8030
    Occurrence(GameCore::GossipTypes eType);
private:
    GameCore::GossipTypes m_eType;  // 0x8
    int m_iGameTurn;  // 0xc
    GameCore::PlayerTypes m_eViewedPlayer;  // 0x10
};

} // namespace xp2::GameCore::Game::Gossip
