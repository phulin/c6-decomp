#pragma once

#include "Libraries.hpp"

class AutoVariableString;
namespace GameCore::Game { class SecretSocietyManager; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/PlayerTypes.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/SecretSocietyTypes.hpp"

namespace GameCore::Game { class SecretSociety; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Game::SecretSociety &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Game::SecretSociety &);
}

namespace GameCore::Game {

class SecretSociety {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Game::SecretSociety &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Game::SecretSociety &);
    friend class SecretSocietyManager;
    GameCore::SecretSocietyTypes m_eType;
    int m_iLevel;
    int m_iTurnFounded;
    GameCore::PlotCoord m_kLocationFounded;
    eastl::vector<GameCore::PlayerTypes, eastl::allocator> m_vMemberPlayers;
    eastl::vector<GameCore::PlayerTypes, eastl::allocator> m_vAwarePlayers;
public:
    // XP2 declaration 0x2dcbe30
    SecretSociety();
    // XP2 declaration 0x2dcbea0
    SecretSociety(GameCore::SecretSocietyTypes eSociety);
    // XP2 declaration 0x2dcbf10
    AutoVariableString toString() const;
};

} // namespace GameCore::Game
