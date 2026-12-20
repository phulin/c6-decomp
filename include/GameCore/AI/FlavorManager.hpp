#pragma once

#include "Serialization/AIRecordStream.hpp"

#include "FAutoArchive.hpp"
#include "FAutoVariable.hpp"
#include <vector>

namespace GameCore::AI {

class FlavorManager {
    friend Serialization::OStream& Serialization::operator<<(Serialization::OStream&, const FlavorManager&);
    friend Serialization::IStream& Serialization::operator>>(Serialization::IStream&, FlavorManager&);

    void Write(Serialization::OStream & stream) const;
    void Read(Serialization::IStream & stream);
public:
    FlavorManager();
    ~FlavorManager();
private:
    ::FAutoArchiveClassContainer<GameCore::AI::FlavorManager> m_syncArchive;  // 0x0
    GameCore::Player::Instance * m_pPlayer;  // 0x98
    FAutoVariable<std::vector<int>, GameCore::AI::FlavorManager> m_personalityFlavor;  // 0xa0
    FAutoVariable<std::vector<int>, GameCore::AI::FlavorManager> m_activeFlavor;  // 0xc8
};

} // namespace GameCore::AI
