#pragma once
#include "Serialization/EconomicAIStream.hpp"

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

#include <EASTL/vector.h>

namespace GameCore::AI {

class GovernorPromotionAnalysis {
    friend Serialization::OStream& Serialization::operator<<(Serialization::OStream&, const GovernorPromotionAnalysis&);
    friend Serialization::IStream& Serialization::operator>>(Serialization::IStream&, GovernorPromotionAnalysis&);
    friend class Governors;
public:
    // XP2 declaration 0x2116210
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    GovernorPromotionAnalysis();
    void Initialize(GameCore::GovernorPromotionTypes promotion, const GameCore::Player::Instance * player);
    // XP2 declaration 0x21169f0
    void Evaluate();
    // XP2 declaration 0x2118030
    bool HasGovernor(GameCore::GovernorTypes eGovernor) const;
    // XP2 declaration 0x2119370
    GameCore::FixedPoint Value() const;
    GameCore::AI::GovernorPromotionAnalysis & operator=(GameCore::AI::GovernorPromotionAnalysis &&);
    ~GovernorPromotionAnalysis();
    GovernorPromotionAnalysis(GameCore::AI::GovernorPromotionAnalysis &&);
    GameCore::AI::GovernorPromotionAnalysis & operator=(const GameCore::AI::GovernorPromotionAnalysis &);
    GovernorPromotionAnalysis(const GameCore::AI::GovernorPromotionAnalysis &);
private:
    friend struct GovernorsTest;
    const GameCore::Player::Instance * m_player = nullptr;  // 0x0
    GameCore::GovernorPromotionTypes m_promotion{-1};  // 0x8
    eastl::vector<GameCore::GovernorTypes> m_forGovernors;  // 0x10
    GameCore::FixedPoint m_value{};  // 0x30
};

} // namespace GameCore::AI
