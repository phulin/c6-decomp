#pragma once

#include "XP2/Types.hpp"

namespace Types { template<class UINT_T> class DynamicBitField; }

namespace GameCore::AI {

// Native base: private Platform::Job
class UnitEfficiencyManager {
    using UnitAiTypeTracker = ::Types::DynamicBitField<int>;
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
    static const int AI_UNIT_EFFICIENCIES = 2110226293;
    unsigned int m_numUnitTypes;  // 0x28
    GameCore::FixedPoint * m_efficiencies;  // 0x30
    UnitAiTypeTracker * m_aiTypes;  // 0x38
    int32_t * m_aiTypesMem;  // 0x40
};

} // namespace GameCore::AI
