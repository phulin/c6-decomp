#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;

namespace GameCore::Unit {

class AttackRangeModifiers {
public:
    int m_iAttackRange;
    // XP2 declaration 0x2c2c530
    void ChangeAttackRange(int iDelta);
    // XP2 declaration 0x2c2c0f0
    void Reset();
    // XP2 declaration 0x2c2cbc0
    AutoVariableString toString() const;
};

} // namespace GameCore::Unit
