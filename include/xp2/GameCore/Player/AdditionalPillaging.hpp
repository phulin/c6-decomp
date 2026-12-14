#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Player {

class AdditionalPillaging {
public:
    // XP2 declaration 0x2b35af0
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    GameCore::PlunderTypes m_ePlunderType;  // 0x0
    GameCore::ImprovementTypes m_eImprovementType;  // 0x4
    GameCore::DistrictTypes m_eDistrictType;  // 0x8
    int m_iAmount;  // 0xc
};

} // namespace xp2::GameCore::Player
