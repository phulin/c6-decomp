#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::AI {

// Native base: public Platform::Job
class PolicyAnalysis {
public:
    // XP2 declaration 0x2028880
    void Initialize(GameCore::PolicyTypes policy, const GameCore::Player::Instance * player);
    // XP2 declaration 0x202a5f0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x202afb0
    PolicyAnalysis();
    // XP2 declaration 0x202b010
    virtual void Execute(const uint32_t threadId);
    // XP2 declaration 0x20379e0
    GameCore::FixedPoint Value() const;
    // XP2 declaration 0x203bbf0
    GameCore::PolicyTypes Policy() const;
    // XP2 declaration 0x203bc00
    virtual ~PolicyAnalysis();
    // XP2 declaration 0x203bd40
    GameCore::GovernmentSlotTypes SlotType() const;
    // XP2 declaration 0x203cf00
    GameCore::AI::PolicyAnalysis & operator=(const GameCore::AI::PolicyAnalysis &);
    // XP2 declaration 0x2048f00
    PolicyAnalysis(GameCore::AI::PolicyAnalysis &&);
    // XP2 declaration 0x20525b0
    PolicyAnalysis(const GameCore::AI::PolicyAnalysis &);
private:
    GameCore::PolicyTypes m_policy;  // 0x28
    GameCore::GovernmentSlotTypes m_slotType;  // 0x2c
    bool m_darkAgePolicy;  // 0x30
    bool m_goldenAgePolicy;  // 0x31
    int m_minEraChronology;  // 0x34
    int m_maxEraChronology;  // 0x38
    const GameCore::Player::Instance * m_player;  // 0x40
    GameCore::FixedPoint m_value;  // 0x48
};

} // namespace GameCore::AI
