#pragma once

#include "Libraries.hpp"

class AutoVariableString;
namespace GameCore::Player { class CityID; }
namespace GameCore::Player { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "FixedPointT.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/GovernorTypes.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::AI { class GovernorAnalysis; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::GovernorAnalysis &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::GovernorAnalysis &);
}

namespace GameCore::AI {

class GovernorAnalysis {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::GovernorAnalysis &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::GovernorAnalysis &);
    const GameCore::Player::Instance * m_player;
    GameCore::GovernorTypes m_governor;
    ::Types::Vector<GameCore::Player::CityID, ::Types::LinearAlloc::Default<1, 0> > m_cityIds;
    ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> > m_values;
public:
    // XP2 declaration 0x2116270
    GovernorAnalysis();
    // XP2 declaration 0x21162c0
    void Initialize(GameCore::GovernorTypes governor, const GameCore::Player::Instance * player);
    // XP2 declaration 0x21162e0
    void Evaluate();
    // XP2 declaration 0x21167b0
    GameCore::FixedPoint Value() const;
    // XP2 declaration 0x2116850
    GameCore::FixedPoint Value(GameCore::Player::CityID cityId) const;
    // XP2 declaration 0x2116130
    AutoVariableString toString() const;
};

} // namespace GameCore::AI
