#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
namespace GameCore::Player {
inline CapturedSpy::CapturedSpy()
    : m_eOwningPlayer(PlayerTypes(-1)), m_eUnitTypeHash(0), m_iNameIndex(-1), m_iLevel(1),
      m_ePromotion(UnitPromotionTypes(-1)) {}
}
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Player {
inline AutoVariableString CapturedSpy::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eOwningPlayer=%i, m_eUnitTypeHash=%i m_iNameIndex=%i, m_iLevel=%i",
        m_eOwningPlayer, m_eUnitTypeHash, m_iNameIndex, m_iLevel);
    for (const auto & promotion : m_ePromotions) text.append_sprintf(", promotion=%i", promotion);
    return text;
}
}
