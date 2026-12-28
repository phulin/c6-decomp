#pragma once
#include "GameCore/Diplomacy/Deal/Item/Favor.hpp"
namespace GameCore::Diplomacy::Deal::Item {
inline Favor::Favor()
    : m_iAmount(0) {}
}
namespace GameCore::Diplomacy::Deal::Item {
inline uint Favor::GetType() const { return ms_uiTypeHash; }
}
namespace GameCore::Diplomacy::Deal::Item {
inline void Favor::DoTurn(uint dealId) {}
}
namespace GameCore::Diplomacy::Deal::Item {
inline uint Favor::TranslateValueType(uint uiForSubType, uint eValueType) { return eValueType; }
}
