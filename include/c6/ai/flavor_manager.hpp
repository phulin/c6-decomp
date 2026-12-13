#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::FlavorManager
namespace GameCore::AI {
class FlavorManager {
public:
    // XP2 declaration 0x20ba6e0
    FlavorManager();
    // XP2 declaration 0x20ba7d0
    ~FlavorManager();
private:
    // XP2 declaration 0x20ba680
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x20ba600
    void Write(Serialization::OStream & stream) const;
    FAutoArchiveClassContainer<GameCore::AI::FlavorManager> m_syncArchive;  // offset 0x0
    GameCore::Player::Instance * m_pPlayer;  // offset 0x98
    FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::FlavorManager> m_personalityFlavor;  // offset 0xa0
    FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::FlavorManager> m_activeFlavor;  // offset 0xc8
};
}
#endif // XP2 scaffold
