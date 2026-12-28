#pragma once
#include "GameCore/Player/AdditionalPillaging.hpp"
#include "AutoVariableString.hpp"
namespace GameCore::Player {
inline AutoVariableString AdditionalPillaging::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_ePlunderType: %i, m_eImprovementType: %i, m_eDistrictType: %i, m_iAmount: %i",
        m_ePlunderType, m_eImprovementType, m_eDistrictType, m_iAmount);
    return text;
}
}
