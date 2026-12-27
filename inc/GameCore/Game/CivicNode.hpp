#pragma once

#include "Libraries.hpp"

class AutoVariableString;
namespace GameCore::Game { class Culture; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "FixedPointT.hpp"
#include "GameCore/CivicTypes.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/Game/CivicList.hpp"

namespace GameCore::Game { class CivicNode; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Game::CivicNode &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Game::CivicNode &);
}

namespace GameCore::Game {

class CivicNode {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Game::CivicNode &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Game::CivicNode &);
    friend class Culture;
    GameCore::CivicTypes m_eType;
    bool m_bActive;
    GameCore::FixedPoint m_xCost;
    GameCore::Game::CivicList m_vPrereqs;
public:
    // XP2 declaration 0x29773f0
    CivicNode();
    // XP2 declaration 0x2977420
    CivicNode(GameCore::CivicTypes eType, bool bActive, GameCore::FixedPoint xCost);
    // XP2 declaration 0x2746770
    GameCore::CivicTypes GetType() const;
    // XP2 declaration 0x297a950
    bool IsActive() const;
    // XP2 declaration 0x2746780
    GameCore::FixedPoint GetCost() const;
    // XP2 declaration 0x27467a0
    const GameCore::Game::CivicList & GetPrereqs() const;
    // XP2 declaration 0x2977450
    void AddPrereq(GameCore::CivicTypes ePrereq);
    // XP2 declaration 0x2977500
    AutoVariableString toString() const;
};

} // namespace GameCore::Game
