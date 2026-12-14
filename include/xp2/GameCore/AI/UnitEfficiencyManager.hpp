#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI {

// Native base: private Platform::Job
class UnitEfficiencyManager {
public:
    // XP2 declaration 0x21bcda0
    UnitEfficiencyManager();
    // XP2 declaration 0x21bcdd0
    // XP2 declaration 0x21bce40
    virtual ~UnitEfficiencyManager();
    // XP2 declaration 0x21bcdf0
    void Uninitialize();
    // XP2 declaration 0x21bce60
    void Initialize();
    // XP2 declaration 0x21bcfe0
    virtual void Execute(const uint32_t nThreadID);
private:
    // XP2 declaration 0x21bcff0
    void CalculateEfficiencies();
public:
    // XP2 declaration 0x21bde50
    GameCore::FixedPoint GetEfficiency(GameCore::UnitTypes aggressor, GameCore::UnitTypes defender) const;
    // XP2 declaration 0x21bde70
    bool HasAiType(GameCore::UnitTypes unit, GameCore::UnitAITypes aiType) const;
private:
    xp2::Type<"const int"> AI_UNIT_EFFICIENCIES;
    unsigned int m_numUnitTypes;  // 0x28
    GameCore::FixedPoint * m_efficiencies;  // 0x30
    xp2::Type<"GameCore::AI::UnitEfficiencyManager::UnitAiTypeTracker"> * m_aiTypes;  // 0x38
    int32_t * m_aiTypesMem;  // 0x40
};

} // namespace xp2::GameCore::AI
