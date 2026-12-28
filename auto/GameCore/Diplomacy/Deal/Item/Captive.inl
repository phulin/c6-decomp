#pragma once
#include "GameCore/Diplomacy/Deal/Item/Captive.hpp"
namespace GameCore::Diplomacy::Deal::Item {
}
namespace GameCore::Diplomacy::Deal::Item {
inline Captive::Captive() { SetCapturedSpyIndex(-1); }
}
namespace GameCore::Diplomacy::Deal::Item {
inline int Captive::GetCapturedSpyIndex() const { return static_cast<int>(GetValueType()); }
}
namespace GameCore::Diplomacy::Deal::Item {
inline uint Captive::GetType() const { return ms_uiTypeHash; }
}
namespace GameCore::Diplomacy::Deal::Item {
inline void Captive::DoTurn(uint dealId) {}
}
namespace GameCore::Diplomacy::Deal::Item {
inline uint Captive::TranslateValueType(uint uiForSubType, uint eValueType) { return eValueType; }
}
