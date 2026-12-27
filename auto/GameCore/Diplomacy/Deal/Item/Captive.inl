#pragma once
#include "GameCore/Diplomacy/Deal/Item/Captive.hpp"
namespace GameCore::Diplomacy::Deal::Item {
inline Captive::~Captive() = default;
}
namespace GameCore::Diplomacy::Deal::Item {
inline Captive::Captive() { SetCapturedSpyIndex(-1); }
}
namespace GameCore::Diplomacy::Deal::Item {
inline int Captive::GetCapturedSpyIndex() const { return static_cast<int>(GetValueType()); }
}
