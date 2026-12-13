#pragma once

#if 0 // XP2 scaffold
// GameCore::Unit::EspionageBonus
namespace GameCore::Unit {
struct EspionageBonus {
public:
    // No separate body
    AutoVariableString toString() const;
    GameCore::UnitOperationTypes m_eOperationType;  // offset 0x0
    bool m_bOffensive;  // offset 0x4
    int m_iAmount;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::EspionageTimeReduction
namespace GameCore::Unit {
struct EspionageTimeReduction {
public:
    // No separate body
    AutoVariableString toString() const;
    GameCore::UnitOperationTypes m_eOperationType;  // offset 0x0
    int m_iReductionPercent;  // offset 0x4
};
}
#endif // XP2 scaffold
