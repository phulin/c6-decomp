#pragma once
#include "GameCore/Diplomacy/Deal/Item/Gold.hpp"
namespace GameCore::Diplomacy::Deal::Item {
inline Gold::Gold()
    : m_iAmount(0) {}
}
namespace GameCore::Diplomacy::Deal::Item {
inline uint Gold::GetType() const { return ms_uiTypeHash; }
}
namespace GameCore::Diplomacy::Deal::Item {
inline uint Gold::TranslateValueType(uint uiForSubType, uint eValueType) { return eValueType; }
}
