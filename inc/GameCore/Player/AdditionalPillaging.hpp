#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/DistrictTypes.hpp"
#include "GameCore/ImprovementTypes.hpp"
#include "GameCore/PlunderTypes.hpp"

namespace GameCore::Player {

struct AdditionalPillaging {
    GameCore::PlunderTypes m_ePlunderType;
    GameCore::ImprovementTypes m_eImprovementType;
    GameCore::DistrictTypes m_eDistrictType;
    int m_iAmount;
    // XP2 declaration 0x2b35af0
    AutoVariableString toString() const;
};

} // namespace GameCore::Player
