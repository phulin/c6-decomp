#pragma once

#include "Libraries.hpp"

class AutoVariableString;
namespace GameCore::Player { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "FixedPointT.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/GovernorPromotionTypes.hpp"
#include "GameCore/GovernorTypes.hpp"

namespace GameCore::AI { class GovernorPromotionAnalysis; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::GovernorPromotionAnalysis &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::GovernorPromotionAnalysis &);
}

namespace GameCore::AI {

class GovernorPromotionAnalysis {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::GovernorPromotionAnalysis &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::GovernorPromotionAnalysis &);
    const GameCore::Player::Instance * m_player;
    GameCore::GovernorPromotionTypes m_promotion;
    eastl::vector<GameCore::GovernorTypes, eastl::allocator> m_forGovernors;
    GameCore::FixedPoint m_value;
public:
    // XP2 declaration 0x21168f0
    GovernorPromotionAnalysis();
    // XP2 declaration 0x2116940
    void Initialize(GameCore::GovernorPromotionTypes promotion, const GameCore::Player::Instance * player);
    // XP2 declaration 0x21169f0
    void Evaluate();
    // XP2 declaration 0x2119370
    GameCore::FixedPoint Value() const;
    // XP2 declaration 0x2118030
    bool HasGovernor(GameCore::GovernorTypes eGovernor) const;
    // XP2 declaration 0x2116210
    AutoVariableString toString() const;
};

} // namespace GameCore::AI
