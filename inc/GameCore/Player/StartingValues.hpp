#pragma once

#include "Libraries.hpp"

namespace GameCore::Player { class Instance; }
namespace Serialization { class IStream; }

#include "GameCore/PlotCoord.hpp"

namespace GameCore::Player { class StartingValues; }
namespace Serialization {
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Player::Instance &);
}

namespace GameCore::Player {

class StartingValues {
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Player::Instance &);
    GameCore::PlotCoord m_kLocation;
public:
    // XP2 declaration 0x2b2c810
    void SetLocation(GameCore::Player::Instance & kParent, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2103f10
    const GameCore::PlotCoord & GetLocation() const;
    // XP2 declaration 0x2b2c8e0
    void Initialize();
    // XP2 declaration 0x2b2c8f0
    void Uninitialize();
};

} // namespace GameCore::Player
