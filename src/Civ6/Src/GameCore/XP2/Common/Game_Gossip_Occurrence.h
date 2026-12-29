#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game::Gossip { struct Occurrence; }

namespace GameCore::Game::Gossip {

using OccurrenceRef = std::shared_ptr<GameCore::Game::Gossip::Occurrence>;

} // namespace GameCore::Game::Gossip

namespace GameCore::Game::Gossip { struct Occurrence; }

namespace GameCore::Game::Gossip {

using OccurrenceList = eastl::list<std::shared_ptr<GameCore::Game::Gossip::Occurrence>, eastl::allocator>;

} // namespace GameCore::Game::Gossip

class AutoVariableString;
namespace GameCore::Player { class Instance; }
namespace Localization { class String; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game::Gossip {

struct Occurrence {
    GameCore::GossipTypes m_eType;
    int m_iGameTurn;
    GameCore::PlayerTypes m_eViewedPlayer;
    Occurrence();
    // XP2 declaration 0x29c8030
    Occurrence(GameCore::GossipTypes eType);
    // XP2 declaration 0x29c7e20
    Occurrence(GameCore::GossipTypes eType, GameCore::PlayerTypes ePlayer);
    virtual bool GetDescription(Localization::String &, const GameCore::Player::Instance &, Localization::String &) const = 0;
    virtual void SendGossipToAi(GameCore::Player::Instance &) const = 0;
    virtual GameCore::PlayerTypes GetOtherPlayer() const = 0;
    // XP2 declaration 0x29c3a80
    GameCore::GossipTypes GetType() const;
    // XP2 declaration 0x29b6df0
    virtual void Read(::Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x29b6e30
    virtual void Write(::Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x29b3850
    AutoVariableString toString() const;
};

// Linux XP2 RVA 0x29c8030
inline Occurrence::Occurrence(GossipTypes type)
    : m_eType(type), m_iGameTurn(-1), m_eViewedPlayer(PlayerTypes::NO_PLAYER) {}

// Linux XP2 RVA 0x29c7e20
inline Occurrence::Occurrence(GossipTypes type, PlayerTypes player)
    : m_eType(type), m_iGameTurn(-1), m_eViewedPlayer(player) {}

} // namespace GameCore::Game::Gossip

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Game::Gossip {
inline GameCore::GossipTypes Occurrence::GetType() const { return m_eType; }
}
namespace GameCore::Game::Gossip {
inline AutoVariableString Occurrence::toString() const {
    AutoVariableString returnVal;
    returnVal.reserve(0x100);
    returnVal.sprintf("m_eType = %i, m_iGameTurn = %i, m_eViewedPlayer = %i",
                      m_eType, m_iGameTurn, m_eViewedPlayer);
    return returnVal;
}
}
