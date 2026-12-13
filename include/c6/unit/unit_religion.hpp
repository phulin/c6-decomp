#pragma once

#if 0 // XP2 scaffold
// GameCore::Unit::InitiationYieldPopulation
namespace GameCore::Unit {
struct InitiationYieldPopulation {
public:
    // No separate body
    AutoVariableString toString() const;
    GameCore::YieldTypes m_eYieldType;  // offset 0x0
    int m_iPopulationAmount;  // offset 0x4
};
}
#endif // XP2 scaffold
