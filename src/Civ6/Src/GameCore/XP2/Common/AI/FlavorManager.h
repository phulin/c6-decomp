#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::AI { class FlavorManager; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::FlavorManager &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::FlavorManager &);
}

namespace GameCore::AI {

class FlavorManager {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::FlavorManager &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::FlavorManager &);
    FAutoArchiveClassContainer<GameCore::AI::FlavorManager> m_syncArchive;
    GameCore::Player::Instance * m_pPlayer;
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::FlavorManager> m_personalityFlavor;
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::FlavorManager> m_activeFlavor;
public:
    // XP2 declaration 0x20ba6e0
    FlavorManager();
    // XP2 declaration 0x20ba7d0
    ~FlavorManager();
private:
    // XP2 declaration 0x20ba680
    void Read(::Serialization::IStream & stream);
    // XP2 declaration 0x20ba600
    void Write(::Serialization::OStream & stream) const;
};

} // namespace GameCore::AI
