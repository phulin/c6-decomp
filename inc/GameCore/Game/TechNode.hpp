#pragma once

#include "Libraries.hpp"

class AutoVariableString;
namespace GameCore::Game { class Techs; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "FixedPointT.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/Game/TechList.hpp"
#include "GameCore/TechTypes.hpp"

namespace GameCore::Game { class TechNode; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Game::TechNode &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Game::TechNode &);
}

namespace GameCore::Game {

class TechNode {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Game::TechNode &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Game::TechNode &);
    friend class Techs;
    GameCore::TechTypes m_eType;
    bool m_bActive;
    GameCore::FixedPoint m_xCost;
    GameCore::Game::TechList m_vPrereqs;
public:
    // XP2 declaration 0x2a2c520
    TechNode();
    // XP2 declaration 0x2a2c550
    TechNode(GameCore::TechTypes eType, bool bActive, GameCore::FixedPoint xCost);
    // XP2 declaration 0x276a270
    GameCore::TechTypes GetType() const;
    // XP2 declaration 0x2a2e460
    bool IsActive() const;
    // XP2 declaration 0x276a280
    GameCore::FixedPoint GetCost() const;
    // XP2 declaration 0x276a2a0
    const GameCore::Game::TechList & GetPrereqs() const;
    // XP2 declaration 0x2a2c580
    void AddPrereq(GameCore::TechTypes ePrereq);
    // XP2 declaration 0x2a2c630
    AutoVariableString toString() const;
};

} // namespace GameCore::Game
