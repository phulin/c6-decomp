#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI {

class FlavorManager {
    // XP2 declaration 0x20ba600
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x20ba680
    void Read(Serialization::IStream & stream);
public:
    // XP2 declaration 0x20ba6e0
    FlavorManager();
    // XP2 declaration 0x20ba7d0
    ~FlavorManager();
private:
    xp2::Type<"FAutoArchiveClassContainer<GameCore::AI::FlavorManager>"> m_syncArchive;  // 0x0
    GameCore::Player::Instance * m_pPlayer;  // 0x98
    xp2::Type<"FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::FlavorManager>"> m_personalityFlavor;  // 0xa0
    xp2::Type<"FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::FlavorManager>"> m_activeFlavor;  // 0xc8
};

} // namespace xp2::GameCore::AI
