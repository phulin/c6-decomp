#pragma once

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::Occurrence
namespace GameCore::Game::Gossip {
struct Occurrence {
public:
    GameCore::GossipTypes m_eType;  // offset 0x8
    int m_iGameTurn;  // offset 0xc
    GameCore::PlayerTypes m_eViewedPlayer;  // offset 0x10
    // No separate body
    Occurrence();
    // XP2 declaration 0x29c8030
    Occurrence(GameCore::GossipTypes eType);
    // XP2 declaration 0x29c7e20
    Occurrence(GameCore::GossipTypes eType, GameCore::PlayerTypes ePlayer);
    // No separate body
    virtual bool GetDescription(Localization::String &, const GameCore::Player::Instance &, Localization::String &) const = 0;  // virtual slot 0
    // No separate body
    virtual void SendGossipToAi(GameCore::Player::Instance &) const = 0;  // virtual slot 1
    // No separate body
    virtual GameCore::PlayerTypes GetOtherPlayer() const = 0;  // virtual slot 2
    // XP2 declaration 0x29c3a80
    GameCore::GossipTypes GetType() const;
    // XP2 declaration 0x29b6df0
    virtual void Read(Serialization::IStream & kLoadFrom);  // virtual slot 3
    // XP2 declaration 0x29b6e30
    virtual void Write(Serialization::OStream & kSaveTo) const;  // virtual slot 4
    // XP2 declaration 0x29b3850
    AutoVariableString toString() const;
};
}
#endif // XP2 scaffold
