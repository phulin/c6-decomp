#pragma once

#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"

namespace GameCore::Diplomacy::Deal {

// Linux XP2 RVA 0x206f070
inline const ItemArray& Instance::GetItems() const { return m_Items; }

} // namespace GameCore::Diplomacy::Deal
