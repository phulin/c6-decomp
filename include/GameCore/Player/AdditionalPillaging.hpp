#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::Player {

class AdditionalPillaging {
public:
    // XP2 declaration 0x2b35af0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
private:
    GameCore::PlunderTypes m_ePlunderType;  // 0x0
    GameCore::ImprovementTypes m_eImprovementType;  // 0x4
    GameCore::DistrictTypes m_eDistrictType;  // 0x8
    int m_iAmount;  // 0xc
};

} // namespace GameCore::Player
