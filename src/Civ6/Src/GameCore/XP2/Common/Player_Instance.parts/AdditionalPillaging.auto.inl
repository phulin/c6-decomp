#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Player {
inline AutoVariableString AdditionalPillaging::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_ePlunderType: %i, m_eImprovementType: %i, m_eDistrictType: %i, m_iAmount: %i",
        m_ePlunderType, m_eImprovementType, m_eDistrictType, m_iAmount);
    return text;
}
}
