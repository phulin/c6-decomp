#pragma once

#include "Libraries.hpp"

#include "GameCore/FixedPoint.hpp"
#include "GameCore/UnitAITypes.hpp"
#include "GameCore/UnitTypes.hpp"
#include "Platform/Job.hpp"
#include "Types/DynamicBitField.hpp"
#include "int32.hpp"
#include "uint.hpp"
#include "uint32.hpp"

namespace GameCore::AI {

class UnitEfficiencyManager : private ::Platform::Job {
    using UnitAiTypeTracker = ::Types::DynamicBitField<int>;
    static const int AI_UNIT_EFFICIENCIES = 2110226293;
    uint m_numUnitTypes;
    GameCore::FixedPoint * m_efficiencies;
    GameCore::AI::UnitEfficiencyManager::UnitAiTypeTracker * m_aiTypes;
    int32 * m_aiTypesMem;
public:
    // XP2 declaration 0x21bcda0
    UnitEfficiencyManager();
    // XP2 declaration 0x21bcdd0
    // XP2 declaration 0x21bce40
    virtual ~UnitEfficiencyManager();
    // XP2 declaration 0x21bce60
    void Initialize();
    // XP2 declaration 0x21bcdf0
    void Uninitialize();
    // XP2 declaration 0x21bcfe0
    virtual void Execute(const uint32 nThreadID);
    // XP2 declaration 0x21bde50
    GameCore::FixedPoint GetEfficiency(GameCore::UnitTypes aggressor, GameCore::UnitTypes defender) const;
    // XP2 declaration 0x21bde70
    bool HasAiType(GameCore::UnitTypes unit, GameCore::UnitAITypes aiType) const;
private:
    // XP2 declaration 0x21bcff0
    void CalculateEfficiencies();
};

} // namespace GameCore::AI
