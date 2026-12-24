#pragma once

#include "GameCore/Diplomacy/Deal/Instance.hpp"

namespace GameCore::Diplomacy::Deal {

// Linux XP2 RVA 0x206f070
inline const ItemArray& Instance::GetItems() const { return m_Items; }

} // namespace GameCore::Diplomacy::Deal
